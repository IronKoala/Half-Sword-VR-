// Runs the controller tracking-jump filter (mod/HalfSwordVR/src/ctl_jump_filter.hpp) over a recorded track and
// prints each tick: live vs filtered right controller, step, and filter events. Build (any C++17 compiler):
//   g++ -std=c++17 -I../../mod/HalfSwordVR/src main.cpp -o ctl_jump_test
// Input (stdin): lines "t head_x head_y head_z ctl_x ctl_y ctl_z qx qy qz qw" (cm, world or tracking space).
// make_track.py cuts that from docs/notes/m13-tracking.md (Matthew's Dec 10 m13 jump).
#include "ctl_jump_filter.hpp"
#include <cstdio>

int main()
{
    using namespace hsvr;
    CtlJumpSettings s;
    CtlJumpFilter f;
    double t, h[3], c[3], q[4];
    const char* names[] = {"", "STARTED", "JUMPED_BACK", "ENDED_NEAR", "ENDED_CALM", "ENDED_TIMEOUT"};
    float prev_out[3] = {0, 0, 0};
    bool have = false;
    float worst_out_step = 0.0f;
    int held_ticks = 0;
    while (scanf("%lf %lf %lf %lf %lf %lf %lf %lf %lf %lf %lf", &t, &h[0], &h[1], &h[2], &c[0], &c[1], &c[2], &q[0], &q[1], &q[2], &q[3]) == 11)
    {
        XrPoseRaw g;
        g.px = (float)(c[0] / 100), g.py = (float)(c[1] / 100), g.pz = (float)(c[2] / 100);
        g.qx = (float)q[0], g.qy = (float)q[1], g.qz = (float)q[2], g.qw = (float)q[3];
        XrPoseRaw a = g;
        float head[3] = {(float)(h[0] / 100), (float)(h[1] / 100), (float)(h[2] / 100)};
        CtlJumpEvent ev = f.update(s, g, a, true, head, (int64_t)(t * 1e9), (int64_t)(t * 1e9));
        float o[3] = {g.px * 100, g.py * 100, g.pz * 100};
        float step = 0;
        if (have)
        {
            float dx = o[0] - prev_out[0], dy = o[1] - prev_out[1], dz = o[2] - prev_out[2];
            step = std::sqrt(dx * dx + dy * dy + dz * dz);
            if (step > worst_out_step) worst_out_step = step;
        }
        have = true;
        prev_out[0] = o[0], prev_out[1] = o[1], prev_out[2] = o[2];
        if (f.holding) ++held_ticks;
        printf("%.4f live %8.2f %8.2f %8.2f  out %8.2f %8.2f %8.2f  live step %6.1f  out step %6.1f %s%s %s\n", t, c[0], c[1], c[2], o[0], o[1], o[2],
               f.last_step_cm, step, f.holding ? "HELD" : "", (!f.holding && f.ease_left_s > 0) ? "EASE" : "", names[(int)ev]);
    }
    printf("worst output step %.1f cm, held ticks %d\n", worst_out_step, held_ticks);
    return 0;
}
