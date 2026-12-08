// The weapon selection wheel (Matthew 2026-12-08: "make D-pad down the weapon selection wheel. Pressing it once will
// pop it up in front of the headset view. And it will render before anything else ... with a full face helmet on, I'll
// still be able to clearly see the weapon selection wheel ... reach my hand out ... move it around to select which item,
// and then pressing the grip button will equip that weapon. It'll just teleport straight into my hand").
// Matthew 2026-12-08 05:16Z: "The weapon wheel UI, let's just reuse the in-game weapon wheel UI. We don't need to make a
// new one. Also, I want to be able to use it to ... holster things as well."
//
// The picture is the game's own wheel, UI_WeaponSelection, which the game thread opens as the flat game does (Willie_BP
// Inventory key, UG @103521-105241). The game draws it into its UI layer (the window's back buffer, which the presenter
// copies each frame for the menu panel). The presenter shows the square of that layer the wheel covers as its own OpenXR
// quad layer, submitted after the eyes and the menu panel, so the compositor puts it over everything the game draws (a
// helmet included: the helmet is part of the eye images, the wheel is not).
#pragma once
#include "vr_state.hpp"

#include <cstdint>

namespace hsvr
{
    constexpr int kWheelSlots = 5; // the game's weapon slots, in the mod's k_slots order: R1, R2, L1, L2, Back (= its Slot_1..5)

    // UI_WeaponSelection's layout (defaults/ui_weaponselection_layout.md, decoded from the cooked widget): every widget is
    // anchored at the screen's centre, in the widget's units (1 unit = 1 pixel at 1080 lines; the game's DPI scale converts).
    // The wheel picture is 750 x 750; each slot is a 170 x 170 button centred at these points (+x right, +y down).
    constexpr double kWheelUnits = 750.0;
    constexpr double kWheelButtonHalf = 85.0;
    constexpr double kWheelButtonAt[kWheelSlots][2] = {{190.0, -60.0}, {118.0, 155.0}, {-186.0, -60.0}, {-113.0, 155.0}, {2.0, -195.0}};

    // What the presenter needs for one frame.
    struct WheelFrame
    {
        bool open = false;
        XrPoseRaw pose;      // the wheel's centre and turn in tracking space (its +Z faces the eyes)
        float size_m = 0.4f; // edge of the square, metres
        float cursor[2][2] = {{-1, -1}, {-1, -1}}; // where each hand points on it (uv, -1 = nowhere): left, right
        float crop[4] = {0, 0, 0, 0};              // the square of the game's UI layer to show: u0, v0, u1, v1 (u1 <= u0 = not known yet)
        float mouse[2] = {-1, -1};                 // where the game's mouse pointer goes (uv of the game window, -1 = left alone)
    };

    // ---- game thread ----
    void wheel_publish_open(const XrPoseRaw& pose, float size_m);
    void wheel_publish_close();
    void wheel_publish_cursors(const float cursor[2][2]);
    void wheel_publish_crop(float u0, float v0, float u1, float v1);
    void wheel_publish_mouse(float u, float v);

    // ---- render thread ----
    void wheel_take_frame(WheelFrame& out);
} // namespace hsvr
