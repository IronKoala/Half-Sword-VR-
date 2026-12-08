#include "wheel.hpp"

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <mutex>

namespace hsvr
{
    namespace
    {
        std::mutex g_mutex;
        WheelFrame g_frame; // pixels kept here; wheel_take_frame copies them out

        constexpr double kPi = 3.14159265358979323846;
        // Laid out like the body: the back slot on top, the right belt slots on the right, the left ones on the left
        // (R1 above R2, L1 above L2). k_slots order: R1, R2, L1, L2, Back.
        const double kSlotDeg[kWheelSlots] = {18.0, -54.0, 162.0, -126.0, 90.0};

        double smooth(double e0, double e1, double x)
        {
            double t = (std::min)(1.0, (std::max)(0.0, (x - e0) / (e1 - e0)));
            return t * t * (3.0 - 2.0 * t);
        }

        struct Rgba
        {
            double r, g, b, a; // straight (not premultiplied), 0..1
        };
        Rgba mix(const Rgba& x, const Rgba& y, double t) { return {x.r + (y.r - x.r) * t, x.g + (y.g - x.g) * t, x.b + (y.b - x.b) * t, x.a + (y.a - x.a) * t}; }

        // White text drawn by GDI onto black: its coverage per pixel (0..255), size x size, top-down.
        std::vector<uint8_t> text_mask(int size, const WheelSlotView slots[kWheelSlots])
        {
            std::vector<uint8_t> mask((size_t)size * size, 0);
            BITMAPINFO bi{};
            bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
            bi.bmiHeader.biWidth = size;
            bi.bmiHeader.biHeight = -size; // top-down
            bi.bmiHeader.biPlanes = 1;
            bi.bmiHeader.biBitCount = 32;
            bi.bmiHeader.biCompression = BI_RGB;
            void* bits = nullptr;
            HDC dc = CreateCompatibleDC(nullptr);
            HBITMAP bmp = dc ? CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
            if (!dc || !bmp || !bits)
            {
                if (bmp) DeleteObject(bmp);
                if (dc) DeleteDC(dc);
                return mask;
            }
            HGDIOBJ old_bmp = SelectObject(dc, bmp);
            memset(bits, 0, (size_t)size * size * 4);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, RGB(255, 255, 255));
            auto font = [&](int px, int weight) {
                return CreateFontW(-px, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                                   DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
            };
            HFONT font_big = font((std::max)(10, size / 20), FW_BOLD);
            HFONT font_small = font((std::max)(8, size / 30), FW_NORMAL);
            const double half = size * 0.5;
            const double rmid = half * (kWheelInner + kWheelOuter) * 0.5;
            const int box_w = (int)(size * 0.30);
            for (int i = 0; i < kWheelSlots; ++i)
            {
                double a = wheel_slot_angle(i);
                int cx = (int)std::lround(half + std::cos(a) * rmid);
                int cy = (int)std::lround(half - std::sin(a) * rmid);
                const std::wstring item = slots[i].item.empty() ? std::wstring(L"(empty)") : slots[i].item;
                // The item's name (up to two lines), the slot's place under it.
                RECT r_item{cx - box_w / 2, cy - size / 12, cx + box_w / 2, cy + size / 40};
                SelectObject(dc, font_big);
                RECT measure = r_item;
                DrawTextW(dc, item.c_str(), -1, &measure, DT_CENTER | DT_WORDBREAK | DT_CALCRECT | DT_NOPREFIX);
                int h = measure.bottom - measure.top;
                r_item.top = cy + size / 60 - h;
                r_item.bottom = cy + size / 60;
                DrawTextW(dc, item.c_str(), -1, &r_item, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX);
                SelectObject(dc, font_small);
                RECT r_where{cx - box_w / 2, cy + size / 50, cx + box_w / 2, cy + size / 50 + size / 25};
                DrawTextW(dc, slots[i].where.c_str(), -1, &r_where, DT_CENTER | DT_SINGLELINE | DT_NOPREFIX);
            }
            GdiFlush();
            const uint8_t* p = static_cast<const uint8_t*>(bits);
            for (size_t i = 0; i < mask.size(); ++i) mask[i] = (std::max)(p[i * 4 + 0], (std::max)(p[i * 4 + 1], p[i * 4 + 2]));
            SelectObject(dc, old_bmp);
            DeleteObject(font_big);
            DeleteObject(font_small);
            DeleteObject(bmp);
            DeleteDC(dc);
            return mask;
        }
    } // namespace

    double wheel_slot_angle(int slot) { return kSlotDeg[(std::max)(0, (std::min)(kWheelSlots - 1, slot))] * kPi / 180.0; }

    void wheel_publish_open(const XrPoseRaw& pose, float size_m)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_frame.open = true;
        g_frame.pose = pose;
        g_frame.size_m = size_m;
    }

    void wheel_publish_close()
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_frame.open = false;
        for (auto& c : g_frame.cursor) c[0] = c[1] = -1.0f;
    }

    void wheel_publish_cursors(const float cursor[2][2])
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (int h = 0; h < 2; ++h) g_frame.cursor[h][0] = cursor[h][0], g_frame.cursor[h][1] = cursor[h][1];
    }

    void wheel_publish_picture(int size, const WheelSlotView slots[kWheelSlots], const int hover[2], const bool hand_full[2])
    {
        size = (std::max)(64, (std::min)(2048, size));
        std::vector<uint32_t> px((size_t)size * size, 0);
        std::vector<uint8_t> text = text_mask(size, slots);
        const double half = size * 0.5;
        const double r_in = half * kWheelInner, r_out = half * kWheelOuter;
        const double gap_px = (std::max)(2.0, size / 200.0); // half the dark gap between two slots
        const Rgba filled{0.09, 0.09, 0.11, 0.80}, empty{0.05, 0.05, 0.05, 0.55};
        const Rgba left_on{0.25, 0.45, 0.75, 0.92}, right_on{0.80, 0.45, 0.10, 0.92}, both_on{0.55, 0.45, 0.45, 0.92}, refused{0.65, 0.12, 0.12, 0.92};
        const Rgba rim{0.85, 0.85, 0.85, 0.9}, centre{0.03, 0.03, 0.03, 0.55};
        for (int y = 0; y < size; ++y)
            for (int x = 0; x < size; ++x)
            {
                double dx = x + 0.5 - half, dy = half - (y + 0.5);
                double r = std::sqrt(dx * dx + dy * dy);
                Rgba c{0, 0, 0, 0};
                if (r < r_out + 2.0)
                {
                    double ang = std::atan2(dy, dx);
                    int seg = 0;
                    double best = 1e9;
                    for (int i = 0; i < kWheelSlots; ++i)
                    {
                        double d = std::fabs(std::remainder(ang - wheel_slot_angle(i), 2.0 * kPi));
                        if (d < best) best = d, seg = i;
                    }
                    double to_edge = r * std::sin((std::min)(kPi / 2.0, kPi / kWheelSlots - best)); // px to the boundary with the next slot
                    if (r >= r_in - 2.0)
                    {
                        bool l = hover[0] == seg, rr = hover[1] == seg;
                        Rgba fill = slots[seg].item.empty() ? empty : filled;
                        if (l || rr)
                        {
                            // Red: nothing there, or every hand on it already holds something.
                            bool can = (l && !hand_full[0]) || (rr && !hand_full[1]);
                            fill = !can || slots[seg].item.empty() ? refused : (l && rr ? both_on : (l ? left_on : right_on));
                        }
                        double inside = smooth(r_in - 1.0, r_in + 1.0, r) * (1.0 - smooth(r_out - 1.0, r_out + 1.0, r)) * smooth(gap_px - 1.0, gap_px + 1.0, to_edge);
                        c = fill;
                        c.a *= inside;
                        // A thin light rim on the outside.
                        double rim_a = smooth(r_out - 3.0, r_out - 1.5, r) * (1.0 - smooth(r_out + 0.0, r_out + 1.5, r));
                        if (rim_a > 0.0) c = mix(c, rim, rim_a);
                    }
                    if (r < r_in)
                    {
                        Rgba cc = centre;
                        cc.a *= 1.0 - smooth(r_in - 8.0, r_in - 6.0, r);
                        if (cc.a > c.a) c = cc;
                    }
                }
                // Text over it, white.
                double t = text[(size_t)y * size + x] / 255.0;
                double pr = c.r * c.a, pg = c.g * c.a, pb = c.b * c.a, pa = c.a; // premultiplied
                pr = t + pr * (1.0 - t), pg = t + pg * (1.0 - t), pb = t + pb * (1.0 - t), pa = t + pa * (1.0 - t);
                auto b8 = [](double v) { return (uint32_t)std::lround((std::min)(1.0, (std::max)(0.0, v)) * 255.0); };
                // Linear premultiplied -> stored as is; the presenter's shader treats the colour as sRGB values.
                px[(size_t)y * size + x] = (b8(pa) << 24) | (b8(pr) << 16) | (b8(pg) << 8) | b8(pb);
            }
        std::lock_guard<std::mutex> lock(g_mutex);
        g_frame.pixels = std::move(px);
        g_frame.pixels_size = size;
        ++g_frame.version;
    }

    void wheel_take_frame(WheelFrame& out, uint32_t have_version)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        out.open = g_frame.open;
        out.pose = g_frame.pose;
        out.size_m = g_frame.size_m;
        for (int h = 0; h < 2; ++h) out.cursor[h][0] = g_frame.cursor[h][0], out.cursor[h][1] = g_frame.cursor[h][1];
        out.version = g_frame.version;
        out.pixels_size = g_frame.pixels_size;
        if (have_version != g_frame.version) out.pixels = g_frame.pixels;
        else out.pixels.clear();
    }
} // namespace hsvr
