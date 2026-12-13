// Controller tracking jumps (Matthew's Dec 10 2026 marker m13): SteamVR's inside-out Steam Frame tracking
// once put the raw right controller pose 125 cm away in one 15 ms tick (8400 cm/s) onto the LEFT controller's
// spot, with the head still and xrLocateSpace still saying POSITION_VALID|ORIENTATION_VALID. It sat there
// 0.55 s, then jumped back in two steps (100.7 cm, then 59.8 cm two ticks later). docs/notes/m13-tracking.md.
//
// No hand moves like that, so the pose is filtered where it enters the mod, before anything else sees it:
//  - a tick where the controller moves, relative to the head, further than jump_cms * dt + slack_cm is a
//    tracking jump: from then on the controller's last good pose (grip and pointer) is held;
//  - while held, another such step is the tracker jumping back; once the live pose has then moved like a hand
//    for calm_ticks ticks in a row, the hold ends and the pose eases from the held one to the live one over
//    ease_s. A live pose that comes back within slack_cm of the held one ends the hold at once; hold_max_s
//    ends it in any case (then eased the same way).
// Steps are measured relative to the head so a recentre or play-space shift (head and controllers move
// together) is never a jump.
//
// The time a step is allowed is the LONGER of the two clocks: the XrTime the poses were predicted for, and the
// real (wall) time between the two reads. The predicted time alone is not the interval between samples: the game
// reads the controllers once per game tick, but the predicted display time only moves when the present thread
// waits for the next headset frame, so two reads 14-25 ms apart could carry the same (or nearly the same) XrTime
// while the runtime had 14-25 ms of new tracking in between. Matthew's Dec 12 playtest: 23 of 27 "jumps" were
// such reads (predicted dt at the 5 ms floor), real hard swings held frozen for up to 1.5 s. Pure code with no OpenXR calls, so tools/ctl_jump_test can run it on the recorded track.
#pragma once
#include "vr_state.hpp"

#include <cmath>
#include <cstdint>

namespace hsvr
{
    struct CtlJumpSettings
    {
        bool on = true;
        double jump_cms = 3000.0;  // faster than this (cm/s, relative to the head) is not a hand
        double slack_cm = 5.0;     // added to every tick's allowance (tracking noise)
        int calm_ticks = 3;        // after the jump back, this many hand-like ticks before the live pose is trusted
        double hold_max_s = 1.5;   // never hold longer than this
        double ease_s = 0.1;       // held -> live blend when the hold ends
    };

    // What happened this tick, for the log.
    enum class CtlJumpEvent
    {
        none,
        started,    // a jump: holding from now on
        jumped_back,// a second jump while holding (the tracker coming back)
        ended_near, // live pose came back to the held one
        ended_calm, // jumped back, then calm_ticks of hand-like motion
        ended_timeout,
    };

    struct CtlJumpFilter
    {
        // Live tracking of the previous tick (to measure each step).
        bool have = false;
        XrPoseRaw last_live;
        float last_head[3] = {0, 0, 0};
        int64_t last_time = 0;
        // The pose handed on last tick (what a hold freezes).
        XrPoseRaw out_grip, out_aim;
        bool out_aim_valid = false;
        // Hold.
        bool holding = false;
        XrPoseRaw held_grip, held_aim;
        bool held_aim_valid = false;
        double held_s = 0.0;
        bool back = false;
        int calm = 0;
        // Ease after a hold.
        double ease_left_s = 0.0;
        // For the log.
        float last_step_cm = 0.0f, last_step_cms = 0.0f, last_dt_ms = 0.0f;
        float last_pred_dt_ms = 0.0f, last_wall_dt_ms = 0.0f;
        int64_t last_wall = 0;

        void reset()
        {
            have = holding = back = false;
            ease_left_s = 0.0;
            calm = 0;
        }

        static float dist_cm(const XrPoseRaw& a, const XrPoseRaw& b)
        {
            float dx = a.px - b.px, dy = a.py - b.py, dz = a.pz - b.pz;
            return std::sqrt(dx * dx + dy * dy + dz * dz) * 100.0f;
        }

        static XrPoseRaw blend(const XrPoseRaw& a, const XrPoseRaw& b, float f)
        {
            XrPoseRaw r;
            r.px = a.px + (b.px - a.px) * f;
            r.py = a.py + (b.py - a.py) * f;
            r.pz = a.pz + (b.pz - a.pz) * f;
            // nlerp on the short way round
            float d = a.qx * b.qx + a.qy * b.qy + a.qz * b.qz + a.qw * b.qw;
            float s = d < 0.0f ? -1.0f : 1.0f;
            r.qx = a.qx + (s * b.qx - a.qx) * f;
            r.qy = a.qy + (s * b.qy - a.qy) * f;
            r.qz = a.qz + (s * b.qz - a.qz) * f;
            r.qw = a.qw + (s * b.qw - a.qw) * f;
            float n = std::sqrt(r.qx * r.qx + r.qy * r.qy + r.qz * r.qz + r.qw * r.qw);
            if (n > 1e-6f) r.qx /= n, r.qy /= n, r.qz /= n, r.qw /= n;
            return r;
        }

        // grip: the live grip pose (in/out). aim: the live pointer pose (in/out, may be invalid).
        // head: the head in the same space this tick (nullptr = unknown, then steps are absolute).
        // time: XrTime (ns) the poses were located for. wall: a steady clock (ns) read when the poses were located.
        // Returns what happened, for the log.
        CtlJumpEvent update(const CtlJumpSettings& s, XrPoseRaw& grip, XrPoseRaw& aim, bool aim_valid, const float* head, int64_t time, int64_t wall)
        {
            if (!s.on)
            {
                reset();
                return CtlJumpEvent::none;
            }
            const float hx = head ? head[0] : 0.0f, hy = head ? head[1] : 0.0f, hz = head ? head[2] : 0.0f;
            CtlJumpEvent ev = CtlJumpEvent::none;
            bool jump = false;
            double dt = 0.0;
            if (have)
            {
                const double pred_dt = (double)(time - last_time) * 1e-9;
                const double wall_dt = (double)(wall - last_wall) * 1e-9;
                last_pred_dt_ms = (float)(pred_dt * 1000.0);
                last_wall_dt_ms = (float)(wall_dt * 1000.0);
                dt = pred_dt > wall_dt ? pred_dt : wall_dt;
                if (dt < 0.005) dt = 0.005; // two reads in the same instant: a minimum tick
                if (dt > 0.1) dt = 0.1;     // a hitch: allow at most 0.1 s of motion
                float dx = (grip.px - hx) - (last_live.px - last_head[0]);
                float dy = (grip.py - hy) - (last_live.py - last_head[1]);
                float dz = (grip.pz - hz) - (last_live.pz - last_head[2]);
                float step = std::sqrt(dx * dx + dy * dy + dz * dz) * 100.0f;
                last_step_cm = step;
                last_step_cms = (float)(step / dt);
                last_dt_ms = (float)(dt * 1000.0);
                jump = step > s.jump_cms * dt + s.slack_cm;
            }
            const XrPoseRaw live_grip = grip, live_aim = aim;
            last_live = live_grip;
            last_head[0] = hx, last_head[1] = hy, last_head[2] = hz;
            last_time = time;
            last_wall = wall;
            const bool first = !have;
            have = true;

            if (!holding)
            {
                if (jump && !first)
                {
                    holding = true;
                    held_grip = out_grip;
                    held_aim = out_aim;
                    held_aim_valid = out_aim_valid;
                    held_s = 0.0;
                    back = false;
                    calm = 0;
                    ease_left_s = 0.0;
                    ev = CtlJumpEvent::started;
                }
            }
            else
            {
                held_s += dt;
                if (jump)
                {
                    back = true;
                    calm = 0;
                    ev = CtlJumpEvent::jumped_back;
                }
                else if (back)
                    ++calm;
                if (dist_cm(live_grip, held_grip) <= s.slack_cm)
                {
                    holding = false;
                    ease_left_s = 0.0;
                    ev = CtlJumpEvent::ended_near;
                }
                else if (back && calm >= s.calm_ticks)
                {
                    holding = false;
                    ease_left_s = s.ease_s;
                    ev = CtlJumpEvent::ended_calm;
                }
                else if (held_s >= s.hold_max_s)
                {
                    holding = false;
                    ease_left_s = s.ease_s;
                    ev = CtlJumpEvent::ended_timeout;
                }
            }

            if (holding)
            {
                grip = held_grip;
                if (held_aim_valid) aim = held_aim;
            }
            else if (ease_left_s > 0.0)
            {
                // Fraction of the way from the held pose to the live one.
                bool just_ended = ev == CtlJumpEvent::ended_calm || ev == CtlJumpEvent::ended_timeout;
                if (!just_ended) ease_left_s -= dt;
                if (ease_left_s <= 0.0 || s.ease_s <= 0.0)
                    ease_left_s = 0.0;
                else
                {
                    float f = (float)(1.0 - ease_left_s / s.ease_s);
                    grip = blend(held_grip, live_grip, f);
                    if (aim_valid && held_aim_valid) aim = blend(held_aim, live_aim, f);
                }
            }
            out_grip = grip;
            out_aim = aim;
            out_aim_valid = aim_valid;
            return ev;
        }
    };
}
