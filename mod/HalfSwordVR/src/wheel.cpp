#include "wheel.hpp"

#include <mutex>

namespace hsvr
{
    namespace
    {
        std::mutex g_mutex;
        WheelFrame g_frame;
    } // namespace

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
        g_frame.mouse[0] = g_frame.mouse[1] = -1.0f;
        g_frame.crop[0] = g_frame.crop[1] = g_frame.crop[2] = g_frame.crop[3] = 0.0f;
    }

    void wheel_publish_cursors(const float cursor[2][2])
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (int h = 0; h < 2; ++h) g_frame.cursor[h][0] = cursor[h][0], g_frame.cursor[h][1] = cursor[h][1];
    }

    void wheel_publish_crop(float u0, float v0, float u1, float v1)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_frame.crop[0] = u0, g_frame.crop[1] = v0, g_frame.crop[2] = u1, g_frame.crop[3] = v1;
    }

    void wheel_publish_mouse(float u, float v)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        g_frame.mouse[0] = u, g_frame.mouse[1] = v;
    }

    void wheel_take_frame(WheelFrame& out)
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        out = g_frame;
    }
} // namespace hsvr
