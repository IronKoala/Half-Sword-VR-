// Our implementation of the engine's stereo rendering device. Once installed in the running
// engine, the engine draws a left and a right view every frame using the headset's pose and
// lens shape, which we then hand to the headset.
#pragma once
#include "vr_state.hpp"
#include "vrmath.hpp"

namespace hsvr
{
    // What the game glue knows about the player this frame (game thread only).
    struct PlayerAnchor
    {
        bool has_head = false;
        Vec3 head_position;  // world, cm
        Vec3 actor_position; // world, cm
        // Where the player is aiming (the controller's heading, set by the mouse), in degrees.
        bool has_heading = false;
        double heading_yaw = 0.0;
        // Mouse up and down on mouse and keyboard (input_kbm_mouse_pitch): the view tilts by it, degrees
        // (Unreal pitch: + = up). 0 with controllers.
        double view_pitch = 0.0;
        // Part of head_position - actor_position that is exact and must not be smoothed: the room
        // walking already handed to the capsule (the capsule moved by it this same frame, so smoothing it
        // swung the view, and the hands placed before the smoothing stepped, by the step itself).
        Vec3 exact_offset;
    };
    using AnchorProvider = bool (*)(PlayerAnchor& out);
    void stereo_set_anchor_provider(AnchorProvider provider);
    // Called on the game thread right after this frame's headset pose is latched for the views (once
    // per frame, before the frame is drawn): the game glue can still move things to match it.
    using LatchCallback = void (*)();
    void stereo_set_latch_callback(LatchCallback callback);
    // Called on the game thread for each view the engine sets up, before it collects what is hidden from
    // that view (ULocalPlayer::CalcSceneView: the projection first, then BuildHiddenComponentList): 0 = left
    // eye, 1 = right eye, -1 = anything else (the shared view, or no headset pose this frame).
    using ViewCallback = void (*)(int view_index);
    void stereo_set_view_callback(ViewCallback callback);

    // Called once per engine tick on the game thread, before the frame is drawn.
    void stereo_begin_game_frame(double delta_seconds);

    // Places a pose from tracking space (a controller, say) in the game world the same way the
    // eyes were placed for the last frame. Game thread. False until a frame has been placed.
    bool stereo_tracking_to_world(const XrPoseRaw& pose, Vec3& location, Quat& rotation);
    // The headset (the point between the eyes, eye 0's orientation, in tracking space) exactly as this frame's
    // views were set up from it (located at the latch). Game thread. False until a frame has been latched.
    bool stereo_latched_head(XrPoseRaw& head);
    // The two eyes in tracking space, from the same latch.
    bool stereo_latched_eyes(XrPoseRaw (&eyes)[2]);
    // Where the view is anchored this frame (the point between the eyes at the recenter pose) and
    // the heading "straight ahead" maps to. Game thread. False until a frame has been placed.
    bool stereo_view_anchor(Vec3& anchor, double& base_yaw);
    // Where the engine last drew eye 0 or 1 (world location and rotation). Game thread.
    bool stereo_last_eye(int index, Vec3& location, Quat& rotation);

    // True while the engine draws the eyes into their own full-size target (settings key
    // separate_render_target) rather than side by side into the game window.
    bool stereo_separate_target();

    // The device object and its shared-pointer control block, laid out the way the engine expects
    // a TSharedPtr<IStereoRendering> to look.
    void* stereo_device_object();
    void* stereo_device_reference_controller();
} // namespace hsvr
