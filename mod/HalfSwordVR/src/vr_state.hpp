// State shared between the game thread (stereo device), the render thread and the thread that
// presents frames (OpenXR frame loop).
#pragma once
#include "vrmath.hpp"

#include <atomic>
#include <cstdint>

namespace hsvr
{
    struct EyeFov
    {
        // Tangents of the half angles; left and down are negative.
        double left = -1, right = 1, up = 1, down = -1;
    };

    // One eye in tracking space (OpenXR LOCAL space), exactly as the runtime gave it.
    struct XrEyeRaw
    {
        float px = 0, py = 0, pz = 0;
        float qx = 0, qy = 0, qz = 0, qw = 1;
        float angle_left = -0.78f, angle_right = 0.78f, angle_up = 0.78f, angle_down = -0.78f;
    };

    // A position and orientation in tracking space (OpenXR LOCAL space, metres), as the runtime gave it.
    struct XrPoseRaw
    {
        float px = 0, py = 0, pz = 0;
        float qx = 0, qy = 0, qz = 0, qw = 1;
    };

    // The pose a frame is rendered with. Travels with the frame from the game thread to xrEndFrame.
    struct FramePose
    {
        uint64_t sequence = 0;
        int64_t predicted_time = 0; // XrTime the pose was predicted for
        uint64_t presents_done = 0; // Presents of the game's window finished when the pose was taken
        bool paced = false;         // predicted_time is the display time its game frame waited for (xrWaitFrame)
        bool valid = false;
        XrEyeRaw eye[2];
    };

    struct VrShared
    {
        // Set once the OpenXR session has produced a first valid view (FOV known).
        std::atomic<bool> xr_ready{false};
        // Set while the session is running and frames are being submitted.
        std::atomic<bool> xr_running{false};
        // Per-eye render size in pixels (after render_scale).
        std::atomic<int> eye_width{0};
        std::atomic<int> eye_height{0};
        // The game window's picture size (its swap chain), seen at the last Present.
        std::atomic<int> window_width{0};
        std::atomic<int> window_height{0};
        // True once our stereo device is installed in the engine.
        std::atomic<bool> stereo_installed{false};
        // Asked by the game thread (recenter key); consumed where the head pose is known.
        std::atomic<bool> recenter_requested{true};
        // Flipped by the menu-panel key. The panel shows while a menu is up; this puts it up during
        // play too (the whole flat picture, HUD included, instead of the HUD over the view).
        std::atomic<bool> ui_toggled{false};
        // Told by the game thread: the game is paused / a menu is probably up (paused, or there
        // is no player character yet, as in the intro and main menu).
        std::atomic<bool> game_paused{false};
        std::atomic<bool> menu_up{true};
        // The game has asked for a mouse pointer (it does in menus, not in a fight).
        std::atomic<bool> game_wants_pointer{false};
        // One of the game's full-screen after-fight / death screens (ui_panel_widgets) is on screen: it goes on the panel.
        std::atomic<bool> screen_widget_up{false};
        // A menu is up: its picture goes on the panel, in the world. Otherwise the window's picture is laid over the eyes as the HUD.
        bool menu_showing(bool pointer) const { return menu_up.load() || pointer || screen_widget_up.load(); }
        // View from the game's own (third-person) camera instead of the character's head.
        std::atomic<bool> third_person{false};
        // Test pictures (hsvr.photo_cam): both eyes put at this world point looking at this yaw/pitch.
        std::atomic<bool> photo_on{false};
        std::atomic<double> photo_x{0.0}, photo_y{0.0}, photo_z{0.0}, photo_yaw{0.0}, photo_pitch{0.0};
        // helmet_view 3: the eyes' near clip while a helmet is worn (cm; 0 = the normal near_clip_cm).
        std::atomic<double> helmet_window_cm{0.0};
        // Set by a key to flip between full-resolution mode and the fallback while playing:
        // -1 = follow the settings file, 0 = fallback, 1 = full resolution.
        std::atomic<int> separate_override{-1};
        // Both eyes dimmed toward black (0 = as rendered, 1 = black): the test room is built while the
        // headset shows black, so nothing is seen popping in (set by the game thread).
        std::atomic<float> blackout{0.0f};
        // The flat game's blackout for the headset (set by the game thread each tick; -1 = not known): the alpha UI_HUD gives
        // its BLACK layer (0..1), read from the widget. The layer itself is hidden in the headset and drawn as a vignette.
        std::atomic<float> hud_black{-1.0f};
        // The knocked-out vignette, 0..1 (set by the game thread; knockout_collapse): blends the blackout vignette toward
        // knockout_vignette_max / knockout_clear_deg / knockout_ramp_deg and darkens it to that much.
        std::atomic<float> knockout{0.0f};
        // The share of the eye size the engine renders at before upscaling (r.ScreenPercentage / 100; set by the game
        // thread, -1 = not known): the engine's depth is at that size, the eye picture at full size.
        std::atomic<float> resolution_fraction{-1.0f};
        // Distance in real metres at which the eyes' depth is 1 (the near plane of the reversed, infinite projection;
        // set where the projection is made).
        std::atomic<double> depth_near_m{0.0};
        // Diagnostics.
        std::atomic<uint64_t> frames_submitted{0};
        std::atomic<uint64_t> frames_without_image{0};
    };

    VrShared& shared();
} // namespace hsvr
