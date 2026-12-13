// FirstPersonView: a flat-screen Half Sword mod for the first-person view, loaded by UE4SS.
//
//  1. Steady view: the game hangs its first-person camera on Willie's head bone, so every bounce and
//     wobble of his (physics-driven) head while he walks goes straight into the view. This mod changes
//     only the view, as the engine makes it (the camera manager's camera-shake modifier), to a steadied
//     place and direction. His body, head, animation, physics and the camera component itself stay
//     exactly as in the game, so nothing the game reads changes; head wear moved to match the view is
//     put back at the start of the next frame.
//  2. Invisible helmets: the head wear you wear is not drawn in your own first-person view (others
//     and your shadow still have it, and it still protects you).
//  3. Visor key: raises or lowers the visor of the helmet you wear (sallets and armets), turning on
//     its hinge, with its hit collision turning along with it.
//
// Standalone: it shares no code or files with the Half Sword VR mod (some helpers were copied from it).
// When the VR mod is running the game in a headset this mod stays out of the way.

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwctype>
#include <filesystem>
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include <DynamicOutput/DynamicOutput.hpp>
#include <Input/KeyDef.hpp>
#include <Mod/CppUserModBase.hpp>
#include <Unreal/FProperty.hpp>
#include <Unreal/FString.hpp>
#include <Unreal/Property/FBoolProperty.hpp>
#include <Unreal/Property/FStructProperty.hpp>
#include <Unreal/UScriptStruct.hpp>
#include <Unreal/Hooks.hpp>
#include <Unreal/NameTypes.hpp>
#include <Unreal/UClass.hpp>
#include <Unreal/UFunction.hpp>
#include <Unreal/UObject.hpp>
#include <Unreal/UObjectGlobals.hpp>
#include <Unreal/UObjectArray.hpp>

#include <windows.h>

#include "fpmath.hpp"

using namespace RC;
using namespace RC::Unreal;

namespace
{
    using fpv::Quat;
    using fpv::Rot;
    using fpv::Vec3;

    // ---- time, files, log ------------------------------------------------------------------------
    double now_seconds()
    {
        static LARGE_INTEGER freq{}, start{};
        if (!freq.QuadPart)
        {
            QueryPerformanceFrequency(&freq);
            QueryPerformanceCounter(&start);
        }
        LARGE_INTEGER t;
        QueryPerformanceCounter(&t);
        return double(t.QuadPart - start.QuadPart) / double(freq.QuadPart);
    }

    // The mod's folder: Mods\FirstPersonView (this dll is Mods\FirstPersonView\dlls\main.dll).
    std::filesystem::path mod_folder()
    {
        static std::filesystem::path dir;
        if (dir.empty())
        {
            HMODULE self = nullptr;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCWSTR>(&mod_folder), &self);
            wchar_t buf[MAX_PATH * 2] = {};
            GetModuleFileNameW(self, buf, MAX_PATH * 2);
            dir = std::filesystem::path(buf).parent_path().parent_path();
        }
        return dir;
    }

    std::mutex g_log_mutex;
    FILE* g_log = nullptr;
    void log_line(const char* fmt, ...)
    {
        std::lock_guard<std::mutex> lock(g_log_mutex);
        // The line, time first.
        char text[2048];
        SYSTEMTIME st;
        GetLocalTime(&st);
        int n = snprintf(text, sizeof text, "[%02d:%02d:%02d.%03d] ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
        va_list ap;
        va_start(ap, fmt);
        vsnprintf(text + n, sizeof text - n, fmt, ap);
        va_end(ap);
        // Lines from before the file could be opened (a game still closing can hold it a while) are kept
        // and written once it opens.
        static std::vector<std::string> waiting;
        static bool opened = false;
        if (!g_log)
        {
            // Started new once per game; after that only added to. Shared, so a later game is not kept out.
            g_log = _wfsopen((mod_folder() / L"FirstPersonView.log").c_str(), opened ? L"a" : L"w", _SH_DENYNO);
            if (!g_log)
            {
                if (waiting.size() < 2000) waiting.emplace_back(text);
                return;
            }
            if (opened) fputs("[log] the log's file handle was lost and reopened\n", g_log);
            opened = true;
            for (const std::string& w : waiting) fprintf(g_log, "%s\n", w.c_str());
            if (!waiting.empty()) fprintf(g_log, "[log] the lines above waited for the file to open\n");
            waiting.clear();
        }
        fputs(text, g_log);
        fputc('\n', g_log);
        fflush(g_log);
    }
#define FPV_LOG(...) log_line(__VA_ARGS__)

    std::string narrow(const std::wstring& w)
    {
        std::string s;
        for (wchar_t c : w) s.push_back(c < 128 ? (char)c : '?');
        return s;
    }

    // ---- settings (FirstPersonView.ini, re-read when it changes) ------------------------------------
    struct Config
    {
        bool enabled = true;
        // Steady view
        bool steady_view = true;
        double steady_height_hz = 1.0;  // how fast the view's height follows his head (lower = steadier)
        double steady_side_hz = 2.0;    // the same across and along the ground
        double steady_max_cm = 12.0;    // the view never strays further than this from the game's own spot
        int view_rotation = 2;          // 0 the game's (his head), 1 his head smoothed, 2 your mouse aim
        double rotation_smooth_hz = 3.0; // view_rotation 1
        double fallen_blend_s = 0.4;    // fallen, knocked out or dead: back to the game's own view over this time
        bool helmet_follows_view = true; // head wear drawn where the steady view puts his head
        // Invisible helmets
        int hide_helmet = 0;            // 0 drawn, 1 helmets (and their visors) hidden, 2 everything on the head hidden
        int hide_helmet_key = 0;        // a key that steps hide_helmet 0 -> 1 -> 2 -> 0 (0 = none)
        // Visor
        int visor_key = 'H';     // V is the game's change-camera key
        double visor_speed_deg_s = 200.0;
        double visor_max_deg_sallet = 50.0;
        double visor_max_deg_armet = 90.0;
        bool visor_moves_collision = true;
        // Log
        bool stats_log = false;         // once a second: how much the game's view and the steady view moved
        // Test aids (off for play)
        std::wstring dev_open_map;      // opens this map 8 s after the game starts
        bool dev_force_first_person = false;
        double dev_walk_seconds = 0.0;  // walks him forward then back, this long each way, after 6 s in a level
        double dev_walk_turn_deg = 0.0; // turns the view this much while walking (tests turning)
        double dev_walk_scale = 1.0;    // how hard the test walk pushes (1 = stick all the way)
        double dev_visor_toggle_s = 0.0; // presses the visor key every this many seconds
        bool dev_ignore_vr = false;     // runs even while the VR mod shows a headset view (tests only)
        bool dev_trace_camera = false;  // logs every distinct camera-related event the game runs (tests only)
    };

    int parse_key(std::string v)
    {
        while (!v.empty() && isspace((unsigned char)v.back())) v.pop_back();
        while (!v.empty() && isspace((unsigned char)v.front())) v.erase(v.begin());
        for (auto& c : v) c = (char)toupper((unsigned char)c);
        if (v.empty() || v == "NONE" || v == "0") return 0;
        if (v.size() == 1 && ((v[0] >= 'A' && v[0] <= 'Z') || (v[0] >= '0' && v[0] <= '9'))) return v[0];
        if (v[0] == 'F' && v.size() <= 3)
        {
            int n = atoi(v.c_str() + 1);
            if (n >= 1 && n <= 24) return 0x70 + n - 1;
        }
        static const std::map<std::string, int> names = {
                {"TAB", 0x09},     {"CAPSLOCK", 0x14}, {"INSERT", 0x2D},    {"DELETE", 0x2E},     {"HOME", 0x24},   {"END", 0x23},
                {"PAGEUP", 0x21},  {"PAGEDOWN", 0x22}, {"NUMPAD0", 0x60},   {"NUMPAD1", 0x61},    {"NUMPAD2", 0x62}, {"NUMPAD3", 0x63},
                {"NUMPAD4", 0x64}, {"NUMPAD5", 0x65},  {"NUMPAD6", 0x66},   {"NUMPAD7", 0x67},    {"NUMPAD8", 0x68}, {"NUMPAD9", 0x69},
                {"MOUSE4", 0x05},  {"MOUSE5", 0x06},   {"MIDDLEMOUSE", 0x04}, {"BACKQUOTE", 0xC0}, {"MINUS", 0xBD},  {"EQUALS", 0xBB},
                {"LEFTBRACKET", 0xDB}, {"RIGHTBRACKET", 0xDD}, {"SEMICOLON", 0xBA}, {"APOSTROPHE", 0xDE}, {"COMMA", 0xBC}, {"PERIOD", 0xBE},
                {"SLASH", 0xBF},   {"BACKSLASH", 0xDC}};
        auto it = names.find(v);
        if (it != names.end()) return it->second;
        if (v.size() > 2 && v[0] == '0' && v[1] == 'X') return (int)strtol(v.c_str() + 2, nullptr, 16) & 0xFF;
        return -1;
    }

    std::filesystem::path ini_path() { return mod_folder() / L"FirstPersonView.ini"; }

    std::mutex g_cfg_mutex;
    Config g_cfg;
    std::filesystem::file_time_type g_cfg_time{};
    std::atomic<int> g_cfg_version{0};

    void config_load(bool force)
    {
        std::error_code ec;
        auto t = std::filesystem::last_write_time(ini_path(), ec);
        if (ec) t = {};
        if (!force && t == g_cfg_time) return;
        g_cfg_time = t;
        Config c;
        FILE* f = _wfopen(ini_path().c_str(), L"r");
        if (!f)
        {
            FPV_LOG("Settings: %s not found, using the defaults", narrow(ini_path().wstring()).c_str());
        }
        else
        {
            char line[1024];
            while (fgets(line, sizeof line, f))
            {
                std::string s(line);
                size_t hash = s.find_first_of(";#");
                if (hash != std::string::npos) s.resize(hash);
                size_t eq = s.find('=');
                if (eq == std::string::npos) continue;
                std::string k = s.substr(0, eq), v = s.substr(eq + 1);
                auto trim = [](std::string& x) {
                    while (!x.empty() && isspace((unsigned char)x.back())) x.pop_back();
                    while (!x.empty() && isspace((unsigned char)x.front())) x.erase(x.begin());
                };
                trim(k), trim(v);
                double d = atof(v.c_str());
                bool b = d != 0.0;
                if (k == "enabled") c.enabled = b;
                else if (k == "steady_view") c.steady_view = b;
                else if (k == "steady_height_hz") c.steady_height_hz = d;
                else if (k == "steady_side_hz") c.steady_side_hz = d;
                else if (k == "steady_max_cm") c.steady_max_cm = d;
                else if (k == "view_rotation") c.view_rotation = (int)d;
                else if (k == "rotation_smooth_hz") c.rotation_smooth_hz = d;
                else if (k == "fallen_blend_s") c.fallen_blend_s = d;
                else if (k == "helmet_follows_view") c.helmet_follows_view = b;
                else if (k == "hide_helmet") c.hide_helmet = (int)d;
                else if (k == "hide_helmet_key") c.hide_helmet_key = parse_key(v);
                else if (k == "visor_key") c.visor_key = parse_key(v);
                else if (k == "visor_speed_deg_s") c.visor_speed_deg_s = d;
                else if (k == "visor_max_deg_sallet") c.visor_max_deg_sallet = d;
                else if (k == "visor_max_deg_armet") c.visor_max_deg_armet = d;
                else if (k == "visor_moves_collision") c.visor_moves_collision = b;
                else if (k == "stats_log") c.stats_log = b;
                else if (k == "dev_open_map") c.dev_open_map = std::wstring(v.begin(), v.end());
                else if (k == "dev_force_first_person") c.dev_force_first_person = b;
                else if (k == "dev_walk_seconds") c.dev_walk_seconds = d;
                else if (k == "dev_walk_turn_deg") c.dev_walk_turn_deg = d;
                else if (k == "dev_walk_scale") c.dev_walk_scale = d;
                else if (k == "dev_visor_toggle_s") c.dev_visor_toggle_s = d;
                else if (k == "dev_ignore_vr") c.dev_ignore_vr = b;
                else if (k == "dev_trace_camera") c.dev_trace_camera = b;
                else FPV_LOG("Settings: unknown key '%s' ignored", k.c_str());
            }
            fclose(f);
        }
        if (c.hide_helmet_key < 0) c.hide_helmet_key = 0, FPV_LOG("Settings: hide_helmet_key not understood, no key");
        if (c.visor_key < 0) c.visor_key = 0, FPV_LOG("Settings: visor_key not understood, no key");
        {
            std::lock_guard<std::mutex> lock(g_cfg_mutex);
            g_cfg = c;
        }
        g_cfg_version.fetch_add(1);
        FPV_LOG("Settings: enabled %d, steady_view %d (height %.2f Hz, side %.2f Hz, max %.0f cm), view_rotation %d, hide_helmet %d, visor_key 0x%02X, hide_helmet_key 0x%02X",
                c.enabled, c.steady_view, c.steady_height_hz, c.steady_side_hz, c.steady_max_cm, c.view_rotation, c.hide_helmet, c.visor_key, c.hide_helmet_key);
    }
    Config config()
    {
        std::lock_guard<std::mutex> lock(g_cfg_mutex);
        return g_cfg;
    }

    // ---- objects the game frees ---------------------------------------------------------------------
    // Every component this mod keeps from one frame to the next sits in one of these slots; the engine
    // tells us what it frees and a freed one is cleared before it can be used again.
    constexpr int kSlots = 48;
    std::atomic<UObject*> g_slot[kSlots];
    struct FreedListener : Unreal::FUObjectDeleteListener
    {
        void NotifyUObjectDeleted(const Unreal::UObjectBase* object, int32_t) override
        {
            for (auto& s : g_slot)
            {
                UObject* expected = reinterpret_cast<UObject*>(const_cast<Unreal::UObjectBase*>(object));
                if (s.load(std::memory_order_relaxed) == expected) s.compare_exchange_strong(expected, nullptr);
            }
        }
        void OnUObjectArrayShutdown() override { Unreal::FUObjectArray::RemoveUObjectDeleteListener(this); }
    } g_freed_listener;
    // Slot numbers.
    enum : int
    {
        SlotCamera = 0,      // the First Person Camera moved this frame
        SlotProxy = 1,       // the visor's hit collision
        SlotProxyParent = 2, // CM_Helmet
        SlotVisor = 3,       // the worn visor
        SlotPawn = 4,        // the Willie the head wear was read from
        SlotWearFirst = 8,   // head wear pieces
        SlotWearLast = 27,
        SlotMovedFirst = 28, // pieces moved this frame (to put back)
        SlotMovedLast = 47,
    };
    UObject* slot(int i) { return g_slot[i].load(std::memory_order_relaxed); }
    void set_slot(int i, UObject* o) { g_slot[i].store(o, std::memory_order_relaxed); }

    // ---- reflection helpers (copied from the VR mod, game thread) ---------------------------------
    struct LookupKey
    {
        const void* owner;
        std::wstring name;
        bool operator==(const LookupKey& o) const { return owner == o.owner && name == o.name; }
    };
    struct LookupKeyHash
    {
        size_t operator()(const LookupKey& k) const { return std::hash<const void*>()(k.owner) * 31u ^ std::hash<std::wstring>()(k.name); }
    };
    std::unordered_map<LookupKey, void*, LookupKeyHash> g_props, g_funcs, g_params;
    FProperty* prop_chain(UObject* o, const TCHAR* name)
    {
        if (!o) return nullptr;
        LookupKey k{o->GetClassPrivate(), name};
        auto it = g_props.find(k);
        if (it != g_props.end()) return static_cast<FProperty*>(it->second);
        FProperty* p = (*o).GetPropertyByNameInChain(name);
        g_props[k] = p;
        return p;
    }
    UFunction* func_chain(UObject* o, const TCHAR* name)
    {
        if (!o) return nullptr;
        LookupKey k{o->GetClassPrivate(), name};
        auto it = g_funcs.find(k);
        if (it != g_funcs.end()) return static_cast<UFunction*>(it->second);
        UFunction* f = (*o).GetFunctionByNameInChain(name);
        g_funcs[k] = f;
        return f;
    }
    FProperty* func_param(UFunction* fn, const TCHAR* name)
    {
        if (!fn) return nullptr;
        LookupKey k{fn, name};
        auto it = g_params.find(k);
        if (it != g_params.end()) return static_cast<FProperty*>(it->second);
        FProperty* found = nullptr;
        for (FProperty* p : fn->ForEachProperty())
            if (p->GetName() == name)
            {
                found = p;
                break;
            }
        g_params[k] = found;
        return found;
    }
    // The game frees classes on a level change; the caches are keyed by class, so they are emptied then.
    void lookup_cache_clear()
    {
        g_props.clear();
        g_funcs.clear();
        g_params.clear();
    }

    UObject* object_property(UObject* owner, const TCHAR* name)
    {
        FProperty* p = prop_chain(owner, name);
        if (!p) return nullptr;
        return *reinterpret_cast<UObject**>(reinterpret_cast<uint8_t*>(owner) + p->GetOffset_Internal());
    }
    bool bool_property(UObject* owner, const TCHAR* name)
    {
        FProperty* property = prop_chain(owner, name);
        if (!property || property->GetClass().GetName() != STR("BoolProperty")) return false;
        auto* flag = static_cast<FBoolProperty*>(property);
        const uint8_t* byte = reinterpret_cast<const uint8_t*>(owner) + property->GetOffset_Internal() + flag->GetByteOffset();
        return (*byte & flag->GetFieldMask()) != 0;
    }
    void set_bool_property(UObject* owner, const TCHAR* name, bool value)
    {
        FProperty* property = prop_chain(owner, name);
        if (!property || property->GetClass().GetName() != STR("BoolProperty")) return;
        auto* flag = static_cast<FBoolProperty*>(property);
        uint8_t* byte = reinterpret_cast<uint8_t*>(owner) + property->GetOffset_Internal() + flag->GetByteOffset();
        if (value) *byte |= flag->GetFieldMask();
        else *byte &= (uint8_t)~flag->GetFieldMask();
    }
    UScriptStruct* struct_type(FProperty* property)
    {
        if (!property || property->GetClass().GetName() != STR("StructProperty")) return nullptr;
        return static_cast<FStructProperty*>(property)->GetStruct();
    }
    void read_three(const uint8_t* field, FProperty* property, double out[3])
    {
        out[0] = out[1] = out[2] = 0.0;
        UScriptStruct* type = struct_type(property);
        if (!type) return;
        int i = 0;
        for (FProperty* member : type->ForEachProperty())
        {
            if (i >= 3) break;
            auto kind = member->GetClass().GetName();
            const uint8_t* at = field + member->GetOffset_Internal();
            if (kind == STR("DoubleProperty")) out[i] = *reinterpret_cast<const double*>(at);
            else if (kind == STR("FloatProperty")) out[i] = *reinterpret_cast<const float*>(at);
            ++i;
        }
    }
    bool write_three(uint8_t* field, FProperty* property, double a, double b, double c)
    {
        UScriptStruct* type = struct_type(property);
        if (!type) return false;
        double values[3] = {a, b, c};
        int i = 0;
        for (FProperty* member : type->ForEachProperty())
        {
            if (i >= 3) break;
            auto kind = member->GetClass().GetName();
            uint8_t* at = field + member->GetOffset_Internal();
            if (kind == STR("DoubleProperty")) *reinterpret_cast<double*>(at) = values[i];
            else if (kind == STR("FloatProperty")) *reinterpret_cast<float*>(at) = (float)values[i];
            else return false;
            ++i;
        }
        return i == 3;
    }
    bool three_property(UObject* owner, const TCHAR* name, double out[3])
    {
        FProperty* p = prop_chain(owner, name);
        if (!p) return false;
        read_three(reinterpret_cast<uint8_t*>(owner) + p->GetOffset_Internal(), p, out);
        return true;
    }

    // A call to a Blueprint-callable function through ProcessEvent, parameters by name.
    struct Call
    {
        UObject* target = nullptr;
        UFunction* fn = nullptr;
        std::vector<uint8_t> buffer;
        Call(UObject* object, const TCHAR* name) : target(object)
        {
            fn = object ? func_chain(object, name) : nullptr;
            size_t size = 16;
            if (fn)
                for (FProperty* p : fn->ForEachProperty()) size = (std::max)(size, (size_t)p->GetOffset_Internal() + (size_t)p->GetSize());
            buffer.assign(size + 16, 0);
        }
        FProperty* param(const TCHAR* name) { return func_param(fn, name); }
        void three(const TCHAR* name, double a, double b, double c)
        {
            if (FProperty* p = param(name)) write_three(buffer.data() + p->GetOffset_Internal(), p, a, b, c);
        }
        void flag(const TCHAR* name, bool value)
        {
            FProperty* p = param(name);
            if (!p) return;
            auto* b = static_cast<FBoolProperty*>(p);
            uint8_t* at = buffer.data() + p->GetOffset_Internal() + b->GetByteOffset();
            if (value) *at |= b->GetFieldMask();
            else *at &= ~b->GetFieldMask();
        }
        void first_flag(bool value)
        {
            if (!fn) return;
            for (FProperty* p : fn->ForEachProperty())
            {
                if (p->GetClass().GetName() != STR("BoolProperty")) continue;
                auto* b = static_cast<FBoolProperty*>(p);
                uint8_t* at = buffer.data() + p->GetOffset_Internal() + b->GetByteOffset();
                if (value) *at |= b->GetFieldMask();
                else *at &= ~b->GetFieldMask();
                return;
            }
        }
        void name(const TCHAR* param_name, FName value)
        {
            if (FProperty* p = param(param_name)) *reinterpret_cast<FName*>(buffer.data() + p->GetOffset_Internal()) = value;
        }
        void object(const TCHAR* name, UObject* value)
        {
            if (FProperty* p = param(name)) *reinterpret_cast<UObject**>(buffer.data() + p->GetOffset_Internal()) = value;
        }
        void number(const TCHAR* name, double value)
        {
            FProperty* p = param(name);
            if (!p) return;
            uint8_t* at = buffer.data() + p->GetOffset_Internal();
            auto kind = p->GetClass().GetName();
            if (kind == STR("FloatProperty")) *reinterpret_cast<float*>(at) = (float)value;
            else if (kind == STR("DoubleProperty")) *reinterpret_cast<double*>(at) = value;
        }
        bool run()
        {
            if (!fn || !target) return false;
            target->ProcessEvent(fn, buffer.data());
            return true;
        }
        Vec3 vec(const TCHAR* name = STR("ReturnValue"))
        {
            double v[3] = {0, 0, 0};
            if (FProperty* p = param(name)) read_three(buffer.data() + p->GetOffset_Internal(), p, v);
            return {v[0], v[1], v[2]};
        }
        Quat rot(const TCHAR* name = STR("ReturnValue"))
        {
            Vec3 r = vec(name);
            return fpv::rot_to_quat(r.x, r.y, r.z);
        }
        bool result_flag(const TCHAR* name = STR("ReturnValue"))
        {
            FProperty* p = param(name);
            return p && *(buffer.data() + p->GetOffset_Internal()) != 0;
        }
        int32_t integer(const TCHAR* name = STR("ReturnValue"))
        {
            FProperty* p = param(name);
            return p ? *reinterpret_cast<int32_t*>(buffer.data() + p->GetOffset_Internal()) : -1;
        }
    };

    FName fname(const wchar_t* text)
    {
        static std::map<std::wstring, FName> cache;
        auto it = cache.find(text);
        if (it != cache.end()) return it->second;
        FName n(text, FNAME_Add);
        cache.emplace(text, n);
        return n;
    }
    Vec3 component_location(UObject* c)
    {
        Call k(c, STR("K2_GetComponentLocation"));
        k.run();
        return k.vec();
    }
    Quat component_rotation(UObject* c)
    {
        Call k(c, STR("K2_GetComponentRotation"));
        k.run();
        return k.rot();
    }
    Vec3 socket_location(UObject* mesh, FName bone)
    {
        Call c(mesh, STR("GetSocketLocation"));
        c.name(STR("InSocketName"), bone);
        c.run();
        return c.vec();
    }
    Quat socket_rotation(UObject* mesh, FName bone)
    {
        Call c(mesh, STR("GetSocketRotation"));
        c.name(STR("InSocketName"), bone);
        c.run();
        return c.rot();
    }
    bool has_bone(UObject* mesh, FName bone)
    {
        Call c(mesh, STR("GetBoneIndex"));
        c.name(STR("BoneName"), bone);
        return c.run() && c.integer() >= 0;
    }
    void set_world(UObject* c, const Vec3& at, const Quat& q)
    {
        Call k(c, STR("K2_SetWorldLocationAndRotation"));
        Rot r = fpv::quat_to_rot(q);
        k.three(STR("NewLocation"), at.x, at.y, at.z);
        k.three(STR("NewRotation"), r.pitch, r.yaw, r.roll);
        k.flag(STR("bSweep"), false);
        k.flag(STR("bTeleport"), true);
        k.run();
    }
    void set_relative(UObject* c, const double loc[3], const double rot[3])
    {
        Call k(c, STR("K2_SetRelativeLocationAndRotation"));
        k.three(STR("NewLocation"), loc[0], loc[1], loc[2]);
        k.three(STR("NewRotation"), rot[0], rot[1], rot[2]);
        k.flag(STR("bSweep"), false);
        k.flag(STR("bTeleport"), true);
        k.run();
    }
    bool component_has_tag(UObject* c, const wchar_t* tag)
    {
        Call has(c, STR("ComponentHasTag"));
        has.name(STR("Tag"), fname(tag));
        return has.run() && has.result_flag();
    }
    std::wstring lower_mesh_name(UObject* comp, const TCHAR* prop1, const TCHAR* prop2)
    {
        UObject* m = object_property(comp, prop1);
        if (!m && prop2) m = object_property(comp, prop2);
        std::wstring n = m ? m->GetName() : std::wstring();
        for (auto& ch : n) ch = (wchar_t)towlower(ch);
        return n;
    }
    struct RawArray
    {
        void** data;
        int32_t num, max;
    };
    void attached_static_meshes(UObject* root, std::vector<UObject*>& out, int depth = 0)
    {
        if (!root || depth > 6) return;
        if (depth > 0 && root->GetClassPrivate()->GetName().find(STR("StaticMeshComponent")) != std::wstring::npos) out.push_back(root);
        FProperty* p = prop_chain(root, STR("AttachChildren"));
        if (!p) return;
        const RawArray* kids = reinterpret_cast<const RawArray*>(reinterpret_cast<uint8_t*>(root) + p->GetOffset_Internal());
        for (int32_t i = 0; kids->data && i < kids->num && i < 256; ++i) attached_static_meshes(reinterpret_cast<UObject*>(kids->data[i]), out, depth + 1);
    }

    // ---- is the VR mod showing the game in a headset? ----------------------------------------------
    // UEngine keeps its stereo rendering device in a shared pointer that is empty in a flat game. The
    // offset is found from reflected neighbours, as the VR mod finds it (copied from its engine_slot.cpp).
    bool memory_readable(const void* address, size_t size)
    {
        if (!address) return false;
        const uint8_t* p = static_cast<const uint8_t*>(address);
        const uint8_t* end = p + size;
        while (p < end)
        {
            MEMORY_BASIC_INFORMATION mbi{};
            if (VirtualQuery(p, &mbi, sizeof(mbi)) == 0) return false;
            if (mbi.State != MEM_COMMIT) return false;
            if (mbi.Protect & (PAGE_GUARD | PAGE_NOACCESS)) return false;
            const DWORD readable = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
            if (!(mbi.Protect & readable)) return false;
            p = static_cast<const uint8_t*>(mbi.BaseAddress) + mbi.RegionSize;
        }
        return true;
    }
    bool address_in_game_image(const void* address)
    {
        static uintptr_t base = 0, limit = 0;
        if (!base)
        {
            HMODULE exe = GetModuleHandleW(nullptr);
            auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(exe);
            auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(reinterpret_cast<const uint8_t*>(exe) + dos->e_lfanew);
            base = reinterpret_cast<uintptr_t>(exe);
            limit = base + nt->OptionalHeader.SizeOfImage;
        }
        uintptr_t a = reinterpret_cast<uintptr_t>(address);
        return a >= base && a < limit;
    }
    uint64_t read_u64(const uint8_t* p)
    {
        uint64_t v;
        memcpy(&v, p, sizeof(v));
        return v;
    }
    bool looks_like_shared_ptr(const uint8_t* p)
    {
        const void* object = reinterpret_cast<const void*>(read_u64(p));
        const void* controller = reinterpret_cast<const void*>(read_u64(p + 8));
        if (!memory_readable(object, 16) || !memory_readable(controller, 16)) return false;
        const void* vtable = reinterpret_cast<const void*>(read_u64(static_cast<const uint8_t*>(controller)));
        if (!address_in_game_image(vtable)) return false;
        int32_t shared_count, weak_count;
        memcpy(&shared_count, static_cast<const uint8_t*>(controller) + 8, 4);
        memcpy(&weak_count, static_cast<const uint8_t*>(controller) + 12, 4);
        return shared_count >= 1 && shared_count < 100000 && weak_count >= 1 && weak_count < 100000;
    }
    bool all_zero(const uint8_t* p, size_t size)
    {
        for (size_t i = 0; i < size; ++i)
            if (p[i] != 0) return false;
        return true;
    }
    // Layout in UEngine (UE 5.4.4), each a 16-byte shared pointer: StereoRenderingDevice (empty in a
    // flat game), XRSystem (empty), ViewExtensions (always set), EyeTrackingDevice (empty).
    size_t find_stereo_slot_offset(const uint8_t* engine, size_t begin, size_t end)
    {
        begin = (begin + 7) & ~size_t(7);
        if (end < begin + 64 || !memory_readable(engine + begin, end - begin)) return 0;
        std::vector<size_t> candidates;
        for (size_t offset = begin; offset + 64 <= end; offset += 8)
        {
            const uint8_t* p = engine + offset;
            if (!all_zero(p, 32)) continue;
            if (!all_zero(p + 48, 16)) continue;
            if (!looks_like_shared_ptr(p + 32)) continue;
            candidates.push_back(offset);
        }
        if (candidates.size() == 1) return candidates[0];
        std::vector<size_t> confirmed;
        for (size_t c : candidates)
        {
            const uint8_t* p = engine + c;
            bool delegate_after = c + 0x58 <= end && all_zero(p + 0x40, 16) && read_u64(p + 0x50) == 2;
            bool map_before = c >= begin + 0x28 && read_u64(p - 0x28) == 0x0000008000000000ull && read_u64(p - 0x20) == 0x00000000FFFFFFFFull;
            if (delegate_after || map_before) confirmed.push_back(c);
        }
        return confirmed.size() == 1 ? confirmed[0] : 0;
    }
    UObject* g_engine = nullptr;
    size_t g_stereo_offset = 0;
    bool g_stereo_searched = false;
    bool g_in_vr = false;
    // Looked at once a second: the VR mod puts its device in the slot when it starts VR.
    void vr_check()
    {
        static double next = 0.0;
        double t = now_seconds();
        if (t < next || !g_engine) return;
        next = t + 1.0;
        if (!g_stereo_searched)
        {
            g_stereo_searched = true;
            size_t begin = 0x400, end = 0x1800;
            FProperty* before = prop_chain(g_engine, STR("SelectionHighlightIntensityBillboards"));
            FProperty* after = prop_chain(g_engine, STR("GlobalNetTravelCount"));
            if (before && after && after->GetOffset_Internal() > before->GetOffset_Internal())
                begin = (size_t)before->GetOffset_Internal() + 4, end = (size_t)after->GetOffset_Internal();
            g_stereo_offset = find_stereo_slot_offset(reinterpret_cast<const uint8_t*>(g_engine), begin, end);
            FPV_LOG(g_stereo_offset ? "Headset check: engine stereo slot at 0x%zX" : "Headset check: stereo slot not found (0x%zX); assuming a flat game", g_stereo_offset);
        }
        bool vr = false;
        if (g_stereo_offset) vr = read_u64(reinterpret_cast<const uint8_t*>(g_engine) + g_stereo_offset) != 0;
        if (vr != g_in_vr) FPV_LOG(vr ? "The game is showing in a headset (VR mod): this mod stands aside" : "Flat screen: this mod is active");
        g_in_vr = vr;
    }

    // ---- the player's Willie ------------------------------------------------------------------------
    UObject* find_player_controller()
    {
        UObject* viewport = object_property(g_engine, STR("GameViewport"));
        UObject* game_instance = object_property(viewport, STR("GameInstance"));
        if (!game_instance) return nullptr;
        FProperty* p = prop_chain(game_instance, STR("LocalPlayers"));
        if (!p) return nullptr;
        RawArray* players = reinterpret_cast<RawArray*>(reinterpret_cast<uint8_t*>(game_instance) + p->GetOffset_Internal());
        if (!players || players->num < 1 || !players->data) return nullptr;
        return object_property(static_cast<UObject*>(players->data[0]), STR("PlayerController"));
    }
    UObject* player_pawn() { return object_property(find_player_controller(), STR("Pawn")); }
    // A Willie: has the game's first-person camera.
    bool is_willie(UObject* pawn) { return pawn && prop_chain(pawn, STR("First Person Camera")) != nullptr; }
    // Down (fallen, asleep/knocked out, dead): the view goes back to the game's own.
    bool is_down(UObject* pawn) { return bool_property(pawn, STR("Fallen")) || bool_property(pawn, STR("Asleep")) || bool_property(pawn, STR("Dead")); }
    // The game's first-person camera is the one in use.
    bool first_person_view(UObject* pawn, UObject* cam)
    {
        if (!cam || !bool_property(pawn, STR("First Person"))) return false;
        UObject* active = object_property(pawn, STR("Active Camera"));
        return !active || active == cam;
    }

    // ---- head wear (pieces tagged "Head 2": helmet slot, "Head 1": hood, coif, cap) ------------------
    struct Wear
    {
        int slot_index; // in g_slot
        int head_slot;  // 2 helmet, 1 hood/coif/cap
    };
    std::vector<Wear> g_wear;
    double g_wear_scanned = -10.0;
    void wear_scan(UObject* pawn, UObject* body, bool force)
    {
        double t = now_seconds();
        if (!force && pawn == slot(SlotPawn) && t - g_wear_scanned < 0.5) return;
        g_wear_scanned = t;
        set_slot(SlotPawn, pawn);
        std::vector<Wear> found;
        Call kids(body, STR("GetChildrenComponents"));
        kids.flag(STR("bIncludeAllDescendants"), false);
        int next = SlotWearFirst;
        if (kids.run())
            if (FProperty* cp = kids.param(STR("Children")))
            {
                RawArray* arr = reinterpret_cast<RawArray*>(kids.buffer.data() + cp->GetOffset_Internal());
                for (int32_t i = 0; arr->data && i < arr->num && i < 512 && next <= SlotWearLast; ++i)
                {
                    UObject* c = static_cast<UObject*>(arr->data[i]);
                    if (!c || c->GetClassPrivate()->GetName().find(STR("SkeletalMeshComponent")) == std::wstring::npos) continue;
                    int head = component_has_tag(c, L"Head 2") ? 2 : component_has_tag(c, L"Head 1") ? 1 : 0;
                    if (!head) continue;
                    set_slot(next, c);
                    found.push_back(Wear{next, head});
                    ++next;
                }
            }
        for (int i = next; i <= SlotWearLast; ++i) set_slot(i, nullptr);
        bool changed = found.size() != g_wear.size();
        for (size_t i = 0; !changed && i < found.size(); ++i) changed = found[i].head_slot != g_wear[i].head_slot;
        g_wear = found;
        static size_t logged = (size_t)-1;
        if (changed || logged != found.size())
        {
            logged = found.size();
            std::string names;
            for (const Wear& w : found)
                if (UObject* c = slot(w.slot_index)) names += (names.empty() ? "" : ", ") + narrow(lower_mesh_name(c, STR("SkeletalMesh"), STR("SkeletalMeshAsset"))) + (w.head_slot == 2 ? " (Head 2)" : " (Head 1)");
            FPV_LOG("Head wear: %zu piece(s)%s%s", found.size(), names.empty() ? "" : ": ", names.c_str());
        }
    }

    // ---- invisible helmets -------------------------------------------------------------------------
    // Hidden = owner-no-see: you don't see it, everyone else does, its shadow stays and it still protects.
    std::vector<UObject*> g_hidden;
    void set_owner_hidden(UObject* c, bool hidden)
    {
        Call see(c, STR("SetOwnerNoSee"));
        see.first_flag(hidden);
        see.run();
        Call shadow(c, STR("SetCastHiddenShadow"));
        shadow.first_flag(hidden);
        shadow.run();
    }
    void hide_update(int mode, bool first_person)
    {
        std::vector<UObject*> want;
        if (first_person && mode > 0)
            for (const Wear& w : g_wear)
                if (UObject* c = slot(w.slot_index))
                    if (mode == 2 || w.head_slot == 2) want.push_back(c);
        // Pieces shown again. g_hidden can hold freed pieces: only ones still in a slot are touched.
        for (UObject* c : g_hidden)
            if (std::find(want.begin(), want.end(), c) == want.end())
                for (const Wear& w : g_wear)
                    if (slot(w.slot_index) == c)
                    {
                        set_owner_hidden(c, false);
                        FPV_LOG("Helmets: %s drawn in your view again", narrow(lower_mesh_name(c, STR("SkeletalMesh"), STR("SkeletalMeshAsset"))).c_str());
                    }
        for (UObject* c : want)
            if (std::find(g_hidden.begin(), g_hidden.end(), c) == g_hidden.end())
            {
                set_owner_hidden(c, true);
                FPV_LOG("Helmets: %s hidden from your view (others still see it, its shadow stays; bOwnerNoSee now %d)", narrow(lower_mesh_name(c, STR("SkeletalMesh"), STR("SkeletalMeshAsset"))).c_str(),
                        (int)bool_property(c, STR("bOwnerNoSee")));
            }
        g_hidden = want;
    }
    bool is_hidden(UObject* c) { return std::find(g_hidden.begin(), g_hidden.end(), c) != g_hidden.end(); }

    // ---- visor ---------------------------------------------------------------------------------------
    // Each visor is its own worn skeletal mesh on the head (tagged "Head 2"). Hinges are in the head
    // bone's frame (x side, y forward, z up, cm), measured from each visor mesh (same table as the VR
    // mod). Raised = turned about the head's +x through the hinge, front going up.
    struct VisorShape
    {
        const wchar_t* mesh; // lower case
        double hinge_y, hinge_z;
        bool armet;
    };
    const VisorShape kVisorShapes[] = {
            {L"sk_armor_head_sallet_visor_visor_a_002", 2.93, 11.72, false},
            {L"sk_armor_head_sallet_visor_visor_b_002", 2.888, 9.0, false},
            {L"sk_armor_head_sallet_visor_visor_c_002", 3.70, 9.95, false},
            {L"sk_armor_head_sallet_visor_visor_d_002", 3.07, 8.77, false},
            {L"sk_armor_head_sallet_visor_a_visor_001", 3.34, 11.37, false},
            {L"sk_armor_head_sallet_visor_a_visor", 3.34, 11.37, false},
            {L"sk_armor_head_sallet_visor_b_visor", 2.59, 9.48, false},
            {L"sk_armor_head_armet_visor_002", 5.78, 10.60, true},
            {L"sk_armor_head_armet_visor_a", 4.69, 9.82, true},
            {L"sk_armor_head_armet_visor_a_b", 4.69, 9.82, true},
            {L"sk_armor_head_armet_visor_a_g", 4.69, 9.82, true},
            {L"sk_armor_head_armet_visor_a_r", 4.69, 9.82, true},
    };
    struct VisorState
    {
        const VisorShape* shape = nullptr;
        bool want_up = false;
        double deg = 0.0;
        double proxy_deg = 0.0, proxy_at = -10.0;
        Vec3 proxy_base_loc;
        Quat proxy_base_rot;
        bool head_bone = false; // the visor's own skeleton has a head bone
    } g_visor;
    double visor_max(const Config& c) { return g_visor.shape && g_visor.shape->armet ? c.visor_max_deg_armet : c.visor_max_deg_sallet; }

    void visor_find_proxy(UObject* pawn, UObject* visor, const std::wstring& visor_mesh)
    {
        set_slot(SlotProxy, nullptr);
        set_slot(SlotProxyParent, nullptr);
        g_visor.proxy_deg = 0.0;
        UObject* helmet = object_property(pawn, STR("CM_Helmet"));
        if (!helmet) return;
        // On CM_Helmet: the static mesh named as the visor's mesh with cm_ for sk_; if none, the one proxy
        // with "visor" in its name that isn't named after another piece on the head.
        std::wstring want = visor_mesh.size() > 3 ? visor_mesh.substr(3) : visor_mesh;
        std::vector<std::wstring> others;
        for (const Wear& w : g_wear)
            if (UObject* c = slot(w.slot_index))
                if (c != visor)
                {
                    std::wstring o = lower_mesh_name(c, STR("SkeletalMesh"), STR("SkeletalMeshAsset"));
                    if (o.size() > 3) others.push_back(o.substr(3));
                }
        std::vector<UObject*> parts, loose;
        attached_static_meshes(helmet, parts);
        UObject* proxy = nullptr;
        for (UObject* c : parts)
        {
            std::wstring n = lower_mesh_name(c, STR("StaticMesh"), nullptr);
            std::wstring rest = n.size() > 3 ? n.substr(3) : std::wstring();
            if (rest == want && !proxy) proxy = c;
            else if (rest.find(L"visor") != std::wstring::npos && std::find(others.begin(), others.end(), rest) == others.end()) loose.push_back(c);
        }
        if (!proxy && loose.size() == 1) proxy = loose[0];
        if (!proxy)
        {
            FPV_LOG("Visor: its hit collision was not found on CM_Helmet: a raised visor still guards your face");
            return;
        }
        set_slot(SlotProxy, proxy);
        set_slot(SlotProxyParent, helmet);
        Quat pr = component_rotation(helmet);
        g_visor.proxy_base_loc = pr.inverse().rotate(component_location(proxy) - component_location(helmet));
        g_visor.proxy_base_rot = (pr.inverse() * component_rotation(proxy)).normalized();
        FPV_LOG("Visor: its hit collision is %s; it turns with the visor", narrow(lower_mesh_name(proxy, STR("StaticMesh"), nullptr)).c_str());
    }

    void visor_find(UObject* pawn)
    {
        UObject* cur = slot(SlotVisor);
        if (cur && std::any_of(g_wear.begin(), g_wear.end(), [&](const Wear& w) { return slot(w.slot_index) == cur; })) return;
        if (cur || g_visor.shape) FPV_LOG("Visor: off your head");
        set_slot(SlotVisor, nullptr);
        g_visor = VisorState{};
        set_slot(SlotProxy, nullptr);
        set_slot(SlotProxyParent, nullptr);
        for (const Wear& w : g_wear)
        {
            UObject* c = slot(w.slot_index);
            if (!c) continue;
            std::wstring n = lower_mesh_name(c, STR("SkeletalMesh"), STR("SkeletalMeshAsset"));
            if (n.find(L"visor") == std::wstring::npos) continue;
            for (const VisorShape& v : kVisorShapes)
                if (n == v.mesh)
                {
                    set_slot(SlotVisor, c);
                    g_visor.shape = &v;
                    g_visor.head_bone = has_bone(c, fname(L"head"));
                    visor_find_proxy(pawn, c, n);
                    FPV_LOG("Visor: wearing %s (%s, hinge %.2f cm forward %.2f cm up of the head bone): the visor key raises and lowers it", narrow(n).c_str(),
                            v.armet ? "armet" : "sallet", v.hinge_y, v.hinge_z);
                    return;
                }
        }
    }

    // The hit collision to the visor's angle (game thread, start of a frame: it re-welds onto CM_Helmet,
    // so only every 5 deg, at most 5 a second while it turns, and once exactly where it stops).
    void visor_proxy_update(const Config& cfg, UObject* body)
    {
        UObject* proxy = slot(SlotProxy);
        UObject* parent = slot(SlotProxyParent);
        if (!proxy || !parent || !g_visor.shape || !body) return;
        double want = cfg.visor_moves_collision ? g_visor.deg : 0.0;
        double diff = std::fabs(want - g_visor.proxy_deg);
        if (diff < 0.01) return;
        bool settled = g_visor.deg == 0.0 || g_visor.deg == visor_max(cfg);
        double t = now_seconds();
        if (!settled && (diff < 5.0 || t - g_visor.proxy_at < 0.2)) return;
        Vec3 head = socket_location(body, fname(L"head"));
        Quat head_rot = socket_rotation(body, fname(L"head"));
        Quat pr = component_rotation(parent);
        Vec3 base_at = component_location(parent) + pr.rotate(g_visor.proxy_base_loc);
        Quat base_rot = (pr * g_visor.proxy_base_rot).normalized();
        Vec3 hinge = head + head_rot.rotate(Vec3{0.0, g_visor.shape->hinge_y, g_visor.shape->hinge_z});
        Quat q = fpv::quat_axis_angle(head_rot.rotate(Vec3{1.0, 0.0, 0.0}), want * fpv::kDegToRad);
        set_world(proxy, hinge + q.rotate(base_at - hinge), (q * base_rot).normalized());
        g_visor.proxy_deg = want;
        g_visor.proxy_at = t;
        FPV_LOG("Visor: hit collision turned to %.0f deg", want);
    }

    // ---- keys (UE4SS calls these on its own thread: they only set flags) -------------------------------
    std::atomic<int> g_visor_presses{0};
    std::atomic<bool> g_trace_camera{false}; // dev_trace_camera
    std::atomic<int> g_hide_presses{0};
    std::atomic<int> g_hide_override{-1}; // the hide key's choice for this session (-1: the ini's)

    // ---- the steady view ---------------------------------------------------------------------------
    // Critically damped follow (no overshoot), one axis.
    struct Follow
    {
        double x = 0.0, v = 0.0;
        void reset(double to) { x = to, v = 0.0; }
        void step(double target, double hz, double dt)
        {
            if (hz <= 0.0)
            {
                reset(target);
                return;
            }
            double omega = 2.0 * fpv::kPi * hz;
            double k = omega * dt;
            double e = 1.0 / (1.0 + k + 0.48 * k * k + 0.235 * k * k * k);
            double change = x - target;
            double temp = (v + omega * change) * dt;
            v = (v - omega * temp) * e;
            x = target + (change + temp) * e;
        }
    };
    struct Steady
    {
        UObject* pawn = nullptr; // compared only, never used to call
        bool valid = false;
        Follow off[3];           // the view's offset from his capsule, world axes
        Quat rot;                // view_rotation 1
        double blend = 0.0;      // 1 steady, 0 the game's own view
        double last_t = 0.0;
    } g_steady;

    // What was moved for this frame's picture, put back at the start of the next frame.
    struct Moved
    {
        int slot_index;
        double loc[3], rot[3];
    };
    std::vector<Moved> g_moved;
    bool save_relative(int slot_index, UObject* c)
    {
        for (const Moved& m : g_moved)
            if (m.slot_index == slot_index) return true;
        FProperty* lp = prop_chain(c, STR("RelativeLocation"));
        FProperty* rp = prop_chain(c, STR("RelativeRotation"));
        if (!lp || !rp) return false;
        Moved m{slot_index, {0, 0, 0}, {0, 0, 0}};
        read_three(reinterpret_cast<uint8_t*>(c) + lp->GetOffset_Internal(), lp, m.loc);
        read_three(reinterpret_cast<uint8_t*>(c) + rp->GetOffset_Internal(), rp, m.rot);
        set_slot(slot_index, c);
        g_moved.push_back(m);
        return true;
    }
    void restore_moved()
    {
        for (auto it = g_moved.rbegin(); it != g_moved.rend(); ++it)
            if (UObject* c = slot(it->slot_index)) set_relative(c, it->loc, it->rot);
        for (const Moved& m : g_moved) set_slot(m.slot_index, nullptr);
        g_moved.clear();
    }

    // Once-a-second numbers: how far the game's own view and the steady view moved against his capsule.
    struct Stats
    {
        int n = 0;
        double t0 = 0.0;
        double raw_z[2] = {1e9, -1e9}, out_z[2] = {1e9, -1e9}, raw_side[2] = {1e9, -1e9}, out_side[2] = {1e9, -1e9};
        double raw_turn = 0.0, out_turn = 0.0; // summed frame-to-frame turn, deg
        double speed_sum = 0.0, gap_max = 0.0;
        int at_limit = 0; // frames the view was held at steady_max_cm
        // Summed frame-to-frame movement against his capsule (the bobbing itself), cm: up/down and across the ground.
        double raw_path_z = 0.0, out_path_z = 0.0, raw_path_xy = 0.0, out_path_xy = 0.0;
        double moved = 0.0, time = 0.0; // the capsule's ground travel and the time it took (speed)
        Quat last_raw, last_out;
        Vec3 last_raw_off, last_out_off, last_base;
        bool have_last = false;
        void add(double v, double r[2])
        {
            r[0] = (std::min)(r[0], v);
            r[1] = (std::max)(r[1], v);
        }
    } g_stats;

    int g_camera_calls = 0;

    // The view as the camera manager has it this frame: in the game's place and direction, out ours.
    struct ViewIO
    {
        Vec3 in_at;
        Quat in_rot;
        Vec3 out_at;
        Quat out_rot;
        bool changed = false;
    };

    // At the moment the engine makes the view: the camera manager's camera-shake modifier is asked to
    // modify the view (CameraModifier::BlueprintModifyCamera), every frame after physics, the body's final
    // pose and the game's own camera (the First Person Camera's place), and before the shakes are added.
    // (PlayerCameraManager::BlueprintUpdateCamera, the first choice, is never run by this game.)
    void on_camera_update(UObject* pawn, ViewIO& io)
    {
        ++g_camera_calls;
        Config cfg = config();
        if (!cfg.enabled || (g_in_vr && !cfg.dev_ignore_vr) || !is_willie(pawn)) return;
        UObject* cam = object_property(pawn, STR("First Person Camera"));
        UObject* body = object_property(pawn, STR("Mesh"));
        UObject* capsule = object_property(pawn, STR("CapsuleComponent"));
        if (!cam || !body || !capsule) return;
        // The view must be the one through his First Person Camera (not a photo-mode or free camera).
        bool fp = first_person_view(pawn, cam) && fpv::length(io.in_at - component_location(cam)) < 30.0;
        double t = now_seconds();
        double dt = t - g_steady.last_t;
        g_steady.last_t = t;
        if (!fp || pawn != g_steady.pawn || dt > 0.25 || dt <= 0.0)
        {
            g_steady.valid = false;
            g_steady.pawn = pawn;
        }
        if (!fp) return;
        if (dt <= 0.0 || dt > 0.1) dt = 1.0 / 60.0;

        Vec3 raw_at = io.in_at;
        Quat raw_rot = io.in_rot;
        Vec3 base = component_location(capsule);
        Vec3 off = raw_at - base;
        bool down = is_down(pawn);
        if (!g_steady.valid)
        {
            for (int i = 0; i < 3; ++i) g_steady.off[i].reset(i == 0 ? off.x : i == 1 ? off.y : off.z);
            g_steady.rot = raw_rot;
            g_steady.blend = down ? 0.0 : 1.0;
            g_steady.valid = true;
        }
        // Down: the game's own view (blended), steady again once he is up.
        double blend_rate = cfg.fallen_blend_s > 0.0 ? dt / cfg.fallen_blend_s : 1.0;
        g_steady.blend = (std::max)(0.0, (std::min)(1.0, g_steady.blend + (down ? -blend_rate : blend_rate)));
        g_steady.off[0].step(off.x, cfg.steady_side_hz, dt);
        g_steady.off[1].step(off.y, cfg.steady_side_hz, dt);
        g_steady.off[2].step(off.z, cfg.steady_height_hz, dt);
        Vec3 smooth{g_steady.off[0].x, g_steady.off[1].x, g_steady.off[2].x};
        Vec3 gap = smooth - off;
        double gap_len = fpv::length(gap);
        bool at_limit = gap_len > cfg.steady_max_cm && gap_len > 1e-6;
        if (at_limit)
        {
            // Never further than steady_max_cm from the game's own spot: the follow is pulled along.
            gap = gap * (cfg.steady_max_cm / gap_len);
            smooth = off + gap;
            g_steady.off[0].x = smooth.x, g_steady.off[1].x = smooth.y, g_steady.off[2].x = smooth.z;
        }
        g_steady.rot = fpv::slerp(g_steady.rot, raw_rot, cfg.rotation_smooth_hz > 0.0 ? 1.0 - std::exp(-2.0 * fpv::kPi * cfg.rotation_smooth_hz * dt) : 1.0);

        Vec3 want_at = raw_at;
        Quat want_rot = raw_rot;
        double b = g_steady.blend;
        if (cfg.steady_view && b > 0.0)
        {
            want_at = fpv::lerp(raw_at, base + smooth, b);
            Quat steady_rot = raw_rot;
            if (cfg.view_rotation == 1) steady_rot = g_steady.rot;
            else if (cfg.view_rotation == 2)
            {
                double cr[3];
                if (three_property(object_property(pawn, STR("Controller")), STR("ControlRotation"), cr)) steady_rot = fpv::rot_to_quat(cr[0], cr[1], 0.0);
            }
            want_rot = fpv::slerp(raw_rot, steady_rot, b);
        }

        if (cfg.stats_log)
        {
            Stats& s = g_stats;
            if (s.n == 0) s.t0 = t;
            Vec3 fwd = fpv::quat_from_yaw_deg(fpv::quat_yaw_deg(raw_rot)).rotate(Vec3{0, 1, 0});
            s.add(off.z, s.raw_z);
            s.add(want_at.z - base.z, s.out_z);
            s.add(fpv::dot(off, fwd), s.raw_side);
            s.add(fpv::dot(want_at - base, fwd), s.out_side);
            Vec3 out_off = want_at - base;
            if (s.have_last)
            {
                s.raw_turn += fpv::angle_deg(raw_rot, s.last_raw), s.out_turn += fpv::angle_deg(want_rot, s.last_out);
                Vec3 dr = off - s.last_raw_off, dout = out_off - s.last_out_off, db = base - s.last_base;
                s.raw_path_z += std::fabs(dr.z), s.out_path_z += std::fabs(dout.z);
                s.raw_path_xy += std::sqrt(dr.x * dr.x + dr.y * dr.y), s.out_path_xy += std::sqrt(dout.x * dout.x + dout.y * dout.y);
                s.moved += std::sqrt(db.x * db.x + db.y * db.y), s.time += dt;
            }
            s.last_raw = raw_rot, s.last_out = want_rot, s.last_raw_off = off, s.last_out_off = out_off, s.last_base = base, s.have_last = true;
            s.gap_max = (std::max)(s.gap_max, fpv::length(want_at - raw_at));
            if (at_limit && b > 0.0 && cfg.steady_view) ++s.at_limit;
            ++s.n;
            if (t - s.t0 >= 1.0)
            {
                FPV_LOG("Stats: %d frames, speed %.0f cm/s, down %d, blend %.2f | height range game %.2f cm, steady %.2f cm | side range game %.2f cm, steady %.2f cm | turn game %.1f deg, steady %.1f deg | "
                        "path up/down game %.1f cm, steady %.1f cm | path across game %.1f cm, steady %.1f cm | steady view up to %.1f cm from the game's, at the limit %d%% of frames",
                        s.n, s.time > 0.0 ? s.moved / s.time : 0.0, down ? 1 : 0, b, s.raw_z[1] - s.raw_z[0], s.out_z[1] - s.out_z[0], s.raw_side[1] - s.raw_side[0], s.out_side[1] - s.out_side[0],
                        s.raw_turn, s.out_turn, s.raw_path_z, s.out_path_z, s.raw_path_xy, s.out_path_xy, s.gap_max, s.n ? 100 * s.at_limit / s.n : 0);
                Stats next{};
                next.last_raw = s.last_raw, next.last_out = s.last_out, next.last_raw_off = s.last_raw_off, next.last_out_off = s.last_out_off, next.last_base = s.last_base;
                next.have_last = true;
                s = next;
            }
        }

        // Head wear drawn where the steady view puts his head: the change from the game's view to ours.
        Quat d_rot = (want_rot * raw_rot.inverse()).normalized();
        auto moved_by_view = [&](const Vec3& p) { return want_at + d_rot.rotate(p - raw_at); };
        bool view_moved = fpv::length(want_at - raw_at) > 0.01 || fpv::angle_deg(want_rot, raw_rot) > 0.01;
        if (view_moved)
        {
            // The view itself (the camera component stays where the game put it).
            io.out_at = want_at;
            io.out_rot = want_rot;
            io.changed = true;
        }

        int moved_index = SlotMovedFirst;
        UObject* visor = slot(SlotVisor);
        for (const Wear& w : g_wear)
        {
            UObject* c = slot(w.slot_index);
            if (!c || is_hidden(c) || moved_index > SlotMovedLast) continue;
            bool follow = cfg.helmet_follows_view && view_moved;
            bool raise = c == visor && g_visor.shape && g_visor.deg > 0.05;
            if (!follow && !raise) continue;
            if (!save_relative(moved_index, c)) continue;
            ++moved_index;
            Vec3 at = component_location(c);
            Quat rot = component_rotation(c);
            if (follow)
            {
                at = moved_by_view(at);
                rot = (d_rot * rot).normalized();
            }
            if (raise)
            {
                // About its hinge on his head bone, as drawn (moved with the view when it follows).
                UObject* ref = g_visor.head_bone ? c : body;
                Vec3 head = socket_location(ref, fname(L"head"));
                Quat head_rot = socket_rotation(ref, fname(L"head"));
                if (follow)
                {
                    // Its head bone as drawn: moved with the view (the sockets still read the place before this move).
                    head = moved_by_view(head);
                    head_rot = (d_rot * head_rot).normalized();
                }
                Vec3 hinge = head + head_rot.rotate(Vec3{0.0, g_visor.shape->hinge_y, g_visor.shape->hinge_z});
                Quat q = fpv::quat_axis_angle(head_rot.rotate(Vec3{1.0, 0.0, 0.0}), g_visor.deg * fpv::kDegToRad);
                at = hinge + q.rotate(at - hinge);
                rot = (q * rot).normalized();
            }
            set_world(c, at, rot);
            if (raise && cfg.stats_log)
            {
                // Check: the drawn visor's turn against the drawn helmet frame (the view's change).
                static double said = 0.0;
                if (t - said >= 1.0)
                {
                    said = t;
                    Quat drawn = component_rotation(c);
                    Quat body_rot = (d_rot * component_rotation(body)).normalized();
                    FPV_LOG("Visor check: wanted %.1f deg, drawn %.1f deg turned from his body's frame; hide_helmet active %d", g_visor.deg, fpv::angle_deg(drawn, body_rot),
                            (int)g_hidden.size());
                }
            }
        }
    }

    // ---- start of every frame (game thread) ---------------------------------------------------------
    UFunction* g_update_camera_fn = nullptr;
    double g_started = 0.0;
    bool g_map_opened = false;
    UObject* g_last_level_pawn = nullptr; // compared only
    double g_pawn_since = 0.0;
    double g_next_visor_test = 0.0;
    bool g_warned_hook = false;
    double g_fp_since = -1.0;

    struct ConsoleCommandParams
    {
        UObject* WorldContextObject;
        FString Command;
        UObject* SpecificPlayer;
    };
    void run_console(const std::wstring& command)
    {
        static UFunction* fn = UObjectGlobals::StaticFindObject<UFunction*>(nullptr, nullptr, STR("/Script/Engine.KismetSystemLibrary:ExecuteConsoleCommand"));
        static UObject* cdo = UObjectGlobals::StaticFindObject<UObject*>(nullptr, nullptr, STR("/Script/Engine.Default__KismetSystemLibrary"));
        UObject* viewport = object_property(g_engine, STR("GameViewport"));
        if (!fn || !cdo || !viewport) return;
        ConsoleCommandParams params{viewport, FString(command.c_str()), nullptr};
        cdo->ProcessEvent(fn, &params);
        FPV_LOG("Test: console '%s'", narrow(command).c_str());
    }

    void dev_tick(const Config& cfg, UObject* pawn, double t)
    {
        // Opened once the menu has had a player controller for 8 s (sooner, on a busy PC, the load can stall);
        // again if no Willie came within 40 s.
        static double controller_since = -1.0, opened_at = -1.0;
        static int opens = 0;
        if (!cfg.dev_open_map.empty())
        {
            if (controller_since < 0.0 && find_player_controller()) controller_since = t;
            bool willie = pawn && is_willie(pawn);
            if (!g_map_opened && controller_since >= 0.0 && t - controller_since > 8.0)
            {
                g_map_opened = true, opened_at = t, ++opens;
                run_console(L"open " + cfg.dev_open_map);
            }
            else if (g_map_opened && !willie && g_last_level_pawn == nullptr && opens < 2 && t - opened_at > 40.0)
            {
                opened_at = t, ++opens;
                FPV_LOG("Test: no Willie 40 s after the open: opening again");
                run_console(L"open " + cfg.dev_open_map);
            }
        }
        if (!pawn || !is_willie(pawn)) return;
        if (pawn != g_last_level_pawn)
        {
            g_last_level_pawn = pawn;
            g_pawn_since = t;
            FPV_LOG("Player Willie: %s", narrow(pawn->GetFullName()).c_str());
        }
        double age = t - g_pawn_since;
        if (cfg.dev_force_first_person && age > 3.0 && !bool_property(pawn, STR("First Person")))
        {
            set_bool_property(pawn, STR("First Person"), true);
            Call c(pawn, STR("Start Up First Person Event"));
            c.run();
            FPV_LOG("Test: first person turned on (%s)", c.fn ? "Start Up First Person Event" : "event not found");
        }
        if (cfg.dev_walk_seconds > 0.0 && age > 6.0)
        {
            // Forward for dev_walk_seconds, stand 2 s, turn round, again (walking backwards makes him stumble).
            double walk = age - 6.0;
            double each = cfg.dev_walk_seconds;
            double phase = std::fmod(walk, each + 2.0);
            double dir = phase < each ? 1.0 : 0.0;
            // Turned round over the middle second of standing still, as a mouse would (turned at once, he falls).
            static double last_t = t;
            double tick_dt = (std::min)(0.1, t - last_t);
            last_t = t;
            UObject* ctl = object_property(pawn, STR("Controller"));
            if (phase >= each + 0.5 && phase < each + 1.5 && ctl)
            {
                double cr[3] = {0, 0, 0};
                three_property(ctl, STR("ControlRotation"), cr);
                Call set(ctl, STR("SetControlRotation"));
                set.three(STR("NewRotation"), cr[0], cr[1] + 180.0 * tick_dt, 0.0);
                set.run();
            }
            if (dir != 0.0)
            {
                double cr[3] = {0, 0, 0};
                three_property(ctl, STR("ControlRotation"), cr);
                if (cfg.dev_walk_turn_deg != 0.0 && ctl)
                {
                    Call turn(ctl, STR("AddYawInput"));
                    turn.number(STR("Val"), cfg.dev_walk_turn_deg * (1.0 / 60.0) / (std::max)(0.1, each));
                    turn.run();
                }
                Vec3 fwd = fpv::quat_from_yaw_deg(cr[1]).rotate(Vec3{1, 0, 0});
                Call move(pawn, STR("AddMovementInput"));
                move.three(STR("WorldDirection"), fwd.x * dir, fwd.y * dir, 0.0);
                move.number(STR("ScaleValue"), cfg.dev_walk_scale);
                move.flag(STR("bForce"), false);
                move.run();
            }
        }
        if (cfg.dev_visor_toggle_s > 0.0 && age > 6.0 && t >= g_next_visor_test)
        {
            g_next_visor_test = t + cfg.dev_visor_toggle_s;
            g_visor_presses.fetch_add(1);
            FPV_LOG("Test: visor key pressed");
        }
    }

    void game_tick(UObject* engine, double)
    {
        g_engine = engine;
        double t = now_seconds();
        if (g_started == 0.0) g_started = t;
        // The picture is taken: the camera and the head wear go back to where the game put them.
        restore_moved();
        static double cfg_check = 0.0;
        if (t - cfg_check >= 1.0) cfg_check = t, config_load(false);
        vr_check();
        Config cfg = config();
        g_trace_camera.store(cfg.dev_trace_camera, std::memory_order_relaxed);
        UObject* pawn = player_pawn();
        // A new Willie (new level or respawn): classes may have been freed, so the name caches start again.
        static UObject* cache_pawn = nullptr;
        if (pawn != cache_pawn)
        {
            cache_pawn = pawn;
            lookup_cache_clear();
            pawn = player_pawn();
        }
        dev_tick(cfg, pawn, t);
        if (!cfg.enabled || (g_in_vr && !cfg.dev_ignore_vr) || !is_willie(pawn))
        {
            if (!g_hidden.empty()) hide_update(0, false);
            return;
        }
        UObject* body = object_property(pawn, STR("Mesh"));
        UObject* cam = object_property(pawn, STR("First Person Camera"));
        if (!body) return;
        wear_scan(pawn, body, false);
        visor_find(pawn);
        bool fp = first_person_view(pawn, cam);
        // Keys.
        int hide = g_hide_override.load() >= 0 ? g_hide_override.load() : cfg.hide_helmet;
        for (int n = g_hide_presses.exchange(0); n > 0; --n)
        {
            hide = (hide + 1) % 3;
            g_hide_override.store(hide);
            FPV_LOG("Key: helmets %s", hide == 0 ? "drawn" : hide == 1 ? "hidden (helmets and visors)" : "hidden (everything on the head)");
        }
        hide_update(hide, fp);
        for (int n = g_visor_presses.exchange(0); n > 0; --n)
        {
            if (!g_visor.shape)
            {
                FPV_LOG("Key: visor key pressed, but no raisable visor is worn");
                continue;
            }
            g_visor.want_up = !g_visor.want_up;
            FPV_LOG("Key: visor %s", g_visor.want_up ? "up" : "down");
        }
        if (g_visor.shape)
        {
            double target = g_visor.want_up ? visor_max(cfg) : 0.0;
            static double last = t;
            double step = cfg.visor_speed_deg_s > 0.0 ? cfg.visor_speed_deg_s * (std::min)(0.1, t - last) : 1e9;
            if (g_visor.deg < target) g_visor.deg = (std::min)(target, g_visor.deg + step);
            else if (g_visor.deg > target) g_visor.deg = (std::max)(target, g_visor.deg - step);
            last = t;
            visor_proxy_update(cfg, body);
        }
        // The hook never ran: say so once (the steady view then does nothing).
        if (fp)
        {
            if (g_fp_since < 0.0) g_fp_since = t, g_camera_calls = 0;
            if (!g_warned_hook && t - g_fp_since > 10.0 && g_camera_calls == 0)
            {
                g_warned_hook = true;
                FPV_LOG("WARNING: the camera update hook never ran in 10 s of first person: steady view and visor drawing are off");
            }
        }
        else g_fp_since = -1.0;
    }

    void process_event_pre(Hook::TCallbackIterationData<void>&, UObject* context, UFunction* function, void* parms)
    {
        if (g_trace_camera.load(std::memory_order_relaxed) && context && function)
        {
            static std::vector<std::wstring> seen;
            std::wstring cls = context->GetClassPrivate()->GetName(), fn = function->GetName();
            if ((cls.find(STR("Camera")) != std::wstring::npos || fn.find(STR("Camera")) != std::wstring::npos) && seen.size() < 200)
            {
                std::wstring key = cls + L"." + fn;
                if (std::find(seen.begin(), seen.end(), key) == seen.end())
                {
                    seen.push_back(key);
                    FPV_LOG("Trace: %s (%s)", narrow(key).c_str(), function == g_update_camera_fn ? "the hooked one" : "other");
                }
            }
        }
        if (!g_update_camera_fn || function != g_update_camera_fn || !parms || !context) return;
        // Only the camera-shake modifier (one per camera manager, always on) of the player's own camera
        // manager: the shakes it adds after this still go on top of the steady view.
        static UClass* shake_class = nullptr;
        UClass* cls = context->GetClassPrivate();
        if (cls != shake_class)
        {
            if (cls->GetName() != STR("CameraModifier_CameraShake")) return;
            shake_class = cls;
        }
        UObject* pc = find_player_controller();
        if (!pc || object_property(context, STR("CameraOwner")) != object_property(pc, STR("PlayerCameraManager"))) return;
        // BlueprintModifyCamera(DeltaTime, ViewLocation, ViewRotation, FOV, &NewViewLocation, &NewViewRotation, &NewFOV):
        // the New* values are what the view becomes.
        FProperty* in_loc = func_param(function, STR("ViewLocation"));
        FProperty* in_rot = func_param(function, STR("ViewRotation"));
        FProperty* out_loc = func_param(function, STR("NewViewLocation"));
        FProperty* out_rot = func_param(function, STR("NewViewRotation"));
        if (!in_loc || !in_rot || !out_loc || !out_rot) return;
        uint8_t* base = static_cast<uint8_t*>(parms);
        double l[3], r[3];
        read_three(base + in_loc->GetOffset_Internal(), in_loc, l);
        read_three(base + in_rot->GetOffset_Internal(), in_rot, r);
        ViewIO io;
        io.in_at = {l[0], l[1], l[2]};
        io.in_rot = fpv::rot_to_quat(r[0], r[1], r[2]);
        on_camera_update(object_property(pc, STR("Pawn")), io);
        if (!io.changed) return;
        Rot o = fpv::quat_to_rot(io.out_rot);
        write_three(base + out_loc->GetOffset_Internal(), out_loc, io.out_at.x, io.out_at.y, io.out_at.z);
        write_three(base + out_rot->GetOffset_Internal(), out_rot, o.pitch, o.yaw, o.roll);
    }
} // namespace

class FirstPersonView : public CppUserModBase
{
  public:
    FirstPersonView() : CppUserModBase()
    {
        ModName = STR("FirstPersonView");
        ModVersion = STR("0.1.0");
        ModDescription = STR("Steady first-person view, invisible helmets and a visor key for flat-screen Half Sword");
        ModAuthors = STR("Half-Sword-VR contributors");
        FPV_LOG("FirstPersonView 0.1.0 loaded from %s", narrow(mod_folder().wstring()).c_str());
        config_load(true);
    }
    ~FirstPersonView() override = default;

    auto on_unreal_init() -> void override
    {
        Unreal::FUObjectArray::AddUObjectDeleteListener(&g_freed_listener);
        g_update_camera_fn = UObjectGlobals::StaticFindObject<UFunction*>(nullptr, nullptr, STR("/Script/Engine.CameraModifier:BlueprintModifyCamera"));
        FPV_LOG(g_update_camera_fn ? "Camera hook: CameraModifier.BlueprintModifyCamera found" : "WARNING: CameraModifier.BlueprintModifyCamera not found: no steady view");
        Hook::RegisterProcessEventPreCallback(&process_event_pre, {false, false, STR("FirstPersonView"), STR("CameraUpdate")});
        Hook::RegisterEngineTickPreCallback([](auto&, UEngine* engine, float delta_seconds, bool) { game_tick(reinterpret_cast<UObject*>(engine), delta_seconds); },
                                            {false, false, STR("FirstPersonView"), STR("Tick")});
        Config c = config();
        // Keys are read when the mod starts (a changed key in the ini needs a game restart).
        if (c.visor_key > 0) register_keydown_event(static_cast<Input::Key>(c.visor_key), [] { g_visor_presses.fetch_add(1); });
        if (c.hide_helmet_key > 0) register_keydown_event(static_cast<Input::Key>(c.hide_helmet_key), [] { g_hide_presses.fetch_add(1); });
        Output::send<LogLevel::Verbose>(STR("[FirstPersonView] started, see Mods\\FirstPersonView\\FirstPersonView.log\n"));
    }
};

#define FIRSTPERSONVIEW_API __declspec(dllexport)
extern "C"
{
    FIRSTPERSONVIEW_API RC::CppUserModBase* start_mod() { return new FirstPersonView(); }
    FIRSTPERSONVIEW_API void uninstall_mod(RC::CppUserModBase* mod) { delete mod; }
}
