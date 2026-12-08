// The weapon selection wheel (Matthew 2026-12-08: "make D-pad down the weapon selection wheel. Pressing it once will
// pop it up in front of the headset view. And it will render before anything else ... with a full face helmet on, I'll
// still be able to clearly see the weapon selection wheel ... reach my hand out ... move it around to select which item,
// and then pressing the grip button will equip that weapon. It'll just teleport straight into my hand").
//
// The game thread decides what the wheel shows and where (wheel_publish_*); the presenter draws it as its own OpenXR quad
// layer, submitted after the eyes and the menu panel, so the compositor puts it over everything the game draws (a helmet
// included: the helmet is part of the eye images, the wheel is not).
#pragma once
#include "vr_state.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace hsvr
{
    constexpr int kWheelSlots = 5; // the game's weapon slots, in the mod's k_slots order: R1, R2, L1, L2, Back

    struct WheelSlotView
    {
        std::wstring where; // "Right belt", "Back", ...
        std::wstring item;  // what hangs there ("" = empty)
    };

    // What the presenter needs for one frame.
    struct WheelFrame
    {
        bool open = false;
        XrPoseRaw pose;       // the wheel's centre and turn in tracking space (its +Z faces the eyes)
        float size_m = 0.4f;  // edge of the square picture, metres
        float cursor[2][2] = {{-1, -1}, {-1, -1}}; // where each hand points on it (uv, -1 = nowhere): left, right
        uint32_t version = 0; // changes whenever the picture does
        int pixels_size = 0;  // the picture is pixels_size x pixels_size, BGRA, premultiplied alpha, sRGB values
        std::vector<uint32_t> pixels; // filled only when version differs from the one asked with
    };

    // ---- game thread ----
    void wheel_publish_open(const XrPoseRaw& pose, float size_m);
    void wheel_publish_close();
    void wheel_publish_cursors(const float cursor[2][2]);
    // Draws the picture: the slots, which one each hand is on (hover -1 = none), and whether that hand can take
    // (a hand that already holds something can't). Publishes it under a new version.
    void wheel_publish_picture(int size, const WheelSlotView slots[kWheelSlots], const int hover[2], const bool hand_full[2]);
    // Slot i's centre on the wheel: angle (radians, counter-clockwise from the wheel's right, its up = +90 deg).
    double wheel_slot_angle(int slot);
    // The wheel's rings as fractions of the picture's half size.
    constexpr double kWheelInner = 0.30, kWheelOuter = 0.96;

    // ---- render thread ----
    // The wheel now. Pixels are copied only when `have_version` is not the current one.
    void wheel_take_frame(WheelFrame& out, uint32_t have_version);
} // namespace hsvr
