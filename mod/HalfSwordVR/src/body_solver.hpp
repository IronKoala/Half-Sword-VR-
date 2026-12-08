// The player's body from the headset and controllers: one self-contained full-body solver
// (Matthew 2026-11-24: "the entire body posing and the animation for VR ... needs to be completely
// redone ... create our own. Look to Blade and Sorcery and Chasm's VR framework").
//
// The solve follows Chasm's VR Framework (crates/ik, MIT licence, (c) 2026 chasmlol), itself after
// VRIK/FRIK and Parger et al. 2018: the head joint hangs from the eyes; the hips never go lower than the knees
// can fold (past that the spine bends instead), nor higher than the legs reach; feet are planted in
// the world and step only when balance needs it, lifting, travelling and landing on eased curves;
// the knee always points between the foot and the hips' facing, so it can never flip.
//
// The spine and the body's turn are Blade & Sorcery's (2026-12-07): Final IK's VRIK spine as ThunderRoad sets it
// up and its IkController.UpdateBodyRotation (see Params).
//
// Blade & Sorcery's split decides the legs (ThunderRoad Player.cs: VRIK's locomotion weight is
// 1 - clamp(speed / 1 m/s + turn / 30 deg/s)): standing still, balance steps; moving, a gait.
//
// Everything here is plain maths in Unreal's world axes (X forward at yaw 0, Y right, Z up,
// centimetres), with no engine calls, so it runs the same in the game and in the offline replay
// test (tools/body/replay_solve.cpp).
#pragma once
#include "body_clips.hpp"
#include "vrmath.hpp"

namespace hsvr::body
{
    // Joints the solver poses.
    enum Joint
    {
        J_PELVIS, J_SPINE_02, J_SPINE_03, J_SPINE_04, J_SPINE_05, J_NECK_01, J_NECK_02, J_HEAD,
        J_THIGH_L, J_CALF_L, J_FOOT_L, J_BALL_L,
        J_THIGH_R, J_CALF_R, J_FOOT_R, J_BALL_R,
        J_COUNT
    };
    const char* joint_bone(int j); // the Unreal bone name ("pelvis", "spine_02", ..., "head", "thigh_l", ...)

    // The body standing in his reference pose (Willie_Lopoly's T-pose: every bone's rotation is the
    // identity), turned to face +X: each joint relative to the floor under the pelvis, centimetres,
    // already scaled to his size.
    struct Skeleton
    {
        bool valid = false;
        Vec3 joint[J_COUNT];
        double scale = 1.0;
        // Derived.
        double thigh = 0, shin = 0;      // hip joint to knee, knee to ankle (mean of both legs)
        double ankle_height = 0;          // foot bone above the floor standing
        Vec3 ball_from_ankle;             // the ball of the foot from the ankle (+X forward, Z up)
        double hip_half = 0;              // hip joints either side of the pelvis
        double eye_height = 0;            // eyes above the floor standing (set by build from eye offsets)
        void build(double eye_forward_cm, double eye_up_cm);
    };

    struct Params
    {
        // Spine: Blade & Sorcery's (Final IK's VRIK as ThunderRoad sets it up, IKControllerFIK.Setup; the rest are
        // VRIK's defaults). Matthew 2026-12-07: "Willie's spine still doesn't stay aligned with mine. The hip will step
        // forward or backward". The Chasm spine it replaces bent from your head's pitch (looking down swung his hips
        // 20 cm back while crouched) and leaned his hips toward his feet (they moved when a foot stepped).
        // In VRIK the hips are driven from the head only: his standing pose under your head, the pelvis moved
        // bodyPosStiffness of your head's move from there and pushed back moveBodyBackWhenCrouching x head height x
        // drop; the spine aimed from that point at your head (never shorter: FABRIK with min distance 1) and moved so
        // the head is exactly yours. Your head's rotation turns only the head (neckStiffness 0, chest bend off).
        double body_pos_stiffness = 0.5, move_body_back_when_crouching = 0.5, min_head_height = 80.0;
        double body_rot_stiffness = 0.2, chest_clamp_weight = 0.5;
        // The body's turn: B&S IkController.UpdateBodyRotation with Creature's defaults. Toward your head only past
        // head_min_angle (fully at head_max_angle), else toward between your hands (each by its reach); walking
        // faster than hand_turn_max_velocity within hand_turn_max_angle of your view, fully your head.
        double head_min_angle_deg = 20.0, head_max_angle_deg = 80.0, turn_speed = 6.0;
        double hand_turn_max_velocity = 200.0, hand_turn_max_angle_deg = 30.0, shoulder_half = 17.0;
        bool turn_relative_to_hand = true;
        // Feet and legs.
        double foot_spacing = 24.0, step_threshold = 40.0, step_reach = 0.55, step_angle_deg = 50.0;
        double step_time_min = 0.22, step_time_max = 0.33, leg_cross_guard = 20.0, step_height = 8.0;
        double support_margin = 3.0, settle_distance = 20.0, settle_delay = 1.0;
        double gait_start_speed = 50.0, gait_stop_speed = 29.0, gait_step_time_min = 0.28, gait_step_time_max = 0.5, gait_spacing = 0.5;
        double knee_max_flexion_deg = 150.0, fold_bend_dps = 240.0, heel_lift_max_deg = 35.0, leg_stretch = 1.02, hip_release_tau = 0.15;
        double root_dead_zone_deg = 25.0;
        double gait_stride_share = 0.8, gait_step_time_floor = 0.16; // stride held to the legs' reach (see feet_update)
        double hips_pull_max_cm = 12.0;
        bool com_over_midfoot = true; // standing, his centre of mass belongs over the middle of the feet, not over the ankles (6 cm from the heels' edge)
        double loco_speed = 100.0, loco_turn_dps = 30.0; // B&S ikLocomotionSpeedThreshold (1 m/s), ...AngularSpeedThreshold // the hips come down at most this far to keep a foot on the floor
        // Chasm: the hips (the button crouch, a recentre) never move faster than this, cm/s.
        double hips_max_speed = 250.0;
    };

    struct Input
    {
        double dt = 1.0 / 60.0;
        Vec3 eyes;                 // the view's eye point, world
        Quat head_rot;             // the headset's rotation, world
        Vec3 eye_offset;           // the eyes from the head bone, in the head's frame (eye_forward, 0, eye_up)
        bool hand_valid[2] = {false, false};
        Vec3 hand[2];              // controller grips, world
        double heading_deg = 0.0;  // the capsule's facing (the game's control yaw)
        Vec3 capsule;              // the capsule's middle, world
        bool have_loco_vel = false; // B&S: the weight comes from your locomotion (the stick's walk + your room walking), not
        Vec3 loco_vel;              // from whatever else moved the capsule (pushes, the game's corrections); world cm/s
        bool have_loco_turn = false; // B&S: the weight's turn term is your locomotion turn (stick or snap turn), not his
        double loco_turn_dps = 0.0;  // root following your head (looking around is not walking; turned balance steps cover it)
        Vec3 velocity;             // the capsule's velocity, world cm/s (stick walking and room walking)
        double floor_z[2] = {0.0, 0.0}; // the floor under each foot (world z)
        double sole_lift[2] = {0.0, 0.0}; // how much higher each ankle stands than the reference pose's ankle height so the
                                          // foot's own collision (foot and ball bodies) clears the floor (cm)
        bool reset = false;        // start over (new pawn, recentre, teleport)
        bool kick[2] = {false, false};
        Vec3 kick_ankle[2];        // where a kick puts the ankle, world
    };

    struct Output
    {
        bool valid = false;
        Vec3 pos[J_COUNT];         // world
        Quat rot[J_COUNT];         // world rotation of the bone, relative to its T-pose facing +X
        // Diagnostics.
        double knee_deg[2] = {0, 0};   // knee flexion
        double pitch_deg = 0;          // spine pitch
        double torso_yaw_deg = 0;      // chest's yaw
        double hips_short_cm = 0;      // how far the hips were held up by the knees (spine bent instead)
        double hips_pulled_cm = 0;     // how far the hips were pulled down to reach the feet
        double hips_off_cm = 0;        // his pelvis from under your head joint, across the floor
        double back_cm = 0;            // B&S: how far crouching put his hips behind your head (moveBodyBackWhenCrouching)
        bool clips = false;            // the moving legs are B&S's clips
        double heel_deg[2] = {0, 0};
        double lift_cm[2] = {0, 0};
        bool stepping[2] = {false, false};
        double loco_speed_now = 0, loco_turn_now = 0, weight_now = 1; // what set the B&S weight this frame
        double dbg_fwd = 0, dbg_side = 0, dbg_outside = 0, dbg_com_vel = 0, dbg_dist[2] = {0, 0}; // balance step diagnostics (replay tool)
        int step_why = -1;             // a balance step started this frame: 0 off balance, 1 overreach, 2 far from its spot, 3 turned, 4 settling
        bool walking = false;
        double locomotion_weight = 1.0; // B&S: 1 still (balance steps) .. 0 moving
        int steps = 0;
    };

    class Solver
    {
    public:
        Params p;
        Skeleton skel;
        const LocomotionClips* clips = nullptr; // B&S's walk/run/crouch-walk clips for the moving legs (else a computed gait)
        Output solve(const Input& in);
        void reset() { have_state_ = false; }
        // The feet's floor spots (world, z on the floor) for the glue's ground traces.
        Vec3 foot_spot(int side) const { return feet_[side].pos; }

    private:
        struct Step
        {
            Vec3 from;
            double from_yaw = 0, progress = 0, duration = 0.3, length = 0;
            bool landed = false;
        };
        struct Foot
        {
            Vec3 pos; // floor point under the ankle (world; z = floor)
            double yaw = 0;
            bool stepping = false;
            Step step;
        };
        bool have_state_ = false;
        double root_yaw_ = 0, pitch_ = 0;
        Foot feet_[2];
        int gait_ = -1; // (unused: the moving legs are the gait cycle)
        double gait_phase_ = 0.0, last_root_yaw_ = 0.0, turn_rate_ = 0.0;
        Vec3 gait_dir_{1, 0, 0};
        Vec3 last_capsule_, capsule_vel_;
        double clip_phase_ = 0.0, clip_hip_yaw_ = 0.0, clip_hip_shown_ = 0.0, clip_weight_ = 0.0;
        Vec3 clip_knee_[2];
        bool have_capsule_ = false;
        double still_time_ = 0;
        double midfoot_ahead() const;
        double foot_half_width() const;
        double dbg_outside_ = 0, dbg_fwd_ = 0, dbg_side_ = 0, dbg_dist_[2] = {0, 0};
        int best_why_ = -1, step_why_ = -1; // why the last balance step started (Output::step_why)
        Vec3 com_, com_vel_;
        bool have_com_ = false;
        double hip_drop_ = 0;
        Vec3 last_hips_;
        bool have_hips_ = false;
        int steps_ = 0;

        double root_turn(const Input& in, double head_yaw, const Vec3& head_joint, double dt);
        double foot_lift(const Foot& f) const;
        void feet_update(const Input& in, double dt, const Vec3& com, double root_yaw, double hips_yaw, const Vec3 hip_joints[2]);
        bool advance(Foot& f, const Vec3& target, double yaw);
        Vec3 spot(const Vec3& center, double yaw, int side, double spacing) const;
        Vec3 cross_guard(const Vec3& target, const Vec3& other, double yaw, int side) const;
        double outside_support(const Vec3& p) const;
    };
} // namespace hsvr::body
