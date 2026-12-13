// The headset side of the mod: OpenXR session, per-frame pose bookkeeping, and copying the
// engine's finished eye images to the headset from inside the game's Present call.
#pragma once
#include "vr_state.hpp"

struct ID3D12Resource;

namespace hsvr
{
    // Loads the OpenXR runtime, creates the instance and reads the headset's view sizes.
    // Returns false when VR is unavailable; the game then runs flat as usual.
    bool vr_start();

    // Hooks IDXGISwapChain::Present so we can find the game's D3D12 queue and submit frames.
    void vr_install_present_hook();

    // ---- Game thread ------------------------------------------------------------------------
    // Start of each game frame: waits for the headset's next frame (xrWaitFrame) while the headset shows the game,
    // so this frame is drawn for exactly the display time it will be shown at, and reads the controllers for it.
    void vr_game_frame_start();
    // Asks the headset where the eyes will be when this game frame is shown (the time vr_game_frame_start got)
    // and records that pose as belonging to the frame the game is about to draw. Returns false if no pose is known yet.
    bool vr_latch_frame_pose(FramePose& out);

    // Marks the current head position and heading as "straight ahead".
    struct Recenter
    {
        bool valid = false;
        Vec3 position_cm;     // Unreal axes, real-world centimetres
        double yaw_deg = 0.0; // Unreal heading of the head at recenter time
    };
    Recenter vr_recenter();
    void vr_set_recenter_from(const FramePose& pose);
    // Raises the recenter's height to your standing height once you hold your head there (view_height_from_standing).
    void vr_recenter_follow_standing(const FramePose& pose, double now);

    // ---- Render thread ----------------------------------------------------------------------
    // The scene for one eye has been drawn into this rectangle of the engine's render target.
    void vr_render_thread_view_rect(int view_index, int min_x, int min_y, int max_x, int max_y);
    // The frame is complete and about to be presented; `scene` is the D3D12 texture holding both
    // eyes (nullptr when the engine draws straight into the window).
    void vr_render_thread_frame_done(ID3D12Resource* scene);
    // The engine asks for the eyes' depth texture (stereo target manager, every frame it draws the eyes).
    // Writes the mod's own depth texture, wrapped as an engine texture, into both engine out slots and
    // returns true; false = the engine makes its own (xr_depth=0, not ready, or a size/format we don't take).
    bool vr_render_thread_depth_texture(uint32_t width, uint32_t height, uint8_t pixel_format, uint32_t samples, void* out_targetable,
                                        void* out_shader_resource);
    // The engine is (re)creating its eye target. It does that with all earlier frames fully
    // presented, so frames in flight are forgotten here and counting starts afresh.
    void vr_render_thread_target_reset();
    // Frames the engine was handed the mod's depth texture, and depth textures made (one per size), since the launch.
    uint64_t vr_depth_handed();
    uint64_t vr_depth_textures();
    // Tells the presenter whether frames arrive through vr_render_thread_frame_done at all.
    void vr_set_separate_target_mode(bool separate);
} // namespace hsvr
