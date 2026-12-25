#include "ofxr_menu.hpp"

#include "controllers.hpp"
#include "log.hpp"
#include "xr_loader.hpp"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>

namespace hsvr
{
    namespace
    {
        enum class Phase
        {
            closed,
            focusing, // the game window was just brought to the front: OFXR hooks it on its next frame
            toggling, // F10 given, waiting to see the menu open or close
            open,
            draining, // closed, but a button that worked it is still held: the game must not see that press
        };
        struct State
        {
            Phase phase = Phase::closed;
            double phase_at = 0.0;
            double chord_since = -1.0;
            bool chord_spent = false;
            bool seen_before = false; // the menu was up when F10 was given
            int tries = 0;
            HWND window = nullptr;
            bool a_down = false; // our left mouse button is down
            bool a_was = false, b_was = false;
            float rem_x = 0.0f, rem_y = 0.0f, rem_wheel = 0.0f;
            double last = 0.0;
        };
        State st;
        std::atomic<bool> g_busy{false};
        double g_quiet_until = 0.0;

        BOOL CALLBACK find_game_window(HWND w, LPARAM out)
        {
            DWORD pid = 0;
            wchar_t cls[32]{};
            GetWindowThreadProcessId(w, &pid);
            if (pid != GetCurrentProcessId() || !IsWindowVisible(w) || !GetClassNameW(w, cls, 32) || wcscmp(cls, L"UnrealWindow") != 0) return TRUE;
            *reinterpret_cast<HWND*>(out) = w;
            return FALSE;
        }

        // Windows lets a program take the front only if it had the last input event: an empty mouse move of our own gives it that.
        bool bring_to_front(HWND w)
        {
            if (IsIconic(w)) ShowWindow(w, SW_RESTORE);
            INPUT none{};
            none.type = INPUT_MOUSE;
            SendInput(1, &none, sizeof none);
            SetForegroundWindow(w);
            return GetForegroundWindow() == w;
        }

        // OFXR has no call that says whether its menu is up. But while it is, OFXR answers Windows' "do you take WM_UNICHAR?"
        // question for the game window itself (its window_proc returns TRUE); the game's own answer is no. Asking changes nothing.
        bool menu_seen(HWND w)
        {
            DWORD_PTR answer = 0;
            return SendMessageTimeoutW(w, WM_UNICHAR, UNICODE_NOCHAR, 0, SMTO_ABORTIFHUNG, 50, &answer) && answer == TRUE;
        }

        void set_phase(Phase p, double now)
        {
            st.phase = p;
            st.phase_at = now;
            if (p != Phase::closed) g_quiet_until = now + 0.5;
            controllers_capture_buttons(kCaptureOfxrMenu, p != Phase::closed);
        }

        // Straight to the game window's own message queue, so no other program can get it.
        void give_f10(double now)
        {
            const LPARAM scan = (LPARAM)0x44 << 16;
            st.seen_before = menu_seen(st.window);
            PostMessageW(st.window, WM_KEYDOWN, VK_F10, scan | 1);
            PostMessageW(st.window, WM_KEYUP, VK_F10, scan | 1 | (LPARAM)0xC0000000);
            ++st.tries;
            set_phase(Phase::toggling, now);
        }

        void mouse(DWORD flags, LONG dx, LONG dy, DWORD data)
        {
            INPUT in{};
            in.type = INPUT_MOUSE;
            in.mi.dwFlags = flags;
            in.mi.dx = dx;
            in.mi.dy = dy;
            in.mi.mouseData = data;
            SendInput(1, &in, sizeof in);
        }
        void let_go()
        {
            if (st.a_down) mouse(MOUSEEVENTF_LEFTUP, 0, 0, 0);
            st.a_down = false;
        }

        void start_toggle(double now)
        {
            st.tries = 0;
            let_go();
            st.window = nullptr;
            EnumWindows(find_game_window, reinterpret_cast<LPARAM>(&st.window));
            if (!st.window)
            {
                HSVR_LOG("OFXR menu: both bumpers held, but the game window was not found");
                return;
            }
            if (GetForegroundWindow() == st.window)
            {
                give_f10(now);
                return;
            }
            bool ok = bring_to_front(st.window);
            HSVR_LOG("OFXR menu: the game window was not in front; %s", ok ? "brought it there" : "asked Windows for it");
            set_phase(Phase::focusing, now);
        }

        float curve(float v) // dead zone, then finer near the middle
        {
            float m = (std::min)(1.0f, (std::max)(0.0f, (std::fabs(v) - 0.15f) / 0.85f));
            return std::copysign(m * m, v);
        }

        void drive(const Config& cfg, const ControllerState& s, bool live, double now)
        {
            const float dt = (float)(std::min)(0.1, (std::max)(0.0, now - st.last));
            if (!live)
            {
                let_go();
                return;
            }
            const HandState &l = s.hand[0], &r = s.hand[1];
            // One count of a relative move is one pixel of OFXR's 1024 x 768 menu.
            st.rem_x += curve(r.stick_x) * (float)cfg.ofxr_menu_pointer_speed * dt;
            st.rem_y -= curve(r.stick_y) * (float)cfg.ofxr_menu_pointer_speed * dt;
            LONG dx = (LONG)st.rem_x, dy = (LONG)st.rem_y;
            st.rem_x -= dx, st.rem_y -= dy;
            if (dx || dy) mouse(MOUSEEVENTF_MOVE, dx, dy, 0);
            st.rem_wheel += curve(l.stick_y) * 8.0f * WHEEL_DELTA * dt;
            if (std::fabs(st.rem_wheel) >= 12.0f)
            {
                int w = (int)st.rem_wheel;
                st.rem_wheel -= w;
                mouse(MOUSEEVENTF_WHEEL, 0, 0, (DWORD)w);
            }
            if (r.primary && !st.a_was && !st.a_down)
            {
                mouse(MOUSEEVENTF_LEFTDOWN, 0, 0, 0);
                st.a_down = true;
                controllers_buzz(1, 0.15f);
            }
            else if (!r.primary)
                let_go();
            const bool b = r.secondary && !st.b_was;
            st.a_was = r.primary, st.b_was = r.secondary;
            if (b)
            {
                HSVR_LOG("OFXR menu: B pressed, closing it");
                start_toggle(now);
            }
        }
    } // namespace

    bool ofxr_menu_busy() { return g_busy.load(); }

    void ofxr_menu_tick(const Config& cfg)
    {
        const double now = now_seconds();
        const ControllerState s = controllers_state_raw();
        const bool live = s.active && s.focused;

        // Both bumpers, and nothing but the bumpers.
        const bool chord = live && cfg.ofxr_menu_input == 1 && s.hand[0].bumper && s.hand[1].bumper;
        if (!chord)
        {
            st.chord_since = -1.0;
            st.chord_spent = false;
        }
        else
        {
            if (st.chord_since < 0.0) st.chord_since = now;
            if (!st.chord_spent && now - st.chord_since >= cfg.ofxr_menu_hold_s)
            {
                st.chord_spent = true;
                controllers_buzz(0, 0.3f);
                controllers_buzz(1, 0.3f);
                if (!xr_layer_loaded("XR_APILAYER_OFXRBridge"))
                    HSVR_LOG("OFXR menu: both bumpers held, but OFXR-Bridge is not loaded in this session");
                else if (st.phase == Phase::closed || st.phase == Phase::draining || st.phase == Phase::open)
                {
                    HSVR_LOG("OFXR menu: both bumpers held %.2f s: %s it", now - st.chord_since, st.phase == Phase::open ? "closing" : "opening");
                    start_toggle(now);
                }
            }
        }

        switch (st.phase)
        {
        case Phase::closed:
            break;
        case Phase::focusing:
            if (GetForegroundWindow() == st.window && now - st.phase_at >= 0.15) give_f10(now);
            else if (now - st.phase_at > 1.0)
            {
                HSVR_LOG("OFXR menu: Windows kept another program in front, so OFXR cannot take the menu key");
                set_phase(Phase::draining, now);
            }
            break;
        case Phase::toggling:
        {
            const bool seen = menu_seen(st.window);
            if (seen != st.seen_before)
            {
                HSVR_LOG("OFXR menu: %s", seen ? "open (right stick points, A clicks, left stick scrolls, B or both bumpers close)" : "closed");
                st.rem_x = st.rem_y = st.rem_wheel = 0.0f;
                // A button already held as it opens is no click.
                st.a_was = s.hand[1].primary, st.b_was = s.hand[1].secondary;
                set_phase(seen ? Phase::open : Phase::draining, now);
            }
            else if (now - st.phase_at > 0.8)
            {
                if (st.tries < 2 && GetForegroundWindow() == st.window) give_f10(now);
                else
                {
                    HSVR_LOG("OFXR menu: OFXR did not answer its menu key (F10)");
                    set_phase(Phase::draining, now);
                }
            }
            break;
        }
        case Phase::open:
            // Never move the mouse into another program.
            if (GetForegroundWindow() != st.window || !menu_seen(st.window))
            {
                HSVR_LOG("OFXR menu: closed by itself (Escape, F10, or another window came to the front)");
                let_go();
                set_phase(Phase::draining, now);
            }
            else
                drive(cfg, s, live, now);
            break;
        case Phase::draining:
        {
            bool held = false;
            for (const HandState& h : s.hand)
                if (h.primary || h.secondary || h.stick_click || std::fabs(h.stick_x) > 0.3f || std::fabs(h.stick_y) > 0.3f) held = true;
            if (!held || !live) set_phase(Phase::closed, now);
            break;
        }
        }
        st.last = now;
        if (st.phase != Phase::closed) g_quiet_until = now + 0.5;
        g_busy.store(st.phase != Phase::closed || now < g_quiet_until);
    }
} // namespace hsvr
