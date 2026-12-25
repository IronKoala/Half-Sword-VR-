#include "tuner.hpp"

#include "log.hpp"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <mutex>
#include <string>

namespace hsvr
{
    namespace
    {
        // ---- what the arms apply right now, from flat_kind_tuning / swing_cap_kind_k ----
        std::mutex g_live_mutex;
        TunerLive g_live[2];
        double g_cap[2] = {1.0, 1.0};

        // ---- the picture handed to the render thread ----
        std::mutex g_frame_mutex;
        TunerFrame g_frame;
        std::vector<uint32_t> g_pixels; // RGBA

        const char* const kKindKey[9] = {"", "sword1h", "sword2h", "mace1h", "mace2h", "axe1h", "axe2h", "polearm", "dagger"};
        const char* const kKindName[9] = {"none", "Sword 1H", "Sword 2H", "Mace 1H", "Mace 2H", "Axe / hammer 1H", "Axe / hammer 2H", "Polearm",
                                          "Dagger / knife"};
        const char* const kValKey[24] = {"lag_small", "lag_big", "stop_small", "stop_big", "turn_small", "turn_big", "lag_two_small", "lag_two_big",
                                         "stop_two_small", "stop_two_big", "lag_med", "stop_med", "turn_med", "lag_two_med", "stop_two_med",
                                         "trail_small", "trail_big", "trail_two_small", "trail_two_big", "trail_med", "trail_two_med",
                                         "turn_two_small", "turn_two_big", "turn_two_med"};
        const char* const kCapKey[6] = {"cap_small", "cap_big", "cap_two_small", "cap_two_big", "cap_med", "cap_two_med"};

        // The five values a line edits: for one hand and two, the pose_kind (or pose_kind_cap) index of small, big, med.
        struct Param
        {
            const char* label;
            const char* help;
            bool cap; // pose_kind_cap, not pose_kind
            int one[3];
            int two[3];
            double lo, hi;
        };
        const Param kParams[5] = {
            {"Arm pull", "higher: your hand keeps up with the controller (less lag)", false, {0, 1, 10}, {6, 7, 13}, 0.02, 10.0},
            {"Wrist stiffness", "higher: the weapon's angle keeps up (less trail)", false, {15, 16, 19}, {17, 18, 20}, 0.02, 10.0},
            {"Stopping", "higher: less overshoot when you stop a swing", false, {2, 3, 11}, {8, 9, 14}, 0.02, 10.0},
            {"Wrist strength", "higher: heavy weapons turn more easily (feel lighter)", false, {4, 5, 12}, {21, 22, 23}, 0.02, 10.0},
            {"Swing speed cap", "higher: faster swings allowed", true, {0, 1, 4}, {2, 3, 5}, 0.05, 5.0},
        };
        constexpr int kRowKind = 0, kRowHands = 1, kRowFirstParam = 2, kRows = 7;
        const double kSteps[3] = {0.01, 0.05, 0.20};

        struct State
        {
            bool open = false;
            bool chord_spent = false;
            double chord_since = -1.0;
            int row = kRowFirstParam + 1;
            int step = 1;
            int kind_sel = 0;  // 0 = the weapon in your hand, else 1..8
            int hands_sel = 0; // 0 = as you hold it, 1 one hand, 2 two hands
            double rep_y_at = -1.0, rep_x_at = -1.0;
            int rep_x_count = 0;
            bool a_was = false, b_was = false;
            // Values written this game, by ini key: what you see before the reload catches up, and what each was first.
            std::map<std::string, double> shadow, baseline, pending;
            double last_change = -1.0;
            double saved_at = -1.0;
            std::string message;
            double message_at = -1.0;
            double drawn_at = -1.0;
            std::string drawn_sig;
            XrPoseRaw pose;
            float width_m = 0.4f;
            // The picture.
            HDC dc = nullptr;
            HBITMAP bmp = nullptr;
            uint32_t* bits = nullptr;
            HFONT f_title = nullptr, f_row = nullptr, f_small = nullptr, f_value = nullptr;
        };
        State st;

        std::string key_of(int kind, const Param& p, int idx)
        {
            return std::string("pose_kind_") + kKindKey[kind] + "_" + (p.cap ? kCapKey[idx] : kValKey[idx]);
        }
        double stored(const Config& cfg, int kind, const Param& p, int idx)
        {
            auto it = st.shadow.find(key_of(kind, p, idx));
            if (it != st.shadow.end()) return it->second;
            return p.cap ? cfg.pose_kind_cap[kind][idx] : cfg.pose_kind[kind][idx];
        }
        double med_at(const Config& cfg) { return (std::min)(0.95, (std::max)(0.05, cfg.pose_kind_med_at)); }
        // As dllmain's flat_kind_tuning / swing_cap_kind_k: log space from small (a 0) to big (a 1) through med at pose_kind_med_at.
        double interp(double lo, double hi, double mid, double a, double am, double floor_v)
        {
            lo = (std::max)(floor_v, lo), hi = (std::max)(floor_v, hi);
            if (mid <= 0.0) return std::exp(std::log(lo) + (std::log(hi) - std::log(lo)) * a);
            mid = (std::max)(floor_v, mid);
            return a <= am ? std::exp(std::log(lo) + (std::log(mid) - std::log(lo)) * (a / am))
                           : std::exp(std::log(mid) + (std::log(hi) - std::log(mid)) * ((a - am) / (1.0 - am)));
        }
        const int* idx_of(const Param& p, bool two) { return two ? p.two : p.one; }
        double effective(const Config& cfg, int kind, const Param& p, bool two, double a)
        {
            const int* ix = idx_of(p, two);
            return interp(stored(cfg, kind, p, ix[0]), stored(cfg, kind, p, ix[1]), stored(cfg, kind, p, ix[2]), a, med_at(cfg), p.cap ? 0.05 : 0.01);
        }

        void put(const std::string& key, double v, double old)
        {
            if (!st.baseline.count(key)) st.baseline[key] = old;
            st.shadow[key] = v;
            st.pending[key] = v;
            st.last_change = now_seconds();
        }

        // Moves what you feel at your size (a) to `target`: the medium value is pinned first (if not set) so that small, medium
        // and giga stay apart, then the end nearest your size is moved so the value at your size is exactly the target.
        void set_effective(const Config& cfg, int kind, const Param& p, bool two, double a, double target)
        {
            const int* ix = idx_of(p, two);
            const double am = med_at(cfg), fl = p.cap ? 0.05 : 0.01;
            target = (std::min)(p.hi, (std::max)(p.lo, target));
            double lo = stored(cfg, kind, p, ix[0]), hi = stored(cfg, kind, p, ix[1]), mid = stored(cfg, kind, p, ix[2]);
            if (mid <= 0.0)
            {
                mid = interp(lo, hi, -1.0, am, am, fl);
                put(key_of(kind, p, ix[2]), mid, -1.0);
            }
            double now = interp(lo, hi, mid, a, am, fl);
            int anchor;
            double w; // the anchor's weight at a (log space)
            if (a <= am)
            {
                double t = a / am;
                anchor = t >= 0.5 ? ix[2] : ix[0];
                w = t >= 0.5 ? t : 1.0 - t;
            }
            else
            {
                double t = (a - am) / (1.0 - am);
                anchor = t >= 0.5 ? ix[1] : ix[2];
                w = t >= 0.5 ? t : 1.0 - t;
            }
            double old = stored(cfg, kind, p, anchor);
            double cur = anchor == ix[2] ? mid : old;
            double nv = std::exp(std::log((std::max)(fl, cur)) + (std::log(target) - std::log(now)) / (std::max)(0.3, w));
            nv = (std::min)(10.0, (std::max)(fl, nv));
            put(key_of(kind, p, anchor), nv, old);
        }

        void flush(bool force)
        {
            if (st.pending.empty()) return;
            if (!force && now_seconds() - st.last_change < 0.35) return;
            for (auto& kv : st.pending)
            {
                char b[32];
                snprintf(b, sizeof b, "%.4g", kv.second);
                config_set(kv.first, b);
            }
            st.pending.clear();
            config_reload_if_changed(true);
            st.saved_at = now_seconds();
        }

        TunerLive pick_live(double& cap)
        {
            std::lock_guard<std::mutex> lock(g_live_mutex);
            double now = now_seconds();
            for (int side : {1, 0})
                if (g_live[side].valid && now - g_live[side].at < 0.5)
                {
                    cap = g_cap[side];
                    return g_live[side];
                }
            cap = 1.0;
            return TunerLive{};
        }

        std::wstring clean_name(const wchar_t* n)
        {
            std::wstring s(n);
            if (s.rfind(L"ModularWeapon", 0) == 0) return L"Made weapon";
            size_t c = s.rfind(L"_C_");
            if (c != std::wstring::npos) s = s.substr(0, c);
            if (s.rfind(L"BP_", 0) == 0) s = s.substr(3);
            for (auto& ch : s)
                if (ch == L'_') ch = L' ';
            return s;
        }

        void ensure_canvas()
        {
            if (st.dc) return;
            HDC screen = GetDC(nullptr);
            st.dc = CreateCompatibleDC(screen);
            ReleaseDC(nullptr, screen);
            BITMAPINFO bi{};
            bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
            bi.bmiHeader.biWidth = kTunerWidth;
            bi.bmiHeader.biHeight = -kTunerHeight; // top-down
            bi.bmiHeader.biPlanes = 1;
            bi.bmiHeader.biBitCount = 32;
            bi.bmiHeader.biCompression = BI_RGB;
            void* bits = nullptr;
            st.bmp = CreateDIBSection(st.dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
            st.bits = static_cast<uint32_t*>(bits);
            SelectObject(st.dc, st.bmp);
            auto font = [](int h, int weight) {
                return CreateFontW(-h, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                   ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
            };
            st.f_title = font(40, FW_BOLD);
            st.f_row = font(32, FW_SEMIBOLD);
            st.f_value = font(38, FW_BOLD);
            st.f_small = font(23, FW_NORMAL);
            SetBkMode(st.dc, TRANSPARENT);
        }

        void fill(int x, int y, int w, int h, COLORREF c)
        {
            RECT r{x, y, x + w, y + h};
            HBRUSH b = CreateSolidBrush(c);
            FillRect(st.dc, &r, b);
            DeleteObject(b);
        }
        void text(HFONT f, COLORREF c, int x, int y, int w, int h, const std::wstring& s, UINT align = DT_LEFT)
        {
            SelectObject(st.dc, f);
            SetTextColor(st.dc, c);
            RECT r{x, y, x + w, y + h};
            DrawTextW(st.dc, s.c_str(), (int)s.size(), &r, align | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
        }
        std::wstring widen(const std::string& s) { return std::wstring(s.begin(), s.end()); }
        std::wstring fmt(const wchar_t* f, double v)
        {
            wchar_t b[64];
            swprintf_s(b, f, v);
            return b;
        }

        // Draws the panel and hands it over when it changed.
        void draw(const Config& cfg, const TunerLive& live, double live_cap, int kind, bool two, double a)
        {
            const double now = now_seconds();
            // What is on the panel, to redraw only on a change.
            std::string sig;
            {
                char b[256];
                snprintf(b, sizeof b, "%d|%d|%d|%d|%d|%d|%.3f|%d|%d|%zu|%d|", st.row, st.step, st.kind_sel, st.hands_sel, kind, two ? 1 : 0, a,
                         live.valid ? 1 : 0, (int)(live.mass_kg * 100), st.pending.size(), now - st.saved_at < 2.0 ? 1 : 0);
                sig = b;
                if (kind > 0)
                    for (const Param& p : kParams)
                    {
                        snprintf(b, sizeof b, "%.4f,", effective(cfg, kind, p, two, a));
                        sig += b;
                    }
                sig += now - st.message_at < 3.0 ? st.message : std::string();
                if (live.valid) sig += std::to_string(std::hash<std::wstring>()(live.name));
            }
            if (sig == st.drawn_sig && now - st.drawn_at < 1.0) return;
            st.drawn_sig = sig;
            st.drawn_at = now;
            ensure_canvas();
            if (!st.bits) return;

            const COLORREF bg = RGB(16, 18, 23), panel = RGB(28, 31, 38), sel = RGB(46, 84, 140), white = RGB(240, 240, 240),
                           grey = RGB(150, 156, 168), amber = RGB(255, 190, 80), green = RGB(110, 220, 130), blue = RGB(120, 180, 255);
            const int W = kTunerWidth, H = kTunerHeight, M = 24;
            fill(0, 0, W, H, bg);
            fill(0, 0, W, 4, blue);
            text(st.f_title, white, M, 14, W - 2 * M, 50, L"WEAPON TUNING");
            text(st.f_small, grey, M, 14, W - 2 * M, 50, std::wstring(L"step ") + fmt(L"%.0f%%", kSteps[st.step] * 100.0), DT_RIGHT);

            int y = 72;
            std::wstring holding;
            if (live.valid)
            {
                holding = clean_name(live.name);
                if (live.mass_kg > 0.0) holding += fmt(L"   %.2f kg", live.mass_kg);
                holding += live.side == 0 ? L"   (left hand)" : L"   (right hand)";
            }
            else
                holding = L"Not holding a weapon: pick a kind below";
            text(st.f_small, grey, M, y, W - 2 * M, 30, holding);
            y += 30;
            const double am = med_at(cfg);
            const wchar_t* size_name = a < am * 0.5 ? L"small" : a > am + (1.0 - am) * 0.5 ? L"big" : L"medium";
            text(st.f_small, grey, M, y, W - 2 * M, 30, std::wstring(L"Willie: ") + size_name + fmt(L" (size %.2f)", a) + L"   values below are for this size");
            y += 40;

            auto row_box = [&](int r, int h) {
                fill(M - 8, y, W - 2 * M + 16, h - 6, st.row == r ? sel : panel);
                if (st.row == r) fill(M - 8, y, 6, h - 6, amber);
            };
            // Kind.
            row_box(kRowKind, 64);
            text(st.f_row, white, M + 8, y, 260, 58, L"Weapon kind");
            {
                std::wstring v = st.kind_sel == 0 ? std::wstring(L"in hand: ") + widen(kKindName[kind]) : widen(kKindName[kind]);
                text(st.f_row, kind > 0 ? amber : grey, M + 220, y, W - 2 * M - 236, 58, std::wstring(L"\u2039 ") + v + L" \u203A", DT_RIGHT);
            }
            y += 64;
            row_box(kRowHands, 64);
            text(st.f_row, white, M + 8, y, 260, 58, L"Held in");
            {
                std::wstring v = two ? L"two hands" : L"one hand";
                if (st.hands_sel == 0) v = L"as held: " + v;
                text(st.f_row, amber, M + 220, y, W - 2 * M - 236, 58, std::wstring(L"\u2039 ") + v + L" \u203A", DT_RIGHT);
            }
            y += 72;

            for (int i = 0; i < 5; ++i)
            {
                const Param& p = kParams[i];
                const int r = kRowFirstParam + i;
                row_box(r, 92);
                text(st.f_row, white, M + 8, y + 2, 400, 46, widen(p.label));
                if (kind > 0)
                {
                    double v = effective(cfg, kind, p, two, a);
                    text(st.f_value, st.row == r ? amber : white, M + 300, y + 2, W - 2 * M - 316, 46, fmt(L"x%.2f", v), DT_RIGHT);
                    // What it was before you changed it this game.
                    bool changed = false;
                    const int* ix = idx_of(p, two);
                    for (int k = 0; k < 3; ++k)
                        if (st.baseline.count(key_of(kind, p, ix[k]))) changed = true;
                    std::wstring h = widen(p.help);
                    if (changed)
                    {
                        auto at = [&](int k) {
                            auto it = st.baseline.find(key_of(kind, p, ix[k]));
                            return it != st.baseline.end() ? it->second : stored(cfg, kind, p, ix[k]);
                        };
                        double was = interp(at(0), at(1), at(2), a, am, p.cap ? 0.05 : 0.01);
                        text(st.f_small, amber, M + 8, y + 48, W - 2 * M - 16, 34, fmt(L"was x%.2f   (B puts it back)", was));
                    }
                    else
                        text(st.f_small, grey, M + 8, y + 48, W - 2 * M - 16, 34, h);
                }
                else
                    text(st.f_small, grey, M + 8, y + 48, W - 2 * M - 16, 34, L"no tuning for this item (fists, shields, flails)");
                y += 92;
            }
            (void)live_cap;

            y += 6;
            text(st.f_small, grey, M, y, W - 2 * M, 28, L"Right stick \u2191\u2193 pick a line, \u2190\u2192 change it (hold to repeat)");
            y += 28;
            text(st.f_small, grey, M, y, W - 2 * M, 28, L"A step size   B undo the line   both sticks held: close");
            y += 32;
            if (now - st.message_at < 3.0)
                text(st.f_small, amber, M, y, W - 2 * M, 30, widen(st.message));
            else if (!st.pending.empty())
                text(st.f_small, amber, M, y, W - 2 * M, 30, L"Saving...");
            else if (now - st.saved_at < 2.0)
                text(st.f_small, green, M, y, W - 2 * M, 30, L"Saved to the ini: you feel it on the next swing");

            GdiFlush();
            std::lock_guard<std::mutex> lock(g_frame_mutex);
            g_pixels.resize((size_t)W * H);
            bool same = true;
            for (size_t i = 0; i < g_pixels.size(); ++i)
            {
                uint32_t p = st.bits[i]; // BGRA in memory: 0x00RRGGBB
                uint32_t rgba = ((p >> 16) & 0xFF) | (p & 0xFF00) | ((p & 0xFF) << 16) | 0xFF000000u;
                if (g_pixels[i] != rgba) same = false, g_pixels[i] = rgba;
            }
            if (!same) ++g_frame.generation;
        }

        void place(const Config& cfg)
        {
            ControllerState s = controllers_state_raw();
            XrPoseRaw head;
            head.py = 1.6f;
            if (s.head_valid) head = s.head;
            // The head's forward without roll or pitch.
            double x = 0, y = 0, z = -1, qx = head.qx, qy = head.qy, qz = head.qz, qw = head.qw;
            double tx = 2 * (qy * z - qz * y), ty = 2 * (qz * x - qx * z), tz = 2 * (qx * y - qy * x);
            double fx = x + qw * tx + (qy * tz - qz * ty), fz = z + qw * tz + (qx * ty - qy * tx);
            double yaw = std::atan2(-fx, -fz);
            double f[3] = {-std::sin(yaw), 0, -std::cos(yaw)}, r[3] = {std::cos(yaw), 0, -std::sin(yaw)};
            double d = (std::max)(0.25, cfg.tuner_distance_m), l = cfg.tuner_left_m;
            double p[3] = {head.px + f[0] * d - r[0] * l, head.py - 0.10, head.pz + f[2] * d - r[2] * l};
            double dir[2] = {head.px - p[0], head.pz - p[2]};
            double th = std::atan2(dir[0], dir[1]);
            st.pose.px = (float)p[0], st.pose.py = (float)p[1], st.pose.pz = (float)p[2];
            st.pose.qx = 0.0f, st.pose.qy = (float)std::sin(th * 0.5), st.pose.qz = 0.0f, st.pose.qw = (float)std::cos(th * 0.5);
            st.width_m = (float)(std::max)(0.15, cfg.tuner_width_m);
        }

        void set_open(const Config& cfg, bool open, const char* why)
        {
            if (st.open == open) return;
            st.open = open;
            controllers_capture_buttons(kCaptureTuner, open);
            if (open)
            {
                place(cfg);
                st.drawn_sig.clear();
                st.rep_x_at = st.rep_y_at = -1.0;
                ControllerState s = controllers_state_raw();
                st.a_was = s.hand[1].primary, st.b_was = s.hand[1].secondary;
            }
            else
                flush(true);
            {
                std::lock_guard<std::mutex> lock(g_frame_mutex);
                g_frame.open = open;
                g_frame.pose = st.pose;
                g_frame.width_m = st.width_m;
            }
            controllers_buzz(1, 0.3f);
            HSVR_LOG("Tuner: %s (%s)", open ? "opened" : "closed", why);
        }
    } // namespace

    void tuner_note_live(const TunerLive& live)
    {
        if (live.side < 0 || live.side > 1) return;
        std::lock_guard<std::mutex> lock(g_live_mutex);
        g_live[live.side] = live;
    }
    void tuner_note_cap(int side, double cap)
    {
        if (side < 0 || side > 1) return;
        std::lock_guard<std::mutex> lock(g_live_mutex);
        g_cap[side] = cap;
    }
    bool tuner_is_open() { return st.open; }

    namespace
    {
        struct Ctx
        {
            TunerLive live;
            double live_cap = 1.0;
            double a = 0.46;
            int kind = 0;
            bool two = false;
        };
        Ctx context(const Config& cfg)
        {
            Ctx c;
            c.live = pick_live(c.live_cap);
            static double last_a = -1.0;
            c.a = c.live.valid ? c.live.size_a : (last_a >= 0.0 ? last_a : med_at(cfg));
            if (c.live.valid) last_a = c.a;
            c.kind = st.kind_sel > 0 ? st.kind_sel : (c.live.valid ? c.live.kind : 0);
            c.two = st.hands_sel == 0 ? (c.live.valid && c.live.two) : st.hands_sel == 2;
            return c;
        }
        void move_row(int dy)
        {
            st.row = (st.row + dy + kRows) % kRows;
            controllers_buzz(1, 0.08f);
        }
        void change(const Config& cfg, const Ctx& c, int dx)
        {
            if (st.row == kRowKind) st.kind_sel = (st.kind_sel + dx + 9) % 9; // 0 = in hand, 1..8
            else if (st.row == kRowHands) st.hands_sel = (st.hands_sel + dx + 3) % 3;
            else if (c.kind > 0)
            {
                const Param& p = kParams[st.row - kRowFirstParam];
                double v = effective(cfg, c.kind, p, c.two, c.a);
                double nv = v * (dx > 0 ? 1.0 + kSteps[st.step] : 1.0 / (1.0 + kSteps[st.step]));
                if ((v - 1.0) * (nv - 1.0) < 0.0) nv = 1.0; // stops on x1.00 on the way past
                set_effective(cfg, c.kind, p, c.two, c.a, nv);
                HSVR_LOG("Tuner: %s %s (%s, size %.2f): x%.3f -> x%.3f", kKindKey[c.kind], p.label, c.two ? "two hands" : "one hand", c.a, v,
                         effective(cfg, c.kind, p, c.two, c.a));
            }
            controllers_buzz(1, 0.12f);
        }
        void press_a()
        {
            st.step = (st.step + 1) % 3;
            controllers_buzz(1, 0.15f);
        }
        // B: the line back to what it was before you changed it this game (on the kind / hands lines: back to what you hold).
        void press_b(const Ctx& c)
        {
            const double now = now_seconds();
            if (st.row >= kRowFirstParam && c.kind > 0)
            {
                const Param& p = kParams[st.row - kRowFirstParam];
                const int* ix = idx_of(p, c.two);
                int n = 0;
                for (int k = 0; k < 3; ++k)
                {
                    std::string key = key_of(c.kind, p, ix[k]);
                    auto it = st.baseline.find(key);
                    if (it == st.baseline.end()) continue;
                    st.shadow[key] = it->second;
                    st.pending[key] = it->second;
                    st.baseline.erase(it);
                    ++n;
                }
                if (n)
                {
                    st.last_change = now - 1.0; // save now
                    st.message = std::string(p.label) + " put back";
                    st.message_at = now;
                    HSVR_LOG("Tuner: %s %s put back", kKindKey[c.kind], p.label);
                }
            }
            else if (st.row == kRowKind) st.kind_sel = 0;
            else if (st.row == kRowHands) st.hands_sel = 0;
            controllers_buzz(1, 0.2f);
        }
    } // namespace

    void tuner_tick(const Config& cfg, bool menu_up)
    {
        const double now = now_seconds();
        ControllerState s = controllers_state_raw();
        const bool live_in = s.active && s.focused;

        // Open / close: both stick clicks held.
        bool chord = live_in && cfg.tuner_input == 1 && s.hand[0].stick_click && s.hand[1].stick_click;
        if (!chord)
        {
            st.chord_since = -1.0;
            st.chord_spent = false;
        }
        else
        {
            if (st.chord_since < 0.0) st.chord_since = now;
            if (!st.chord_spent && now - st.chord_since >= cfg.tuner_open_hold_s)
            {
                st.chord_spent = true;
                if (st.open) set_open(cfg, false, "both sticks held");
                else if (!menu_up) set_open(cfg, true, "both sticks held");
            }
        }
        if (st.open && (cfg.tuner_input != 1 || menu_up)) set_open(cfg, false, menu_up ? "the game is paused" : "tuner_input off");
        if (!st.open)
        {
            flush(false);
            return;
        }

        Ctx c = context(cfg);
        // The right stick: up/down picks a line, left/right changes it; held, it repeats (faster the longer).
        const HandState& h = s.hand[1];
        int dy = !live_in ? 0 : h.stick_y > 0.6f ? -1 : h.stick_y < -0.6f ? 1 : 0;
        int dx = !live_in || std::fabs(h.stick_y) > 0.6f ? 0 : h.stick_x > 0.6f ? 1 : h.stick_x < -0.6f ? -1 : 0;
        if (dy == 0) st.rep_y_at = -1.0;
        else if (st.rep_y_at < 0.0 || now >= st.rep_y_at)
        {
            st.rep_y_at = now + (st.rep_y_at < 0.0 ? 0.4 : 0.15);
            move_row(dy);
        }
        if (dx == 0) st.rep_x_at = -1.0, st.rep_x_count = 0;
        else if (st.rep_x_at < 0.0 || now >= st.rep_x_at)
        {
            st.rep_x_at = now + (st.rep_x_at < 0.0 ? 0.4 : (st.rep_x_count > 8 ? 0.05 : 0.12));
            ++st.rep_x_count;
            change(cfg, c, dx);
            c = context(cfg);
        }
        if (live_in && h.primary && !st.a_was) press_a();
        if (live_in && h.secondary && !st.b_was) press_b(c), c = context(cfg);
        st.a_was = live_in && h.primary;
        st.b_was = live_in && h.secondary;

        flush(false);
        draw(cfg, c.live, c.live_cap, c.kind, c.two, c.a);
    }

    // Test scripts (dev_script / pctest: "hsvr.tuner <what>"): open, close, up, down, left, right, a, b, flush, shot <file.bmp>.
    void tuner_script(const std::string& what)
    {
        const Config& cfg = config();
        HSVR_LOG("Script: hsvr.tuner %s", what.c_str());
        if (what == "open") set_open(cfg, true, "script");
        else if (what == "close") set_open(cfg, false, "script");
        else if (!st.open) HSVR_LOG("Tuner: script '%s' ignored, the editor is closed", what.c_str());
        else if (what == "up") move_row(-1);
        else if (what == "down") move_row(1);
        else if (what == "left" || what == "right") change(cfg, context(cfg), what == "right" ? 1 : -1);
        else if (what == "a") press_a();
        else if (what == "b") press_b(context(cfg));
        else if (what == "flush") flush(true);
        else if (what.rfind("shot ", 0) == 0)
        {
            Ctx c = context(cfg);
            st.drawn_sig.clear();
            draw(cfg, c.live, c.live_cap, c.kind, c.two, c.a);
            std::string path = what.substr(5);
            if (FILE* f = fopen(path.c_str(), "wb"))
            {
                BITMAPFILEHEADER fh{};
                BITMAPINFOHEADER ih{};
                ih.biSize = sizeof(ih);
                ih.biWidth = kTunerWidth;
                ih.biHeight = -kTunerHeight;
                ih.biPlanes = 1;
                ih.biBitCount = 32;
                ih.biCompression = BI_RGB;
                const DWORD bytes = (DWORD)kTunerWidth * kTunerHeight * 4;
                fh.bfType = 0x4D42;
                fh.bfOffBits = sizeof(fh) + sizeof(ih);
                fh.bfSize = fh.bfOffBits + bytes;
                fwrite(&fh, sizeof fh, 1, f);
                fwrite(&ih, sizeof ih, 1, f);
                if (st.bits) fwrite(st.bits, bytes, 1, f);
                fclose(f);
                HSVR_LOG("Tuner: picture written to %s", path.c_str());
            }
        }
        // A line for the test's checks: the values at your size now.
        Ctx c = context(cfg);
        if (c.kind > 0)
            HSVR_LOG("Tuner: now %s %s, size %.2f, row %d, step %.0f%%: pull x%.3f, stiffness x%.3f, stopping x%.3f, strength x%.3f, cap x%.3f",
                     kKindKey[c.kind], c.two ? "two hands" : "one hand", c.a, st.row, kSteps[st.step] * 100.0,
                     effective(cfg, c.kind, kParams[0], c.two, c.a), effective(cfg, c.kind, kParams[1], c.two, c.a),
                     effective(cfg, c.kind, kParams[2], c.two, c.a), effective(cfg, c.kind, kParams[3], c.two, c.a),
                     effective(cfg, c.kind, kParams[4], c.two, c.a));
    }

    void tuner_take_frame(TunerFrame& out, uint64_t have_generation, std::vector<uint32_t>& pixels)
    {
        std::lock_guard<std::mutex> lock(g_frame_mutex);
        out = g_frame;
        if (g_frame.generation != have_generation && !g_pixels.empty()) pixels = g_pixels;
    }
} // namespace hsvr
