// The live weapon tuning editor (Matthew 2026-12-22: "make a live in-game weapon tuning editor so i can adjust the feel of
// weapons in game"). A panel in the headset shows the weapon in your hand, its kind and the per-kind feel values
// (pose_kind_*: lag, trail, stop, turn, swing speed cap) for your Willie's size; the right stick picks and changes them.
// Every change is written to the ini and reloaded at once, so it is felt on the next swing and kept for next time.
//
// Open / close: hold both stick clicks for tuner_open_hold_s (tuner_input=1). While it is open the sticks and the A/B/X/Y
// buttons go to the editor, not the game (triggers, grips and your hands still work, so you can swing while you tune).
#pragma once
#include "config.hpp"
#include "controllers.hpp"
#include "vr_state.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace hsvr
{
    constexpr int kTunerWidth = 720;
    constexpr int kTunerHeight = 900;

    // ---- game / physics thread: what the per-kind tuning applies right now (dllmain's flat_kind_tuning) ----
    struct TunerLive
    {
        bool valid = false;
        int side = 1;          // 0 left, 1 right
        int kind = 0;          // 0 none (no tuning), 1..8 as pose_kind (sword1h .. dagger)
        bool two = false;      // held in both hands
        double size_a = 0.0;   // Willie's place on the size line, 0 min .. 1 giga
        double mass_kg = 0.0;
        double lag = 1, trail = 1, stop = 1, turn = 1; // the factors applied (before a touch eases them)
        double cap = 1;        // swing speed cap factor
        wchar_t name[64] = {};
        double at = 0.0;       // now_seconds() of the note
    };
    void tuner_note_live(const TunerLive& live);
    void tuner_note_cap(int side, double cap);

    // ---- game thread, once a frame ----
    void tuner_tick(const Config& cfg, bool menu_up);
    bool tuner_is_open();
    void tuner_script(const std::string& what); // test scripts: "hsvr.tuner <what>" (tuner.cpp)

    // ---- render thread ----
    struct TunerFrame
    {
        bool open = false;
        XrPoseRaw pose;          // the panel's centre and turn in tracking space (+Z faces you)
        float width_m = 0.42f;   // its width (height follows the picture)
        uint64_t generation = 0; // bumps when the picture changes
    };
    // The frame; when `generation` differs from `have_generation`, `pixels` gets the picture (RGBA, kTunerWidth x kTunerHeight).
    void tuner_take_frame(TunerFrame& out, uint64_t have_generation, std::vector<uint32_t>& pixels);
} // namespace hsvr
