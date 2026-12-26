// See CMakeLists.txt. Every press below is a press of a physical Steam Frame input path; which action it reaches is decided by
// the bindings controllers.cpp really suggests, so a trigger bound as a bumper would fail here.
#include "config.hpp"
#include "controllers.hpp"
#include "log.hpp"
#include "ofxr_menu.hpp"
#include "xr_loader.hpp"

#include "imgui.h"
#include "xrfg/autonomous_control.hpp"
#include "xrfg/overlay_menu_input.hpp"
#include "xrfg/overlay_menu_input_state.hpp"

#include <cstdarg>
#include <cstdio>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

// ---- stand-ins for what the mod's other files give ----
static double g_now = 100.0;
static std::string g_log;
static hsvr::Config g_cfg;
namespace hsvr
{
    const Config& config() { return g_cfg; }
    double now_seconds() { return g_now; }
    const std::wstring& mod_dir()
    {
        static std::wstring d = L".\\";
        return d;
    }
    bool log_throttle(const char*, double) { return true; }
    void logf(const char* f, ...)
    {
        char b[1024];
        va_list a;
        va_start(a, f);
        vsnprintf(b, sizeof b, f, a);
        va_end(a);
        g_log += std::string(b) + "\n";
        printf("    %s\n", b);
    }
} // namespace hsvr
namespace xrfg::autonomous
{
    KeybindSnapshot keybinds() noexcept { return {}; } // OFXR's defaults: F10 opens the menu
}

namespace hsvr { bool test_layer_loaded(const std::string& name) { return name == "XR_APILAYER_OFXRBridge"; } }

// ---- stand-ins for the desktop ----
static HWND g_front = nullptr, g_capture = nullptr;
static bool g_front_refused = false;
static int g_mouse_sent = 0;
extern "C"
{
    HWND WINAPI test_GetForegroundWindow() { return g_front; }
    BOOL WINAPI test_SetForegroundWindow(HWND w)
    {
        if (g_front_refused) return FALSE;
        g_front = w;
        return TRUE;
    }
    BOOL WINAPI test_ClipCursor(const RECT*) { return TRUE; }
    BOOL WINAPI test_GetClipCursor(RECT* r)
    {
        *r = {0, 0, 10000, 10000};
        return TRUE;
    }
    HWND WINAPI test_SetCapture(HWND w)
    {
        HWND was = g_capture;
        g_capture = w;
        return was;
    }
    HWND WINAPI test_GetCapture() { return g_capture; }
    BOOL WINAPI test_ReleaseCapture()
    {
        g_capture = nullptr;
        return TRUE;
    }
    // Windows turns a sent mouse event into a raw input packet; OFXR reads it with this same function.
    UINT WINAPI test_SendInput(UINT n, LPINPUT in, int)
    {
        for (UINT i = 0; i < n; ++i)
        {
            const MOUSEINPUT& m = in[i].mi;
            if (in[i].type != INPUT_MOUSE || !m.dwFlags) continue;
            ++g_mouse_sent;
            RAWINPUT r{};
            r.header.dwType = RIM_TYPEMOUSE;
            r.header.dwSize = sizeof r;
            r.data.mouse.lLastX = m.dx;
            r.data.mouse.lLastY = m.dy;
            if (m.dwFlags & MOUSEEVENTF_LEFTDOWN) r.data.mouse.usButtonFlags |= RI_MOUSE_LEFT_BUTTON_DOWN;
            if (m.dwFlags & MOUSEEVENTF_LEFTUP) r.data.mouse.usButtonFlags |= RI_MOUSE_LEFT_BUTTON_UP;
            if (m.dwFlags & MOUSEEVENTF_WHEEL) r.data.mouse.usButtonFlags |= RI_MOUSE_WHEEL, r.data.mouse.usButtonData = (USHORT)m.mouseData;
            xrfg::overlay_input_detail::reduce_raw_buffer(&r, sizeof r, 1);
        }
        return n;
    }
}

// ---- a stand-in runtime with Steam Frame controllers ----
static std::vector<std::string> g_paths{""};
static std::vector<std::string> g_actions{""};
static std::map<std::string, std::string> g_bound; // physical path -> action name
static std::map<std::string, float> g_pressed;     // physical path -> value
static float g_stick[2][2];
static bool g_refuse_bumpers = false;
static const std::string kFrame = "/interaction_profiles/valve/frame_controller";

static XrResult XRAPI_CALL to_path(XrInstance, const char* s, XrPath* p)
{
    for (size_t i = 1; i < g_paths.size(); ++i)
        if (g_paths[i] == s) return *p = i, XR_SUCCESS;
    g_paths.push_back(s);
    *p = g_paths.size() - 1;
    return XR_SUCCESS;
}
static XrResult XRAPI_CALL from_path(XrInstance, XrPath p, uint32_t cap, uint32_t* n, char* s)
{
    strncpy(s, g_paths[p].c_str(), cap);
    *n = (uint32_t)g_paths[p].size() + 1;
    return XR_SUCCESS;
}
static XrResult XRAPI_CALL make_set(XrInstance, const XrActionSetCreateInfo*, XrActionSet* s) { return *s = (XrActionSet)1, XR_SUCCESS; }
static XrResult XRAPI_CALL make_act(XrActionSet, const XrActionCreateInfo* i, XrAction* a)
{
    g_actions.push_back(i->actionName);
    *a = (XrAction)(g_actions.size() - 1);
    return XR_SUCCESS;
}
static XrResult XRAPI_CALL suggest(XrInstance, const XrInteractionProfileSuggestedBinding* b)
{
    if (g_paths[b->interactionProfile] != kFrame) return XR_SUCCESS;
    std::map<std::string, std::string> m;
    for (uint32_t i = 0; i < b->countSuggestedBindings; ++i)
    {
        const std::string& p = g_paths[b->suggestedBindings[i].binding];
        if (g_refuse_bumpers && p.find("bumper") != std::string::npos) return XR_ERROR_PATH_UNSUPPORTED;
        m[p] = g_actions[(size_t)b->suggestedBindings[i].action];
    }
    g_bound = m;
    return XR_SUCCESS;
}
static float value_of(XrAction a, XrPath hand)
{
    float v = 0;
    for (auto& [path, act] : g_bound)
        if (act == g_actions[(size_t)a] && path.rfind(g_paths[hand] + "/", 0) == 0 && g_pressed.count(path)) v = (std::max)(v, g_pressed[path]);
    return v;
}
static XrResult XRAPI_CALL get_bool(XrSession, const XrActionStateGetInfo* i, XrActionStateBoolean* s)
{
    s->isActive = XR_TRUE;
    s->currentState = value_of(i->action, i->subactionPath) > 0.5f;
    return XR_SUCCESS;
}
static XrResult XRAPI_CALL get_float(XrSession, const XrActionStateGetInfo* i, XrActionStateFloat* s)
{
    s->isActive = XR_TRUE;
    s->currentState = value_of(i->action, i->subactionPath);
    return XR_SUCCESS;
}
static XrResult XRAPI_CALL get_vec(XrSession, const XrActionStateGetInfo* i, XrActionStateVector2f* s)
{
    int h = g_paths[i->subactionPath] == "/user/hand/right";
    s->isActive = XR_TRUE;
    s->currentState = {g_stick[h][0], g_stick[h][1]};
    return XR_SUCCESS;
}
static XrResult XRAPI_CALL attach(XrSession, const XrSessionActionSetsAttachInfo*) { return XR_SUCCESS; }
static XrResult XRAPI_CALL make_space(XrSession, const XrActionSpaceCreateInfo*, XrSpace* s) { return *s = (XrSpace)1, XR_SUCCESS; }
static XrResult XRAPI_CALL sync(XrSession, const XrActionsSyncInfo*) { return XR_SUCCESS; }
static XrResult XRAPI_CALL locate(XrSpace, XrSpace, XrTime, XrSpaceLocation* l) { return l->locationFlags = 0, XR_SUCCESS; }
static XrResult XRAPI_CALL buzz(XrSession, const XrHapticActionInfo*, const XrHapticBaseHeader*) { return XR_SUCCESS; }

static int g_failed = 0, g_checks = 0;
static void check(bool ok, const std::string& what)
{
    ++g_checks;
    if (!ok) ++g_failed;
    printf("%s  %s\n", ok ? "ok  " : "FAIL", what.c_str());
}

static hsvr::XrApi g_xr;
static std::unique_ptr<xrfg::OverlayMenuInput> g_ofxr;
static xrfg::OverlayMenuInputFrame g_frame;
static int g_clicks = 0;
static float g_wheel = 0;
static bool g_ever_open = false;

// `seconds` of game: the headset's inputs, the mod's tick, the window's messages, then OFXR's own look at its input.
static void run(double seconds)
{
    for (int i = 0, n = (int)(seconds * 72.0 + 0.5); i < n; ++i)
    {
        g_now += 1.0 / 72.0;
        hsvr::controllers_update(g_xr, (XrSession)1, (XrSpace)1, (int64_t)(g_now * 1e9), nullptr);
        hsvr::ofxr_menu_tick(g_cfg);
        MSG m;
        while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&m);
        g_frame = g_ofxr->poll();
        for (auto& e : g_frame.events)
            if (e.kind == xrfg::OverlayMenuInputEventKind::mouse_button && e.code == 0 && e.down) ++g_clicks;
        g_wheel += g_frame.wheel_y;
        g_ever_open |= g_frame.open;
    }
}
static const std::string L = "/user/hand/left/input/", R = "/user/hand/right/input/";
static void hold(std::initializer_list<std::string> p, double s)
{
    for (auto& x : p) g_pressed[x] = 1.0f;
    run(s);
    g_pressed.clear();
}

static int real_runtime()
{
    // Only an instance, no session: nothing starts in the headset.
    hsvr::XrApi xr;
    if (!hsvr::xr_load_runtime(xr, false, "")) return 2;
    uint32_t n = 0;
    xr.EnumerateInstanceExtensionProperties(nullptr, 0, &n, nullptr);
    std::vector<XrExtensionProperties> e(n, {XR_TYPE_EXTENSION_PROPERTIES});
    xr.EnumerateInstanceExtensionProperties(nullptr, n, &n, e.data());
    std::vector<std::string> names;
    for (auto& x : e) names.push_back(x.extensionName);
    auto want = hsvr::controllers_wanted_extensions(names);
    XrInstanceCreateInfo ci{XR_TYPE_INSTANCE_CREATE_INFO};
    strcpy(ci.applicationInfo.applicationName, "HSVR binding check");
    ci.applicationInfo.apiVersion = XR_MAKE_VERSION(1, 0, 0);
    want.push_back("XR_KHR_D3D12_enable");
    ci.enabledExtensionCount = (uint32_t)want.size();
    ci.enabledExtensionNames = want.data();
    XrInstance inst = XR_NULL_HANDLE;
    XrResult r = xr.CreateInstance(&ci, &inst);
    if (XR_FAILED(r) || !hsvr::xr_resolve_functions(xr, inst)) return printf("no instance (%d)\n", (int)r), 2;
    hsvr::controllers_create(xr, inst);
    check(g_log.find("Steam Frame bumpers bound") != std::string::npos, "the installed runtime takes the layout with the bumpers");
    // The check can fail: a made-up input on the same layout is refused.
    XrPath prof, bad;
    xr.StringToPath(inst, kFrame.c_str(), &prof);
    xr.StringToPath(inst, "/user/hand/left/input/bumperx/click", &bad);
    XrActionSetCreateInfo si{XR_TYPE_ACTION_SET_CREATE_INFO};
    strcpy(si.actionSetName, "probe"), strcpy(si.localizedActionSetName, "Probe");
    XrActionSet set;
    xr.CreateActionSet(inst, &si, &set);
    XrActionCreateInfo ai{XR_TYPE_ACTION_CREATE_INFO};
    ai.actionType = XR_ACTION_TYPE_BOOLEAN_INPUT;
    strcpy(ai.actionName, "probe"), strcpy(ai.localizedActionName, "Probe");
    XrAction act;
    xr.CreateAction(set, &ai, &act);
    XrActionSuggestedBinding b{act, bad};
    XrInteractionProfileSuggestedBinding sb{XR_TYPE_INTERACTION_PROFILE_SUGGESTED_BINDING};
    sb.interactionProfile = prof, sb.countSuggestedBindings = 1, sb.suggestedBindings = &b;
    check(XR_FAILED(xr.SuggestInteractionProfileBindings(inst, &sb)), "it refuses an input the controller does not have");
    xr.DestroyInstance(inst);
    return g_failed ? 1 : 0;
}

int main(int argc, char** argv)
{
    g_cfg.input_hand_tracking = false;
    if (argc > 1 && std::string(argv[1]) == "--real") return real_runtime();

    HDESK desk = CreateDesktopW(L"HsvrOfxrMenuTest", nullptr, nullptr, 0, GENERIC_ALL, nullptr);
    if (!desk || !SetThreadDesktop(desk)) return printf("no private desktop\n"), 2;
    WNDCLASSW wc{};
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"UnrealWindow";
    RegisterClassW(&wc);
    HWND game = CreateWindowExW(0, L"UnrealWindow", L"game", WS_POPUP | WS_VISIBLE, 0, 0, 1280, 720, nullptr, nullptr, wc.hInstance, nullptr);
    HWND other = GetDesktopWindow(); // "another program"
    g_front = game;
    ImGui::CreateContext();
    g_ofxr = std::make_unique<xrfg::OverlayMenuInput>();

    g_xr.StringToPath = to_path, g_xr.PathToString = from_path, g_xr.CreateActionSet = make_set, g_xr.CreateAction = make_act;
    g_xr.SuggestInteractionProfileBindings = suggest, g_xr.GetActionStateBoolean = get_bool, g_xr.GetActionStateFloat = get_float;
    g_xr.GetActionStateVector2f = get_vec, g_xr.AttachSessionActionSets = attach, g_xr.CreateActionSpace = make_space;
    g_xr.SyncActions = sync, g_xr.LocateSpace = locate, g_xr.ApplyHapticFeedback = buzz;
    hsvr::controllers_wanted_extensions({"XR_VALVE_frame_controller_interaction"});

    printf("== a runtime that refuses the bumpers keeps every other button\n");
    g_refuse_bumpers = true;
    hsvr::controllers_create(g_xr, (XrInstance)1);
    check(g_bound.size() == 33 && g_bound.count(L + "dpad_right/click"), "the whole layout as before, 33 inputs");
    g_refuse_bumpers = false;
    g_actions.resize(1);
    hsvr::controllers_create(g_xr, (XrInstance)1);
    hsvr::controllers_attach(g_xr, (XrSession)1);

    printf("== what is bound to what\n");
    std::set<std::string> bumper_paths, trigger_paths, squeeze_paths;
    for (auto& [p, a] : g_bound)
    {
        if (a == "bumper") bumper_paths.insert(p);
        if (a == "trigger" || a == "trigger_touch") trigger_paths.insert(p);
        if (a == "squeeze") squeeze_paths.insert(p);
    }
    check(bumper_paths == std::set<std::string>{L + "bumper/click", R + "bumper/click"}, "the bumper action has the two bumpers and nothing else");
    check(trigger_paths == std::set<std::string>{L + "trigger/value", R + "trigger/value", L + "trigger/touch", R + "trigger/touch"}, "the trigger has only the triggers");
    check(squeeze_paths == std::set<std::string>{L + "squeeze/value", R + "squeeze/value"}, "the grip has only the grips");

    auto still_shut = [&](const std::string& what) {
        run(0.2);
        check(!g_ever_open && !hsvr::ofxr_menu_busy(), what);
    };
    printf("== nothing but both bumpers opens it\n");
    run(0.2);
    hold({L + "trigger/value", R + "trigger/value", L + "trigger/touch", R + "trigger/touch"}, 2.0);
    still_shut("both triggers held 2 s: stays shut");
    hold({L + "squeeze/value", R + "squeeze/value"}, 2.0);
    still_shut("both grips held 2 s: stays shut");
    hold({L + "trigger/value", R + "trigger/value", L + "squeeze/value", R + "squeeze/value"}, 2.0);
    still_shut("triggers and grips together 2 s: stays shut");
    for (auto& [p, a] : std::map<std::string, std::string>(g_bound))
        if (a != "bumper" && p.rfind(L, 0) == 0)
        {
            std::string other_side = R + p.substr(L.size());
            hold({p, other_side}, 0.7);
        }
    still_shut("every other button, both hands, 0.7 s each: stays shut");
    hold({L + "bumper/click"}, 2.0);
    still_shut("left bumper alone 2 s: stays shut");
    hold({R + "bumper/click"}, 2.0);
    still_shut("right bumper alone 2 s: stays shut");
    hold({L + "bumper/click", R + "trigger/value"}, 2.0);
    still_shut("left bumper with the right trigger 2 s: stays shut");
    hold({L + "bumper/click", R + "bumper/click"}, 0.42);
    still_shut("both bumpers for 0.42 s: stays shut");

    printf("== both bumpers for half a second\n");
    g_pressed[L + "bumper/click"] = g_pressed[R + "bumper/click"] = 1.0f;
    double t0 = g_now;
    while (!g_frame.open && g_now - t0 < 3.0) run(1.0 / 72.0);
    double took = g_now - t0;
    char b[96];
    snprintf(b, sizeof b, "OFXR's menu is open %.2f s after both went down", took);
    check(g_frame.open && took >= 0.5 && took < 0.65, b);
    run(2.0);
    check(g_frame.open, "still held 2 s more: it opens once, no flicker");
    g_pressed.clear();
    run(0.2);

    printf("== the controllers work the menu\n");
    float x0 = g_frame.mouse_x, y0 = g_frame.mouse_y;
    g_stick[1][0] = 1.0f;
    run(0.25);
    g_stick[1][0] = 0.0f, g_stick[1][1] = 1.0f;
    float x1 = g_frame.mouse_x;
    run(0.25);
    g_stick[1][1] = 0.0f;
    run(0.05);
    snprintf(b, sizeof b, "right stick moves the pointer: right %.0f, up %.0f pixels in 0.25 s each", x1 - x0, y0 - g_frame.mouse_y);
    check(x1 - x0 > 200 && x1 - x0 < 250 && y0 - g_frame.mouse_y > 200 && y0 - g_frame.mouse_y < 250, b);
    check(hsvr::controllers_state_raw().hand[1].stick_x == 0.0f, "stick back at rest");
    g_stick[1][0] = 0.12f;
    float xr = g_frame.mouse_x;
    run(0.5);
    g_stick[1][0] = 0.0f;
    check(g_frame.mouse_x == xr, "a stick resting off centre does not drift it");
    g_clicks = 0;
    g_pressed[R + "a/click"] = 1.0f;
    run(0.1);
    check(g_clicks == 1 && g_frame.mouse_down[0], "A presses the menu's mouse button and holds it (sliders drag)");
    hsvr::ControllerState seen = hsvr::controllers_state();
    check(!seen.hand[1].primary && hsvr::controllers_state_raw().hand[1].primary, "the game does not see that A");
    g_pressed.clear();
    run(0.1);
    check(g_clicks == 1 && !g_frame.mouse_down[0], "letting A go lets it go");
    g_wheel = 0;
    g_stick[0][1] = -1.0f;
    run(0.5);
    g_stick[0][1] = 0.0f;
    snprintf(b, sizeof b, "left stick down scrolls down (%.1f notches in 0.5 s)", g_wheel);
    check(g_wheel < -3.0f && g_wheel > -5.0f, b);
    g_clicks = 0;
    hold({L + "trigger/value", R + "trigger/value", L + "squeeze/value", R + "squeeze/value"}, 0.5);
    check(g_clicks == 0 && g_frame.open, "triggers and grips do nothing in the menu");
    g_pressed[R + "trigger/value"] = g_pressed[R + "squeeze/value"] = 1.0f;
    run(0.05);
    seen = hsvr::controllers_state();
    check(seen.hand[1].trigger == 1.0f && seen.hand[1].squeeze == 1.0f, "the game still gets triggers and grips, so a held weapon stays held");
    g_pressed.clear();

    printf("== closing it\n");
    g_pressed[R + "b/click"] = 1.0f;
    run(0.5);
    check(!g_frame.open, "B closes it");
    check(!hsvr::controllers_state().hand[1].secondary, "the game does not see that B while it is still held");
    g_pressed.clear();
    run(0.6);
    check(!hsvr::ofxr_menu_busy(), "afterwards the mod is done with it");
    g_pressed[R + "b/click"] = 1.0f;
    run(0.05);
    check(hsvr::controllers_state().hand[1].secondary, "and the buttons are the game's again");
    g_pressed.clear();
    run(0.1);
    hold({L + "bumper/click", R + "bumper/click"}, 0.7);
    check(g_frame.open, "both bumpers open it again");
    run(0.2);
    hold({L + "bumper/click", R + "bumper/click"}, 0.7);
    check(!g_frame.open, "both bumpers close it");
    run(0.7);

    printf("== another window in front\n");
    g_front = other;
    hold({L + "bumper/click", R + "bumper/click"}, 1.0);
    check(g_front == game && g_frame.open, "the game window is brought to the front and the menu opens");
    g_pressed[R + "a/click"] = 1.0f;
    run(0.05);
    g_front = other;
    g_stick[1][0] = 1.0f;
    run(0.1);
    int sent = g_mouse_sent;
    run(0.5);
    check(!g_frame.open && g_mouse_sent == sent, "another window coming to the front: closed, and the mouse is left alone");
    g_stick[1][0] = 0.0f;
    g_pressed.clear();
    run(0.7);
    check(!hsvr::ofxr_menu_busy() && !g_frame.mouse_down[0], "nothing left held");
    g_front_refused = true;
    hold({L + "bumper/click", R + "bumper/click"}, 1.6);
    run(0.7);
    check(!g_frame.open && !hsvr::ofxr_menu_busy() && g_mouse_sent == sent, "Windows refusing the front: gives up cleanly");
    g_front_refused = false;
    g_front = game;

    printf("== the setting\n");
    g_cfg.ofxr_menu_input = 0;
    run(0.3);
    hold({L + "bumper/click", R + "bumper/click"}, 1.0);
    check(!g_frame.open, "ofxr_menu_input=0: off");

    printf("\n%d checks, %d failed\n", g_checks, g_failed);
    fflush(stdout);
    ExitProcess(g_failed ? 1 : 0);
}
