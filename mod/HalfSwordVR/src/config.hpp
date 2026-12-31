// Settings read from HalfSwordVR.ini next to the mod. The file is re-read when it changes,
// so values can be tuned while the game runs.
#pragma once
#include <algorithm>
#include <string>

namespace hsvr
{
    struct Config
    {
        bool enabled = true;
        // vr_auto=1: VR (and everything else the mod does, test room included) only when SteamVR is
        // already running as the game starts (one of vr_auto_processes). Without it the mod stays out
        // of the way: no OpenXR (so SteamVR is never opened), no hooks, the game plays flat as if the
        // mod weren't installed. vr_auto=0: always start VR (OpenXR opens SteamVR if it is closed).
        int vr_auto = 1;
        // Comma-separated process names that count as "SteamVR is running".
        std::string vr_auto_processes = "vrserver.exe,vrmonitor.exe";
        // 1 = load the OpenXR API layers other programs register for every OpenXR app (a frame
        // generation layer, for one), like any OpenXR game does. 0 = talk to SteamVR directly.
        bool xr_api_layers = true;
        // Comma list of API layer names to leave out (the log's "OpenXR: API layer ..." lines name them).
        std::string xr_api_layers_skip = "";
        // 1 = load the OpenXR API layers that come with the mod (Mods\HalfSwordVR\xr_layers: OFXR-Bridge frame
        // generation), always on, nothing installed for other games. 0 = leave them out.
        bool xr_bundled_layers = true;
        // 1 = the engine draws its eye depth into a texture the mod owns, and each frame's depth goes to SteamVR with
        // the picture (OpenXR depth layer), so SteamVR's reprojection and the mod's own spacewarp can move near and far
        // things by their real distance. 0 = the engine keeps its own depth and the headset gets the picture only.
        bool xr_depth = true;
        // 1 = when SteamVR offers frame synthesis (XR_EXT_frame_synthesis, its spacewarp: it makes the frames the game
        // doesn't, from each frame's depth and motion), each frame goes with what it needs for that. Needs xr_depth=1.
        bool xr_frame_synthesis = true;
        // 1 = also ask SteamVR to let the game run at a lower rate while frame synthesis fills in (more time per frame,
        // like a locked half-rate spacewarp). 0 = SteamVR decides.
        bool xr_frame_synthesis_relaxed = false;
        // 1 = a new picture whose own headset frame was already used up (one frame ended without its picture, e.g. after
        // a long hitch) is held back once so the next picture goes out on its own frame again. Without it pictures can
        // stay one frame late until a level load (Dec 14). 0 = off (counted in the log's Pacing lines only).
        bool xr_pace_hold_late = false;
        // Older name of the same switch: require_steamvr_running=0 is the same as vr_auto=0.
        bool require_steamvr_running = true;
        // Unknown game build warning (game_build.cpp): 1 = check which Half Sword build runs (Steam build id, else the exe's
        // SHA-256) against the builds the mod was tested on; on another build the log says so and a note shows in the headset.
        // The mod runs either way. 0 = no check.
        bool game_build_check = true;
        // Seconds the headset note stays up (once a launch); 0 = log only.
        double game_build_warning_s = 30.0;
        // Where the note floats: this far from your eyes (cm), this far under where you look (deg; the menu panel ends ~20 deg down).
        double game_build_note_cm = 80.0;
        double game_build_note_down_deg = 24.0;
        // More builds to treat as tested, comma list of steam:<build id> / exe:<sha256> (the log's "Game build:" lines).
        std::string game_builds_known = "";
        // Fraction of the headset's recommended per-eye resolution the engine renders at.
        double render_scale = 0.75;
        // Size of the world relative to you. 1 = life size.
        double world_scale = 1.0;
        // Where the view sits: "head" (character's head bone), "camera" (the game's own camera).
        std::string anchor = "head";
        std::string head_bone = "head";
        // What "straight ahead" follows in first person: "aim" (where the player aims with the
        // mouse; steady) or "camera" (the game's own camera, which trails the aim and shakes).
        std::string heading = "aim";
        // Offset from the head bone to between the eyes, in cm, along the head's forward and up.
        // Willie's own eyes (SK_Head_Willie reference pose, head bone at z 162.99): eyeball centres
        // (+-3.07, 9.54, 171.49), cornea front y 10.64, so the eye's nodal point (~0.7 cm behind the
        // cornea) is 9.9 forward and 8.5 up. Every helmet's eye slit is cut for that spot (slit
        // centres 7.1-9.0 cm up, median 8.3, helmet_eye_slits.md). The old 9 / 7 was never measured
        // and sat 1.5 cm under the slits.
        double eye_forward_cm = 9.9;
        double eye_up_cm = 8.5;
        // Your standing height is his standing height. The view's height comes from where your head is against the
        // recenter's head height, and the only recenter is taken by itself when the headset session starts (or Home):
        // on Dec 13 that was on the splash screen with his head 13 cm under his standing height, so for the whole
        // session his eyes sat 13 cm over Willie's, his legs could not reach the floor (heels up 35 deg, feet off the
        // floor), the game's foot traces found no floor within 29 cm and he screamed falling while standing.
        // 1 = whenever you hold your head steady (view_height_steady_cm) higher than the recenter's height for
        // view_height_hold_s with your head about level (within view_height_level_deg), that becomes the height
        // that means "standing straight", eased in at view_height_ease_cms. It only ever goes up (crouching never
        // moves it); Home takes it from where your head is again.
        bool view_height_from_standing = true;
        double view_height_hold_s = 1.5;
        double view_height_steady_cm = 2.0;
        double view_height_level_deg = 25.0;
        double view_height_ease_cms = 10.0;
        // Seconds of smoothing on the head anchor (0 = none). Takes the physics jitter out.
        double anchor_smoothing = 0.06;
        // Controllers and headset placed in the world from the view anchor as it will be this frame
        // (where he is now), not as it was set up for the frame before (hands shook while walking).
        bool tracking_current_anchor = true;
        // 1 = the room walking handed to his capsule is taken into the view at once, not smoothed with
        // anchor_smoothing: the capsule moves by it the same frame, so smoothing it swung the world by
        // each step (and hands placed earlier in the frame were off by the smoothing's step).
        bool anchor_room_unsmoothed = true;
        // Near clip plane of the eyes, cm. Helmet walls sit 2.3-4.6 cm from your eyes (measured on every
        // helmet mesh, helmet_see_through.md), and off to the side their depth along the view is even
        // less: at 4 cm the sides of closed helmets were cut away and you saw the world through them.
        double near_clip_cm = 1.0;
        // 0 = auto (decode sRGB unless the engine target is a float format), 1 = always decode, 2 = never.
        int gamma_mode = 0;
        // Show the game's flat picture (menus, HUD) on a floating panel.
        bool ui_panel = true;
        // The panel shows while a menu is up (game paused, intro, main menu, or a mouse pointer
        // showing); the menu-panel key puts it up during play too.
        // During play the game window holds only the game's HUD (UI_HUD): full-screen pictures (pain, blood, heat, cold,
        // waking up, low stamina/consciousness, the limb blood splats at the screen edges). 1 = that whole picture is laid over
        // both eyes, fixed to the head, as flat shows it on the monitor. 0 = not shown in the headset.
        bool hud_vignette = true;
        // Where the flat picture's edges sit: this many degrees left/right and up/down of straight ahead (beyond them its edge
        // colour carries on to the edge of the view). Flat on a monitor is about 45 x 29.
        double hud_picture_deg = 45.0;
        double hud_picture_deg_v = 40.0;
        // The game window's picture holds the HUD's coverage in its alpha. The game's default window format keeps only 2 bits
        // of it, which loses the dark layers (dark vignette, waking up, heat, stamina shading). 1 = the mod puts
        // r.DefaultBackBufferPixelFormat=0 (8-bit alpha) in the game's Engine.ini [SystemSettings]; it takes effect from the next start.
        bool hud_window_8bit = true;
        // The flat game's blackout (BLACK: consciousness 10..0, waking up) as an aggressive dark vignette that never blacks out:
        // as dark as the game makes it, at most hud_black_max, none within hud_black_clear_deg of straight ahead, full darkness
        // hud_black_ramp_deg further out. (Matthew 2026-12-09.) The game's own BLACK layer is hidden in the headset.
        double hud_black_max = 0.85;
        double hud_black_clear_deg = 12.0;
        double hud_black_ramp_deg = 15.0;
        // 1 = the floating panel comes up where he looks (ui_distance_m out) and stays there until it goes; 0 = at the last
        // recenter's spot (Home, or the start) every time.
        bool ui_panel_at_view = true;
        // The game's full-screen after-fight and death screens (the win picture, the next-fight menu, the defeat screens)
        // go on the floating panel, not over the eyes with the HUD: comma-separated widget class names.
        std::string ui_panel_widgets = "UI_WIN_C,UI_NextFIght_C,UI_Lose_C,UI_DeathDoor_C";
        double ui_distance_m = 1.1;
        double ui_width_m = 1.25;
        double ui_height_offset_m = -0.05;
        // How solid the panel's menus and HUD are drawn: opacity = brightness x this.
        double ui_opacity_gain = 2.0;
        // Darkness of the sheet behind the panel while a menu is up (0 = none, 1 = solid).
        double ui_menu_backdrop = 0.92;
        // While a menu is up, point a controller at the panel to move the mouse pointer there; the
        // trigger clicks (held drags).
        bool ui_pointer = true;
        // Menu button on the controllers: left menu button = Escape (pause / close the pause menu, held while held).
        // (Continue after a won fight is right A held, the game's own G: surrender_input.)
        bool menu_buttons = true;
        // Also use the coverage the game's UI pass leaves in the window's alpha channel. Off by
        // default: the window only has four levels of alpha, which shows as rings on soft overlays,
        // and the dark sheet behind menus already keeps dark menu parts visible.
        bool ui_use_alpha = false;
        // Show the left eye's picture (with menus) in the game window on the monitor.
        bool mirror_window = true;
        // 1 = the monitor shows a window-shaped cut-out of the left eye (fills the window, no black
        // bars); 0 = the whole left eye fitted inside the window (black bars at the sides).
        int mirror_view = 1;
        // Shape of the monitor picture, width / height (1.7778 = 16:9, the YouTube player). In a window
        // of another shape it is centred with black around it, never stretched. 0 = the window's shape.
        double mirror_aspect = 1.7778;
        // Size the mod sets the game window to, "<width>x<height>" (windowed), e.g. 2560x1440 for a
        // 16:9 recording on an ultrawide monitor. Empty = the game's own window size.
        std::string mirror_window_res;
        // Keep the mouse pointer inside the game window while it is in front (menus too), so aiming with
        // the mouse never runs out of the window when it does not cover the whole monitor.
        bool mouse_clip_window = true;
        // Widest the monitor picture is, degrees side to side (less when the eye does not cover it).
        double mirror_fov_deg = 90.0;
        // The monitor picture follows the head smoothed over this many seconds (0 = exactly the head).
        double mirror_smooth_s = 0.1;
        // 1 = keep the monitor picture's horizon level (head tilt taken out).
        bool mirror_level = false;
        // Virtual key codes. 0x24 = Home, 0x23 = End, 0x2D = Insert.
        int recenter_key = 0x24;
        int toggle_ui_key = 0x23;
        // Switches between the view from the character's head and the game's own camera.
        int toggle_view_key = 0x2D;
        // Flips between full-resolution mode and the fallback while playing. 0x22 = Page Down.
        int toggle_mode_key = 0x22;
        // A head position is matched to its picture by order. One that was taken more than this
        // many finished Presents before its picture is presented cannot belong to that picture
        // (the engine never runs further ahead) and is skipped. -1 = no check.
        int pose_max_age = 2;
        // 1 = the eyes are drawn at the headset's own resolution and menus float on a panel.
        // 0 = fallback: both eyes are squeezed through the game window (lower resolution).
        bool separate_render_target = true;
        // Picture tuning, passed on to the engine when set (-1 = leave the game's own value).
        // sharpen: 0 = none, 0.5 to 1 = crisper. screen_percentage: the share of the eye size the
        // engine draws before its upscaler brings it up to full size (100 = no upscaling).
        double sharpen = -1.0;
        double screen_percentage = -1.0;
        // 1 = in VR the game upscales with NVIDIA DLSS Super Resolution (r.NGX.DLSS.Enable 1) instead of its own TSR: sharper at the
        // same screen_percentage, and it is what OFXR's foveated DLSS and Hybrid frame generation (game motion and depth instead
        // of optical flow alone, much less ghosting) work from. Put back whenever the game turns it off (it applies its saved
        // settings again on level loads). Does nothing on a card without DLSS. 0 = the game's own choice.
        bool vr_dlss = true;
        // 1 = keep the engine's clouds in the one mode that places them correctly for the second
        // eye (see keep_clouds_correct in dllmain.cpp). 0 = leave the game's cloud mode alone.
        bool fix_clouds = true;
        // The cloud mode used in place of a faulty one: 2 or 0 (r.VolumetricRenderTarget.Mode).
        // 2 lays the clouds over the scene with a test per full-size pixel. 0 does it from a
        // half-size picture, which lets cloud land on thin far things (a steeple, leaves) and
        // makes them flicker.
        int cloud_mode = 2;
        // How densely the game's bounce lighting (Lumen) is sampled: one light sample per this many
        // pixels (r.Lumen.ScreenProbeGather.DownsampleFactor). Half Sword uses 64, which in the
        // headset is only about 16 samples across an eye and makes far thin things flicker and
        // plants look blotchy. The mod lowers it to this value; it never raises a smaller value
        // the game chose. 32 = twice as dense, 16 = four times (costs more), 8 = eight times.
        // 0 = leave alone. The player compared 32, 16 and 8 in the headset and chose 16.
        int light_samples = 16;
        // 1 = also wipe the stand-in pictures that the game's built-in frame generation add-on
        // makes the game draw its menus on (see "stand-in window pictures" in vr_present.cpp).
        // Without it closed menus and old mouse pointers stay visible on the menu panel.
        bool wipe_standins = true;
        // 1 = write down what each menu slider is doing (value, holding the mouse, pointer over
        // it) whenever it changes. For troubleshooting; can be switched while the game runs.
        bool log_sliders = false;
        // Extra engine console commands to run, separated by semicolons (for tuning; empty = none).
        std::string extra_commands;
        // 1 = while the headset is asleep or showing something else, the game keeps running at
        // normal speed (a helper thread keeps the headset link alive). 0 = the game always waits
        // for the headset, which can make it crawl while the headset sleeps.
        bool idle_helper = true;
        // Developer switches.
        bool log_poses = false;
        // Frame-by-frame recording (like the B&S logger): every tick of his, one CSV row with the
        // headset, both controllers and their buttons, his drawn hands, head, pelvis and feet, each held
        // item and its hold, crouch and the game's own state; logs\frames-<time>.csv (Matthew 2026-11-19).
        bool log_frames = true;
        // Bug-marker replay (Matthew 2026-11-22): the mod keeps the last seconds of his head, hands,
        // controllers, body bones and held weapons in memory (no disk writes); holding the left Y button
        // (left B on Index) for replay_hold_s saves replay_before_s before the press and replay_after_s
        // after it to Mods\HalfSwordVR\replays\replay-<time>.csv, with the log lines of that window.
        // The press plays three strong pulses on both controllers (no other buzz in the mod repeats).
        bool replay_capture = true;
        double replay_hold_s = 0.8;
        // A jump press (Frame left D-pad Down) waits this long and is dropped when the bug marker (D-pad Left)
        // comes with it: the same thumb clicks both (playtest 2026-11-23: 6 of 17 markers jumped).
        double jump_marker_guard_s = 0.15;
        double replay_before_s = 10.0;
        double replay_after_s = 5.0;
        // How much of earlier runs the mod keeps (Dec 8 2026: logs\ had grown to 39 GB and filled C:).
        // Checked once at launch; the oldest go first. logs\ holds each earlier run's log and its deep
        // recording folder (up to ~2 GB a run with log_frames): at most keep_logs_gb in all and
        // keep_logs_count of each, the newest 2 of each always kept. replays\: at most keep_replays_gb,
        // the newest 50 always kept. save_backups\: the newest keep_save_backups test-room save copies.
        // 0 = no cap.
        double keep_logs_gb = 8.0;
        int keep_logs_count = 40;
        double keep_replays_gb = 3.0;
        int keep_save_backups = 30;
        // Write "Input:" lines to the log: which window has the keyboard, Esc and menu clicks,
        // gamepad sticks, and how fast the view is turning.
        bool log_input = true;
        // Save troubleshooting pictures of the menu layer and the monitor every this many seconds
        // into Mods\HalfSwordVR\captures (0 = off).
        double capture_seconds = 0.0;
        // 1 = take those pictures only while the game shows a mouse pointer (menus), and only the
        // menu layer, so that a short visit to one menu screen is not overwritten by a fight.
        bool capture_menus_only = false;
        // Test without a headset: a pretend headset that slowly looks left and right. The two
        // eye views show side by side in the game window.
        bool dev_fake_headset = false;
        // Test A/B only (thread 885n32): 1 = the right hand waits on the game's reel before holding an item the mod's grip took (the
        // old way, which charged the game's hand burn for the joint fighting the item's keep-where-it-lay teleports).
        bool dev_grab_wait_reel = false;
        // Test: a hand on a body/object on flat's arm spring stops at his arm's length again (the arm doesn't stretch after it).
        bool dev_grab_flat_no_stretch = false;
        // The pretend headset holds still, looking dev_fake_yaw degrees to the left and
        // dev_fake_pitch degrees up of where it looked when the game started.
        bool dev_fake_still = false;
        // Test of the depth hand-over without a headset: with dev_fake_headset=1 the eyes go to their own target (nothing
        // of them shows in the window) and the engine draws its depth into the mod's texture, as with a headset (xr_depth).
        bool dev_fake_depth = false;
        // Tests of the unknown-build note: ignore the built-in tested-build list / read the Steam manifest as if the game lived here.
        bool dev_build_forget_builtin = false;
        std::string dev_build_game_root = "";
        // dev_inertia_probe (tests, logs only): each held weapon's Chaos particle as the solver has it (InvI, the engine's
        // inertia conditioning, bounds, every joint on it) on pickup and once a second ("InertiaProbe:"). Changes nothing.
        bool dev_inertia_probe = false;
        bool dev_overswing = false; // tests: measure the weapon's overswing past the hand after the hand stops sharply (hsvr.expect over_*); changes nothing
        double dev_fake_yaw = 0.0;
        double dev_fake_pitch = 0.0;
        // How much the pretend headset moves when it is not held still: 1 = the full slow look
        // left and right, 0.04 = about as much as a head that is trying to keep still. The
        // movement is added to dev_fake_yaw and dev_fake_pitch.
        double dev_fake_scale = 1.0;
        // Unattended tests: "seconds:command" entries separated by semicolons, counted from the
        // moment the mod is ready. A command is an engine console command. Read once at the start.
        // Example: 20:open /Game/Maps/Arenas/Map_Arena_Slums;50:r.Fog 0;56:r.Fog 1
        std::string dev_script;
        // Test room: 1 = from the first menu straight into a Free Mode arena (test_room_map) with
        // test_room_foes foes (1-10) whose AI is off - they never fight back, keep full physics,
        // fall and get up - stood behind you, and two weapon tables in front of you with one weapon
        // of every kind. Your save is copied first (save_backups\ in the mod folder) and every
        // write the game makes to it in the room is undone; leaving the room puts it all back.
        // Read at launch. 0 = normal game.
        bool test_room = false;
        // 1 = in Free Mode the fencer's dialog (the tavern's "Train") gets a Train button that takes
        // you into the test room instead of the cellar (progression's Train is not changed).
        bool test_room_button = true;
        // The level the room opens: the game's cellar (Matthew 2026-11-22; the Yard before).
        std::string test_room_map = "/Game/Maps/Arenas/Map_Arena_Cellar";
        // The headset shows black while the room is put up and fades in once it is ready, so nothing
        // is seen popping in. 0 = see the level as it loads.
        bool test_room_blackout = true;
        // Two Blade & Sorcery style spawn books on lecterns beside the tables (weapons left, Willies
        // right): point at a line with an empty hand and pull the trigger.
        bool test_room_books = true;
        bool test_room_wall_layout = true;  // cellar: tables and books against the north wall (Matthew 2026-11-23)
        bool test_room_freeze_props = true; // cellar: hay bundles and barrels hold still (they are authored overlapping)
        // The small light over each book's page (the engine's unitless light intensity; 0 = none).
        double test_room_book_light = 0.0; // 0: bright self-lit text reads best on the dark wood (2026-11-23)
        double test_room_fight_x = 1720.0; // where fighting Willies from the book appear (the cellar's coffin corner)
        double test_room_fight_y = 40.0;
        int test_room_foes = 4;
        // The foes' tier (armour and weapons): -1 = a random tier each, 0 Beggar .. 8 Lord.
        int test_room_tier = -1;
        // The table weapons' tier: -1 = random 0-7 each, 0 Beggar .. 8 Lord.
        int test_room_weapon_tier = -1;
        // A foe out of the fight (killed, or beaten and given up) gets a new one, passive, in his place
        // test_room_respawn_seconds later, so the room keeps test_room_foes of them. 0 = no new foes.
        bool test_room_respawn = true;
        double test_room_respawn_seconds = 10.0;
        // His body is removed this many seconds after he was out (never while you hold or grab him,
        // or a weapon in your hand is stuck in him). 0 = bodies stay.
        double test_room_despawn_seconds = 7.0;
        // A crossbow on the second table and a quiver of 20 bolts on your hip: 1 = when you come in by
        // the Train button, 2 = always (also test_room=1 boots), 0 = never.
        int test_room_crossbow = 1;
        int stereo_slot_offset = 0; // 0 = find automatically

        // ---- Phase 2: controllers (read only) and the player physics test ----
        // Write the controllers' positions, buttons and sticks to the log once a second, with the
        // distance from each controller to the character's hand bone.
        bool log_controllers = true;
        std::string hand_bone_left = "hand_l";
        std::string hand_bone_right = "hand_r";
        // 1 = a short buzz on a controller each time its trigger is pulled all the way (checks vibration).
        // Read SteamVR's hand skeleton (XR_EXT_hand_tracking) for finger curls when it offers one.
        bool input_hand_tracking = true;
        // Use SteamVR's native Steam Frame controller layout when offered (D-pad directions each get
        // their own job: Down jump, Up grip flip, Left bug marker). 0 = SteamVR remaps the Touch layout.
        bool input_frame_layout = true;
        // Controller tracking jumps (ctl_jump_filter.hpp): a controller moving faster than input_jump_cms
        // (cm/s, relative to the head; + input_jump_slack_cm a tick) is a tracking jump, not a hand: its last
        // good pose is held until the tracker jumps back and then moves like a hand for input_jump_calm_ticks
        // ticks (or comes back to the held pose, or input_jump_hold_max_s passes), then eased in over input_jump_ease_s.
        bool input_jump_filter = true;
        double input_jump_cms = 3000.0;
        double input_jump_slack_cm = 5.0;
        int input_jump_calm_ticks = 3;
        double input_jump_hold_max_s = 1.5;
        double input_jump_ease_s = 0.1;
        bool haptics_test = false;
        // 1 = once a second, where your character's body, head and hands are.
        bool log_body = false;
        // TEST ONLY (Phase 3 probe). 1 = on your character's animation (ABP_Willie on the hidden
        // DriverSkeleton), set the end-of-graph "Modify Bone" node for dev_pose_bone to this
        // rotation (degrees, component space, replacing the animation), to check that the mod can
        // pose bones that way. The node table is logged once.
        bool dev_pose_probe = false;
        std::string dev_pose_bone = "head";
        double dev_pose_pitch = 0.0, dev_pose_yaw = 0.0, dev_pose_roll = 0.0;

        // ---- Phase 3: your body posed by you (off until tested) ----
        // 1 = your character's physics off; his head turns with the headset, his arms reach for
        // the controllers, and his body moves with you around the room. Can be flipped while
        // playing; switching back restarts nothing, so restart the fight afterwards.
        bool pose_body = false;
        bool pose_head = true;
        // His head bone is put where your headset says it is (the body solver hangs his neck and spine
        // from it), so the helmet keeps still in front of your eyes (Matthew 2026-11-19).
        bool pose_head_lock = true;
        // Your room steps are measured this far (cm) below your head joint, turning with your head
        // (about the base of your neck), so a nod or head tilt is not a step. 0 = at the head joint.
        double pose_room_neck_base_cm = 12.0;
        // 1 = his body, head and worn armour animate every frame (no update-rate skipping).
        bool pose_no_uro = true;
        // 1 = your helmet (and his head) are moved to this frame's headset pose right when the view takes
        // it, just before drawing. The body is posed from the headset pose of the frame before (the pose
        // is read when the views are set up), so a helmet following his head trailed your view by one
        // frame of head motion and slid around in front of your eyes.
        bool pose_helmet_late = true;
        // 1 = his visible body updates after his posed skeleton every frame (it copies its pose), never before.
        bool pose_mesh_after_driver = true;
        bool pose_arms = true;
        // The elbow solver's costs (the framework's values): wrist bend past flex_deg / sideways past dev_a (thumb way) or dev_b,
        // x wrist_weight; forearm twist past twist_deg x twist_weight; ribcage half-width (cm); elbow tucked across the body x tuck_weight.
        double pose_elbow_wrist_weight = 8.0, pose_elbow_wrist_flex_deg = 50.0, pose_elbow_wrist_dev_a_deg = 30.0, pose_elbow_wrist_dev_b_deg = 15.0;
        double pose_elbow_twist_weight = 4.0, pose_elbow_twist_deg = 70.0, pose_elbow_ribs_half_cm = 14.0, pose_elbow_tuck_weight = 2.0;
        bool pose_arm_chest_frame = true; // the elbow solver's forward/outward from his drawn chest, not the capsule heading
        bool pose_follow_room = true;
        // 1 = while posed, your character's capsule only moves when you walk: the game's own pull
        // toward the body (and hit stumbles, dodges and leans) is undone after each of his ticks.
        bool pose_hold_capsule = true;
        // 1 = his capsule never shoves loose things: the engine's character physics interaction (a touch impulse of his
        // speed x the item's mass, unclamped since the game's MaxTouchForce is 0, and the per-tick repulsion of what overlaps
        // the capsule) is off. Playtest 2026-11-23 17:23 local: crouched with his legs still, a lantern by his capsule
        // flew off at 6.7 m/s while the game dragged the capsule 48 cm a tick toward his hips.
        // Off until proven: run 9 86af79d the floor_kick test reproduced no kick either way, and with it on walking into a
        // passive foe slowed to 85 cm/s (319 off).
        bool pose_capsule_no_push = false;
        // 1 = loose weapons near his legs pass through them (thighs, calves, feet, hips, capsule, leg/cuirass proxies, worn gear):
        // his posed legs never kick what lies at his feet (Matthew 2026-11-24: "I dont want willies feet kicking stuff
        // around"; PC run 10 d82b641: a crouch to 85 cm pushed a lantern 50 cm at 2.5 m/s). The game's own kick still hits.
        // Since Dec 14 also every other loose physics thing near his legs (the Arena Pit bridge's planks: a still posed foot threw one
        // 62 cm), found by an overlap round his legs; his feet still stand on it and press it with his weight.
        bool pose_legs_pass_loose = true;
        bool pose_slot_anchor = true; // what hangs on his back slot is held by a kinematic sphere put on his drawn chest/bone every frame, not his kinematic skeletal body (that made it buzz 25-55 rad/s standing still; rounds 19-21 2026-12-09)
        bool pose_slot_anchor_belt = true; // the same anchors for his belt slots and the scabbard pins on him (they hang on his kinematic pelvis body; round 27 belt seen 9x flat)
        bool pose_shoulder_slot_on_chest = true; // a shield slung on his shoulder slot hangs from his chest (spine_05), not his tracked left upper arm (Matthew 11-24: pavise jitters on his back standing still)
        double pose_stamina_still_m_s = 0.5; // stamina: below this hand speed against his body only the held weight tires him, from 3x it all the hold's force/turn (Matthew 11-24: walking, crouch-walking, stairs drained stamina); 0 = off
        // How near his legs (hip, knee, ankle or toe point) a loose weapon must come to pass through them (cm). It
        // collides with them again once 15 cm farther than this for 0.3 s, or when a hand takes it.
        double pose_legs_pass_loose_cm = 40.0;
        // Test switch: 1 = while a loose weapon passes through his legs it also ignores his capsule's whole object channel
        // (channel-wide, so off: the project keeps to per-pair ignores; his capsule's moves ignore the item instead).
        bool pose_legs_pass_capsule_channel = false;
        // 1 = his body faces where you face: it follows your headset once you look more than
        // pose_turn_dead_zone_deg away, turning at pose_turn_speed_dps. The mouse or stick still
        // turns you as well.
        bool pose_body_turn = true;
        // 1 = while the controllers are tracked, the mouse neither turns him nor tilts his look (the
        // control pitch is held at 0); with mouse and keyboard play the mouse works as before.
        bool pose_mouse_off_with_controllers = true;
        // Who drives the arms in VR: "auto" (mouse and keyboard take over when you click or press a
        // key while the controllers have had no button, trigger or grip for input_kbm_quiet_s; any
        // controller button gives them back), "controllers" (always the controllers when tracked) or
        // "keyboard" (always the game's own mouse-and-keyboard arms; head still tracked).
        std::string input_mode = "auto";
        double input_kbm_quiet_s = 1.0;
        // Key that flips between controllers and mouse and keyboard (0x21 = Page Up; 0 = none).
        int input_mode_key = 0x21;
        // 1 = on mouse and keyboard, mouse up and down tilts the view (and aims, as in the flat game).
        bool input_kbm_mouse_pitch = true;
        double pose_turn_dead_zone_deg = 60.0;
        double pose_turn_speed_dps = 150.0;
        // The most your head can be turned from his hips (a neck's reach): past it the hips come
        // round with you at once.
        double pose_turn_max_deg = 85.0;
        // Spawn yaw (playtest 2026-11-22 10:04Z: helmet, chest, hips and lean 13 deg off for a whole life).
        bool pose_turn_spawn_guard = true;  // body turning never writes the last body's yaw onto a new one
        bool pose_calib_body_facing = true; // calibrate against the way the body really faces, not the control yaw
        // Controller sticks: the left stick walks (toward where you look with "head", or where your
        // body faces with "body"), the right stick turns you ("smooth", "snap" or "off").
        bool pose_stick_walk = true;
        std::string pose_move_relative = "head";
        std::string pose_stick_turn = "smooth";
        double pose_stick_turn_dps = 150.0;
        double pose_snap_turn_deg = 30.0;
        double pose_stick_dead_zone = 0.15;
        // Walk and run (see sprint_before_tick, move_speed_after_tick in dllmain.cpp). The stick walks at the game's
        // "Walk Speed Rate Run" = pose_move_walk_rate (1 = the flat game's walk, its CapsLock state; 2 = its default run;
        // 0 = leave the game's own value). Swinging your arms (Blade & Sorcery's run) blends up to the game's
        // "Running Speed Rate": each hand's up-and-down speed pose_sprint_min_ms..max_ms (m/s) -> 0..1, averaged,
        // eased at pose_sprint_smoothing per second, only while the stick points within acos(pose_sprint_run_dot) of
        // straight ahead in the frame it steers by (pose_move_relative: the head, as B&S's body follows its head), never
        // with both hands on one item.
        double pose_move_walk_rate = 1.0;
        bool pose_sprint = true;
        double pose_sprint_min_ms = 0.5;
        double pose_sprint_max_ms = 2.0;
        double pose_sprint_smoothing = 2.0;
        double pose_sprint_run_dot = 0.75;
        // How you sprint (Matthew 2026-12-07: B&S's arm swing his pick, a left stick click as the other way):
        // 1 = swing your arms (Blade & Sorcery, PlayerControl.UpdateRunning), 2 = left stick click while you walk
        // toggles a full run until you let the stick go (a click with the stick still is a kick, see kick_input),
        // 3 = both (default: Matthew 2026-12-07 23:57Z moved the kick to the right stick so the left click is the sprint).
        // pose_sprint 0 turns all of it off.
        int pose_sprint_mode = 3;
        // The left stick click's sprint survives the stick passing through centre for this long (s): reversing or a
        // loose thumb crosses centre for ~40 ms (Dec 10 m22). Let go longer than this and the sprint ends.
        double pose_sprint_release_s = 0.25;
        // The game's backward/sideways slow-down (x0.75) read from the stick's own way (forward = where the stick steers
        // from, pose_move_relative; the flat game's forward is where you look) instead of from where his ragdoll hips
        // sit under the capsule.
        bool pose_move_dir = true;
        // What you carry (held, belted, on the back, strapped pavise; the game's "Mass Default") slows the walk:
        // x MapRange(kg / FClamp(MapRange(Muscle Rate 0..1 -> 20..40), 1) 0..1 -> 1..pose_move_weight_floor), the game's
        // legs-armour strength cap and its full-load floor (0.25).
        bool pose_move_weight = true;
        double pose_move_weight_floor = 0.25;
        // Weapon in hand: the game's hand joint becomes a spring toward your hand (1) instead of
        // locked (0). pose_grip_strength_kg is the most it can hold up (kg weight), pose_grip_hz how
        // briskly it follows (natural frequency), pose_grip_damping the damping ratio (Chaos solves
        // drive damping against the spring's own correction each step, so 1 makes it sag ~16 cm; 0.3
        // holds as well as the game's locked grip, tests 25-26), pose_grip_radius_cm
        // the lever used for the turning strength, pose_grip_buzz the buzz strength for the gap (0 off).
        bool pose_grip_spring = true;
        // The mod's hold (replaces the spring when on): the game's hand joint goes free and the mod's B&S joint holds the item
        // (see THE HOLD below).
        bool pose_grip_hold = true;
        // His stats on the hold: strength (Muscle Rate), that arm's tonus (injury, exhaustion) times
        // consciousness, and stamina scale its force and torque caps (1 = a fresh, healthy Willie).
        // Stamina at 0 leaves pose_body_stamina_floor of it; never below pose_body_strength_min.
        bool pose_body_strength = true;
        double pose_body_stamina_floor = 0.5;
        double pose_body_strength_min = 0.1;
        // Holding and swinging cost stamina through the game's own rules: the hold's force and torque
        // (capped) go into the game's per-hand burn (as its hand joint would), x Muscle Rate's factor x
        // this scale, kept from pose_stamina_gate up (the game's 10); the game then applies its swing
        // speed, fat, temperature and armour factors and regenerates as usual.
        bool pose_stamina_game_rule = true; // hold burn = the game's own factors x pose_stamina_scale (no size-gain discount, no tier x)
        bool pose_stamina_arm_cap = true; // hold burn reads at most what the arm's drive may apply (its pull / turn caps)
        // Matthew 2026-12-18 "Charge like flat's rigid grip": a held weapon's hand burn is read off the load a rigid hand-to-weapon
        // lock (flat's hand joint) would carry to move it as your controller asks (mass x acceleration against gravity, inertia x turn
        // change, about the grip), then the game's own rule: x0.01 x Muscle Rate x twist, gate 10, no scale, no give-back, no arm cap.
        // 0 = the hold joint's own load with pose_stamina_scale / gate / cap give-back / arm cap (before Dec 18). Fists unchanged.
        bool pose_stamina_rigid = true;
        double pose_stamina_cap_power = 3.0; // while the swing cap holds a weaker Willie: hold burn x (1 / pose_swing_cap_scale)^this (0 = off)
        double pose_stamina_scale = 4.0; // Matthew 2026-11-21: 12 was far too much in play (one swing emptied the bar), back to 4
        // The game keeps a hand burn only from 10 up. Its hand joint is spiky (flat runs 2026-11-21: 30%
        // of fast-swing ticks over 10), the mod's spring hold smooth (never over 10 at the same
        // swings), so with the gate VR never paid; with none its mean matches the flat game's.
        double pose_stamina_gate = 0.0;
        // A fist's burn x this, on top of the game's own fist factor (Hands Rigidity x Fisting Rate).
        double pose_stamina_fist_scale = 1.0;
        // A weapon above his tier (the game's Enum_Ranks; his tier read off his Muscle Rate by the ladder the game's character
        // generator gives each tier) weighs on him: its hold's drive x (1 + tiers over)^-pose_tier_drive_power, its stamina
        // x (1 + pose_tier_stamina_gain x tiers over^pose_tier_stamina_power). pose_tier_weakest: the top tier the weakest body (Muscle Rate -1) wields
        // freely (Matthew 2026-12-06: min height / min weight = beggar and peasant weapons only).
        bool pose_tier_weight = true;
        double pose_tier_weakest = 1.0;
        double pose_tier_drive_power = 0.35;
        double pose_tier_stamina_gain = 7.0;
        double pose_tier_stamina_power = 0.4;
        // 1 = the game's 'Lawnmower Rate' (mouse waggle spam penalty) kept at 0 for your player: with
        // Aim Vector always 0 in VR it read every fast real swing as spam (x10 stamina, x0.5 grip).
        bool pose_no_lawnmower = true;
        bool pose_no_shiver = true; // VR: the game's cold Shivers (animation only) kept at 0 on his body
        // Foes read your threatening stance from your real blade (Willie_BP "Threatening Stance", which the flat game
        // sets from the attack button + centred mouse aim or a thrust; VR never set it): a held weapon, its arm not
        // broken, the blade pointed at the nearest foe within pose_vr_stance_deg, or thrust at him. A foe facing you
        // in reach then stops committing to an attack regardless (AI_BP Being Threatened -> Attack Anyway off).
        bool pose_vr_stance = true;
        // Foes aim their swings at weak spots (Matthew 2026-12-11, beyond vanilla; 0 = exactly the flat game). The game aims
        // every swing at the target's spine_05 (the swing's direction in aim space comes from where
        // his chest is in the foe's spine/view frame). With this on, each swing picks one spot instead: head, neck, chest,
        // an upper arm or a thigh, likelier the more damage a hit there does (head x15, neck x7.5) and the less armour is on
        // that bone (Willie_BP Armor Bones Weights Floats). Thrusts and polearm/half-sword swings are untouched (the game
        // aims those straight ahead or sideways, not at a bone). Works on every foe, against him or another Willie.
        bool foe_aim_weak_spots = true;
        // 1 = his swing goes around your blade: the game pulls his strike toward your blade by Threat Level, so with your guard up
        // half his swings met your weapon (Dec 22). The spot he aims at is moved foe_aim_open_cm further from your blade and that
        // pull is undone. 0 = the game's pull.
        bool foe_aim_around_guard = false; // off: both versions tried (full undo, shift only) cut him less in tests (44 and 54 vs 83)
        double foe_aim_open_cm = 25.0;
        double foe_aim_pull_undo = 0.0; // share of the game's pull toward your blade undone (1 = all: halved his cuts in tests)
        double pose_vr_stance_deg = 30.0;
        // Round 7 (2026-12-10): flat's stance is the attack button held with the aim centred, i.e. the weapon held still
        // out in front, wherever its point is; the blade-at-his-chest rule above gave 4% of a VR guard vs flat's 100%.
        // So the stance is also on while a held weapon is up in a guard: hand in front of you and above your hips, the
        // blade not hanging down, the hand (relative to you) slower than pose_vr_stance_still_cms (flat: a swing moves
        // the aim off centre and drops it). Part of pose_vr_stance.
        double pose_vr_stance_still_cms = 150.0;
        // The foe's AI reads where you look from your control rotation (AI's event graph Target Look Dot): in flat that is
        // your view; in VR it is your body, which trails your head by up to pose_turn_dead_zone_deg (60), so a foe you
        // look at read you as looking away (|dot| < 0.9: never Threatened; < 0.5: he attacks your flank).
        // 1 = each foe's Target Look Dot is worked out from your head's facing instead, as flat's from its view.
        // 1 = a blade held still in a guard (the stance above) no longer counts as a blade in his space (pose_vr_blade_space_cm):
        // the game's own Being Threatened answers it; a moving blade in his space still does.
        bool pose_vr_blade_space_guard_off = true;
        // Foes parry your real blade (Matthew 2026-12-07 23:17Z): the game's own parry cue (Send Threat Location R,
        // switched off in the shipped game) sent to a foe when a held blade within pose_vr_parry_cm of his chest moves
        // at him at >= pose_vr_parry_cms, at where the blade is heading.
        bool pose_vr_parry = true;
        double pose_vr_parry_cm = 150.0;
        double pose_vr_parry_cms = 100.0;
        // A held blade (still or moving) whose nearest point is within this of a foe's body line (pelvis to head) keeps
        // his Threat Level at 0.5 there to 1 at 20 cm, so the game's own back-off and guard run on it. 0 = off.
        double pose_vr_blade_space_cm = 50.0;
        // 1 = while your blade is in his space he defends as his own defend mode does: his aim goes to the guard toward
        // it (Threat Direction, clamped 45) instead of his swing (Matthew's choice 2026-12-08).
        bool pose_vr_blade_defend = true;
        // A blade held in his space leaves a foe in attack mode to his own tick (the game strikes first at a blade within
        // 50-100 cm of his chest); the guard takeover then only acts outside attack mode. 0 = the Dec 8 takeover always.
        bool pose_vr_blade_defend_attack_free = true;
        // Your point coming at a foe (aimed at his body line, its tip closing; a thrust or the point walked in) is always
        // answered by a foe on his feet: beat it aside (his aim sweeps across your blade over foe_point_beat_s, slower the
        // lower his skill, then he strikes), step off its line (he sprints foe_point_side_cm sideways, away from the point,
        // within foe_point_side_s, then the game's circle strafe), bob and weave. One answer below foe_point_two_skill (his Weapon Skill), two from it, all three from
        // foe_point_three_skill. 0 = off: the slip/lean/parry rolls as for any blow (Matthew 2026-12-12).
        bool foe_point_answers = true;
        double foe_point_two_skill = 0.4;
        double foe_point_three_skill = 0.75;
        // A point held aimed at him with its tip this near his body line is answered too, closing or not (0 = only a closing point).
        double foe_point_reach_cm = 120.0;
        double foe_point_beat_s = 0.3;
        double foe_point_side_s = 0.8;
        // How far his sidestep off your point's line goes (cm, sprinted, away from the side the point is on); 0 = only the
        // game's circle strafe, which in a close fight moves him ~5 cm in 0.8 s (Dec 13 playtest: no sidestep seen).
        double foe_point_side_cm = 80.0;
        // His MaxAcceleration (cm/s2) while he steps off a blade's line; the game gives Willies 200, too little to turn a walk
        // into a sideways step before the blade lands (rig Dec 14: 1-16 cm in the first 0.3 s). 0 = the game's own.
        double foe_side_accel = 1500.0;
        // His ragdoll is what you see and what your blade meets, and the game moves it only by chasing his capsule: the capsule is
        // leashed to within Capsule Max Dislocation of his pelvis, recomputed every tick as 0.1 x his capsule speed (10 cm standing,
        // ~16 cm at his 156-168 cm/s armoured sidestep), so the capsule's sprint drags the body only as fast as the physics handles
        // and his legs carry it (Dec 21 test: capsule speed 150-180 cm/s toward the spot while body and capsule moved 0-46 of
        // 80 cm in 0.8 s, least when he was out of stamina or braced on his guard). For the step (and the back-step) his whole
        // body is driven along it at foe_side_body_speed (cm/s, slowing near the spot), at most foe_side_body_accel (cm/s2), so it
        // covers the step; 0 = off (the game's own walk only).
        double foe_side_body_speed = 250.0;
        double foe_side_body_accel = 3000.0;
        // How often his sidestep's spot is asked of his path following again (s; 0 = every tick, so his own path loop can't take it back).
        double foe_side_reask_s = 0.0;
        // While he beats your point aside his weapon hand is raised (the AI's own Activate R/L Hand), so the sweep moves
        // his weapon; his AI lowers it whenever its own guard conditions lapse (Dec 13: hand down on 81% of beats).
        bool foe_point_beat_hands = true;
        // Every blow that is not your point (a cut, a swing) is answered the same way (Matthew 2026-12-14: "the knights aren't
        // sidestepping, leaning, and blocking / parrying. It seems like they're only doing one of those"): a foe on his feet
        // does as many answers at once as his Weapon Skill gives (1 below foe_point_two_skill, 2 from it, all 3 from
        // foe_point_three_skill) out of parry, step off the blade's line (the same sprint as for your point) and bob and weave
        // (with a parry it is the body lean alone, so his hands stay up). 0 = the Dec 10 single roll: lean + parry, or a slip,
        // or a parry, never a step.
        bool foe_answers_cuts = true;
        // Blade & Sorcery's close-range defence for Willies (Matthew 2026-12-14 02:24Z: "I like A, but we need to make sure that they
        // can still attack. They need to be able to pick whether to sidestep, lean, parry, block, riposte, or just outright attack,
        // all on the fly"). Inside his own reach the game locks a Willie into attack mode (Attack Intent floored at 1); B&S's
        // NPC instead weighs each incoming blow (BrainModuleMelee/Defense, Medium brain):
        // foe_hold_attack 1 = every blow coming at him (cut or thrust) is a choice: he HOLDS (guards it, plus his other answers
        // by skill: step off its line, lean, back-step from a thrust) with chance = danger, else he ATTACKS into it (his swing
        // starts now). Danger = InverseLerp(foe_hold_speed_min, foe_hold_speed_max, the blade's speed at him) x 2 (B&S doubles it
        // for a blow on course; one-hand stance 2.5-6 m/s). For foe_hold_hurt_s after he lost health he never holds (B&S 0.75 s).
        // 0 = the previous rule (every cut answered, never an attack choice).
        bool foe_hold_attack = true;
        double foe_hold_speed_min = 250.0;
        double foe_hold_speed_max = 600.0;
        double foe_hold_hurt_s = 0.75;
        // Back-step from a thrust on course (B&S TryToDodge, backward only): chance per physics step 0.5 at full health to 1 at
        // 60% health lost, rolled every step while the thrust is <= 0.56 s away, so near-certain; here one roll of
        // 1 - (1 - p)^foe_back_step_rolls. He sprints foe_back_step_cm straight away from you (the sidestep's machinery). 0 = off.
        double foe_back_step_cm = 80.0;
        double foe_back_step_rolls = 25.0;
        // A blow of yours that met his weapon or hands and never his body: he counter-attacks with this chance (B&S Medium ~0.85,
        // "riposte from guard"). 0 = only the old parry riposte (Parry Rate >= 0.25 x skill).
        double foe_riposte_block_chance = 0.85;
        // His reach, pelvis to pelvis: his weapon's length (tip to hand) plus this for his arm and both bodies (cm).
        double foe_reach_body_cm = 80.0;
        // 1 = a riposte decided while you are out of his reach (his step off your line often carries him out of it, Dec 21) waits:
        // he closes in, his body driven at you as for his step, and strikes once in reach; dropped after foe_riposte_close_s.
        // 0 = his swing starts at once wherever you are.
        bool foe_riposte_reach = true;
        double foe_riposte_close_s = 2.0;
        // 1 = foes press you (Matthew 2026-12-22): within his reach and not already attacking or stepping, he strikes first once you
        // have not swung at him for foe_press_idle_s x (1.5 - his Weapon Skill), or after foe_press_open_s when your weapon hand is
        // low (below your pelvis + foe_press_low_cm); at most one attack start every foe_press_gap_s. When his swing ends with you
        // still in reach he chains another with chance skill x foe_press_combo. 0 = only the game's own attack timing.
        bool foe_press = true;
        double foe_press_idle_s = 1.2;
        double foe_press_open_s = 0.35;
        double foe_press_low_cm = 10.0;
        double foe_press_gap_s = 1.2;
        double foe_press_combo = 0.5;
        // His own swing meets your weapon while he strikes (B&S Medium, first block): recoil (his attack dropped and he guards for
        // foe_recoil_s) / abort (attack dropped) / else chain straight into a new swing. 0/0 = always chain.
        double foe_blocked_recoil = 0.15;
        double foe_blocked_abort = 0.12;
        double foe_recoil_s = 0.6;
        // A tip pointed at a foe (within pose_vr_stance_deg) within this of his body line counts as a blade in his space
        // (a thrust ready to go); 0 = off.
        // Foe defence beyond flat (Matthew 2026-12-10 13:48Z chose "Both": parry + riposte, and slip up close).
        // Each blow (an immediate parry cue after >= 0.4 s without one) gets one roll per foe. A high blow (above his
        // chest) first rolls a slip: his weapon skill x pose_vr_slip_chance -> the game's own bob and weave (AI Dodge
        // Bob + pawn BobnWeave) for pose_vr_slip_s, which the game only allows beyond your weapon's reach and never
        // while he attacks. Otherwise it rolls a parry: skill x pose_vr_parry_chance -> his aim is put on the parry
        // point after his AI tick until the blow passes (the game's Parry Rate then grows by its own rule), his
        // half-built swing is dropped. A parry that reached Parry Rate >= 0.25 rolls a riposte: skill x
        // pose_vr_riposte_chance -> his attack countdown is filled (Change Attack Rate 1), so the game starts his
        // swing at once. 0 = off for each chance.
        double pose_vr_slip_chance = 0.6;
        // A high blow can instead be leaned from AND parried (Matthew 2026-12-10 13:52Z): only his pawn's BobnWeave (the
        // body lean) is set, not the AI's Dodge Bob (which drops his hands), with the parry aim as above. Rolled first.
        double pose_vr_lean_parry_chance = 0.6; // Yard round 3 at full fps: lean median 18 cm vs 7 without (head over pelvis)
        double pose_vr_slip_s = 0.6;
        double pose_vr_parry_chance = 1.0;
        // How fast a parrying foe's aim moves onto the parry point (aim units a second; flat caps the player aim at 175/s, his own rate not measured); 0 = his own.
        double pose_vr_parry_aim_rate = 600.0;
        double pose_vr_riposte_chance = 1.0;
        // Hurt or winded foes back off, recover and come back (Matthew 2026-12-11; beyond vanilla). 0 = the game as shipped.
        // Each trigger: 0 = off. See ai_back_off_before_tick.
        bool foe_back_off = true;
        double foe_back_off_stamina = 20.0;       // his stamina (0-100) under this: winded
        double foe_back_off_hit_health = 10.0;    // a blow that takes this much health within foe_back_off_hit_s
        double foe_back_off_hit_s = 1.0;
        double foe_back_off_health = 40.0;        // his health (0-100) under this: badly hurt
        double foe_back_off_consciousness = 30.0; // his consciousness (0-100) under this: dazed
        double foe_back_off_resume_stamina = 90.0; // comes back once stamina is back to this ...
        double foe_back_off_min_s = 3.0;          // ... and at least this long has passed
        double foe_back_off_max_s = 12.0;         // comes back after this long whatever
        double foe_back_off_cooldown_s = 8.0;     // then not again for this long
        double pose_stamina_force_cap_n = 250.0;  // playtest 2026-11-21: clean holds p90 60 N, real swings 36-216 N, snags up to 1019 N
        double pose_stamina_torque_cap_nm = 30.0; // clean holds p90 26.5 N m, swings 8-32, snags up to 290
        // Falchion blade B (65, 70 and 80 cm): the game left the "can go in" tag off its point, so it could never stab. 1 = a
        // weapon in his hand gets the missing tag; the game still judges each thrust. 0 = as the game ships it.
        bool weapon_fix_blade_point = true;
        // Every other hit of a held weapon on a person gets his arm's mass behind it (kg, times his
        // strength), at the speed the struck point closes on the surface (from hit_assist_min_cms).
        bool hit_assist = true;
        double hit_arm_mass_kg = 3.0;
        double hit_assist_min_cms = 150.0;
        // 0 = fists get no assist: the game's own 0.01 kg fist ball (impulse ~21, under its consciousness gate of 50) as in flat,
        // knockouts from the arm's body contact (player_body_contact_arm, the game's limb rule, clamp 1500). Matthew 2026-12-09
        // 13:37Z: "for punching, nerf it and bring it back down to flat screen values" (the assist made 1100-1930 per punch,
        // 60-70 consciousness, one or two punches to a knockout). 1 = the Dec 9 06:3xZ assist.
        bool hit_assist_fists = false;
        // Reverse grip flip (S&S): a tap (shorter than grip_flip_tap_s) of the holding hand's B / Y
        // turns a one-handed weapon end for end at the same spot on its handle, gliding over grip_flip_s.
        bool grip_flip = true;
        bool grip_flip_short_only = true; // only daggers, short swords and one-handed swords flip (Matthew 2026-11-21)
        // A blade stuck in someone comes out when your hand is more than stab_yank_cm back out along the wound past the
        // blade's grip, or when his body at the stuck point has been moved more than stab_yank_cm (not deeper) while your
        // hand pulls, for stab_yank_s (0 = never). Matthew 2026-12-10: pulling out must never drag the body. Dec 13: a hand
        // that is only off to the side or still deeper than the blade does not pull it out (stabs bounced out after 0.1 s).
        double stab_yank_cm = 10.0;
        double stab_yank_s = 0.0;
        double grip_flip_open_hand = 1.0; // Matthew 2026-12-07: the hand opens as the flip starts, closed by its end (0 = off, 1 = fully open mid-turn)
        double grip_flip_s = 0.4; // Matthew 2026-11-21: 0.3 flipped too fast, 25% slower
        double grip_flip_tap_s = 0.4;
        // The flip is his fingers turning the item in an opening hand, not his arm (Dec 13 evening playtest markers 5-6: a flip whose
        // blade met a foe was driven at the arm's full turn cap, 54-72 N m, 100 deg behind for 0.3 s; the hand joint's load was charged
        // as stamina, 95 -> 19 in 0.3 s, and the grip clubbed the foe). On: while the flip runs its turn may use only what spinning the
        // item over grip_flip_s takes in free air x grip_flip_turn_margin, plus its weight about the grip (never under
        // grip_flip_turn_floor of the arm's cap); the flip lasts until the item is within grip_flip_done_deg of the new grip, or
        // gives up grip_flip_give_up_s after its time and closes the hand on whichever grip (old or new) the item is nearer.
        bool grip_flip_finger_turn = true;
        double grip_flip_turn_margin = 3.0;
        double grip_flip_turn_floor = 0.15;
        double grip_flip_done_deg = 30.0;
        double grip_flip_give_up_s = 1.0;
        // A worn helmet's collision is not part of his body mesh: the game welds it onto CM_Helmet, which
        // pose_hold_ignore_body doesn't cover. On: the held weapon ignores that too (his own only).
        bool pose_hold_ignore_own_helmet = true;
        bool hold_blocker_log = false; // test: name what a held weapon hits, and what is along it while it is held off
        bool pose_hold_ignore_body = true;   // the held weapon never collides with his own body (B&S)
        // B&S Player Self Collision (Item.RefreshCollision; Ragdoll.IgnoreCollision skips the parts named): ON (1,
        // Matthew's choice) = the held item ignores only the holding arm(s) and hand(s) and collides with his torso, head, legs and free
        // arm; OFF (0, B&S's own default) = it ignores his whole body but the feet and the free hand. With 1, a two-handed polearm pushed
        // into his own body rests on it, as in B&S (PC run 2026-11-24 bshold-t2blk: pulled 40-58 cm off both hands against calf/spine).
        bool pose_hold_self_collision = true;
        // 1: the mod's collision-only joints (held item vs his arm, capsule, armour) are made at the item's centre of mass, not
        // at his root. Chaos's inertia conditioning counts every joint point on a body, and at his root they made a held weapon
        // turn as if 7-11x heavier across its handle (Dec 14 probe), so the hold drive was 5-10x stronger than set. The joint's
        // other end goes on that body's own centre of mass too (his bone, a foe's piece), so the pair adds nothing to either
        // body's inertia; both are one fix and share this key. 0 = old (both ends at his root).
        bool pose_free_joint_at_com = true;
        // 1: the hold's drives are converted with the held item's inertia as the physics solver has it (its particle's
        // conditioned inverse inertia, read each 0.5 s), not the mod's estimate (largest principal value taken as across: 2-4x
        // the real cross inertia on these weapons). Falls back to the estimate when it can't be read. 0 = the estimate.
        bool pose_hold_solver_inertia = true;
        // While held, his visible hand sits on the weapon (1): when the weapon is stopped by something,
        // the hand stays on it instead of going on with your controller. It eases from following the
        // controller to sitting on the weapon as the weapon falls 1 to pose_hold_blocked_from_cm behind.
        bool pose_hold_hand_on_weapon = true;
        // The elbow is chosen for his drawn hand (on a stopped weapon: the weapon's turn), as B&S's IK does.
        bool pose_arm_solve_drawn_hand = true;
        double pose_hold_blocked_from_cm = 3.0;
        // B&S (bs_hold_measured.md section 5): while a hand holds something, his drawn hand always rides
        // the item at its grip (where the item will be after this frame's physics), never your controller;
        // the hold's springs pull the item toward the controller. So the item never slips, sits to the
        // side of the hand or jitters in it (Matthew 2026-11-19). 0 = the hand follows the controller
        // and only goes onto a stopped weapon (pose_hold_blocked_from_cm).
        bool pose_hold_hand_follows = true;
        // How the drawn hand predicts where the item will be after this frame's physics: 1 = from how it
        // actually moved last frame (at most pose_hold_follow_predict_max_cm ahead), 2 = from the
        // physics velocity (jumped when the item was blocked), 0 = none (a frame behind the item).
        int pose_hold_hand_follows_predict = 1;
        double pose_hold_follow_predict_max_cm = 12.0;
        double pose_hold_follow_predict_smooth_s = 0.03; // smoothing of that measured velocity (0 = none)
        // THE HOLD (2026-11-24, design doc "B&S hold port"): Blade & Sorcery's model, whole, with no settings of its own.
        // Each holding hand has one engine joint (a hidden kinematic body on your controller, a Chaos joint to the item at
        // the point held, all motions free, drives only) with B&S's drive values: one hand 5000 N/m, 100 N s/m, 3000 N and
        // turn 1000 x handle mult, 50, 250 N m; two hands 10000 / 100-150 / 6000 N each, the B&S dominant hand turns
        // (2200, 90, 500 N m; x0.1 when the grips face opposite ways on one handle). His strength, stamina and injury
        // scale it as B&S's jointForceMultiplier. Slide: spring 0 along the handle, damper 300 .. 20 N s/m by trigger.
        // B&S's stuck rule: touching something with the grip past his arm's length from the shoulder = let go at once.
        // pose_hold_joint: loose objects (cups, rocks) also go on a joint (pose_grab_joint); the hold itself always does.
        bool pose_hold_joint = true;
        bool pose_hold_free_hand_collides = false; // 2026-12-07 off: playtest 2026-12-06 mark 3, the parked free hand kicked a one-hand-held two-handed sword every ~0.14 s through both rest stops (pctest park_ls_m20: 562 deg/s solid, 0.15 off). Was (Matthew 2026-11-24 04:12Z chose solid, like B&S, with the rest stop pose_hand_held_weapon_stop_cm: parked axe 34 deg/s, 244-481 without the stop)
        // With the free hand solid (above): its forearm and upper arm too (1, B&S Player Self Collision), or only the hand (0).
        bool pose_hold_free_arm_collides = true;
        // B&S: a hand that lets go of a weapon the other hand still holds passes through it for at least this long (s) and until its grip
        // point is this far (cm) from it (0.25 s, 0.13 m). 0 = solid again at once.
        double pose_hold_release_ignore_s = 0.25;
        double pose_hold_release_clear_cm = 13.0;
        // Two hands as Blade & Sorcery holds them (bs_hold_measured.md section 3; Matthew 2026-11-23 19:02Z: "It needs to copy blade and
        // sorcery"): the main hand pulls and turns, the second hand only pulls, each a stiff spring; no shared pose. Not the crossbow.
        bool pose_two_hand_bs = true;
        double pose_two_hand_auto_slide_cm = 0.0; // (off: Matthew 2026-11-24 00:08Z "do it just like Blade and Sorcery", trigger-only slide) B&S two hands on a haft: a hand this far from its spot along the shaft follows your hand without the trigger (0 = off)
        // The held weapon never collides with the hand holding it (as with the forearm).
        bool pose_hold_ignore_hand = true;
        // Keeps the game's off-hand search ("R/L Offhand Searching Grip") off for a hand with no
        // weapon of its own; its re-seat shoved longswords about once a second, and at a spawn it drained the stamina.
        bool pose_hold_block_offhand_search = true;
        // The slide: hold the trigger while holding a weapon and that hand slides along it, within its
        // grip zone (stops half a hand inside the guard and the pommel end). Rate (1/s) at a light and
        // a full trigger squeeze.
        bool pose_slide = true;
        double pose_slide_hand_half_cm = 4.5;
        // The zone is measured from the weapon's real parts: walking along its axis from the grip, it
        // ends where the weapon ends or gets wider (radius) than a hand slides past (a guard, a
        // polearm's hook or head, a wide pommel). 0 = the game's lengths and its Head module only.
        bool pose_slide_zone_measured = true;
        double pose_slide_wide_cm = 4.0;
        // When his arm can't reach where your hand is (more than grab_controller_gap_cm short: reaching to the
        // floor), a squeeze looks for items at your controller, and what it touches is pulled into his hand.
        bool pose_grab_from_controller = true;
        double pose_grab_controller_gap_cm = 4.0;
        double pose_grab_controller_max_cm = 60.0; // not from farther than this (a jump, a teleport)
        // A belt scabbard is a handle (B&S): taken only within pose_grab_handle_cm of its length, lined up
        // with the hand's grip line, the trigger slides the hand along it. 0 = held where touched, as before.
        bool pose_scabbard_handle = true;
        // B&S: a weapon or tool is taken only by a handle (its grip, any haft stretch, a sword's blade), not
        // anywhere the hand touched it (shields and bottles still are). 0 = anywhere, as before.
        bool pose_grab_weapon_handles_only = true;
        // The hold's force and torque caps x his arm mass against a default creator body's (height and
        // weight/muscle; 0.78 smallest .. 1.27 biggest), as flat Half Sword's weapon-to-arm mass ratio.
        bool pose_body_size_strength = true;
        // 1 = the held item follows the hand as flat Half Sword's arm moves it (Matthew 2026-11-28, "Flat Half Sword's arm,
        // whole"): each hand joint gets the drive the game's physical animation puts on his arm (1500 x tonus x
        // StrengthMultiplier per unit of the arm's own mass, from tonus, stamina and Muscle Rate through Mass Scale), shared
        // with the item, and the hand's stamina burn is the game's own formula on that joint's force. 0 = the B&S hold.
        bool pose_hold_flat_arm = true;
        // Tuning on the flat arm's drive (Matthew 2026-11-28 3:32-3:44 PM: max Willie far too weak, "one-handed weapons should move
        // 1-to-1 with his hands" for max height and weight; "maybe instead of completely reconstructing ... just tune the values"):
        // the whole drive (wrist turn, pull, their caps and damping) times this gain, from pose_hold_flat_gain_small for the smallest
        // body (hold size x0.58) to pose_hold_flat_gain_big for the biggest (x1.75), evenly on a log scale between. 1 / 1 = flat's own.
        double pose_hold_flat_gain_small = 3.0;
        double pose_hold_flat_gain_big = 30.0;
        // The damping's own gain by size, the same way (smallest .. biggest, log scale between); -1 = the stiffness gain above
        // (as before). Lets a lower stiffness gain (more lag and trail) keep a clean stop: damping by the stiffness gain alone
        // made a weapon bouncier the more it trailed (damping ratio ~ sqrt(gain); Matthew 2026-12-10 chose "give stopping its
        // own value").
        double pose_hold_flat_damp_small = -1.0;
        double pose_hold_flat_damp_big = -1.0;
        // Blade on blade (Matthew 2026-12-09, "Flat's spring during contact"): while a held weapon touches another Willie or a weapon
        // in another Willie's hands, the gain above is off for it (flat Half Sword's own arm spring), so the game's physics decides who
        // pushes whose blade. Kept off _hold_s after the last touch, then eased back over _ease_s. 0 = the gain always (before).
        bool pose_contact_flat = true;
        double pose_contact_hold_s = 0.15;
        double pose_contact_ease_s = 0.3;
        double pose_hold_stretch_max_cm = 40.0; // most a held item can be pushed off his hand (flat: his arm's joints stop it); 0 = no limit (before)
        double pose_contact_gain = 4.0; // the gain during contact: 4 matched flat Half Sword's measured give (blade-push round 3: median x1.10 of flat; 1 gave x6.6, 2 x2.5)
        // A blade lodged in a foe (the game's Constraint_Weapon_Stuck_BP holds it: its Stuck Constraints Array is not empty): while it is
        // in, his arm drives it with flat Half Sword's own spring (the size gain and the per-kind tuning off, gain pose_stuck_gain), so
        // what his hand feeds the game's per-tick stuck wound is what a flat hand feeds it (Dec 11: 81% of his damage came through
        // that wound; flat's joint force 30-110 per tick against VR 178-282). Eased back over _ease_s once it is out. 0 = before.
        bool pose_stuck_flat = true;
        double pose_stuck_gain = 1.0;
        double pose_stuck_ease_s = 0.3;
        // Once the game lets a lodged blade go, the hold's stretch stop (pose_hold_stretch_max_cm) comes back at once, starting where
        // the item is and closing in at this many cm/s (Dec 13 evening doors: off until back inside, the freed sword hung 1-2 m out
        // and hammered the door). 0 = before (off until the item is back inside it).
        double pose_stuck_rearm_cm_s = 300.0;
        // A blade lodged in no body (door lock/handle, floor, wall) keeps the hold's stretch stop on (there is no wound to feed; with it off
        // the game's world-pinned joint threw the sword 1-2 m in one step, Dec 13 evening). 0 = off for any lodge (before).
        bool pose_stuck_world_stop = true;
        // A heavy weapon is hard to turn (flat_item_weight): its share of the arm + weapon swing against the arming sword's, w;
        // past _from his turn strength is (w / from) ^ _power, at least _floor. Tuned on his own 12-06 swings: a medium Willie's
        // knight swords (w 0.84-0.98) keep x0.9-1, a 2.8 kg short sword or 100 cm longsword (0.65) x0.35, the 3.75 kg 110 cm
        // greatsword (0.32) the floor one-handed. Two hands more than _two_cm apart (a polearm): no cut. The floor: at x0.05 a
        // polehammer held in one hand sagged out of the second hand's reach (tests 2026-12-07); x0.2 let it take it. _power 0 = off.
        double pose_hold_flat_weight_max_power = 3.7;
        double pose_hold_flat_weight_max_from = 0.86;
        double pose_hold_flat_weight_max_floor = 0.2;
        double pose_hold_flat_weight_max_floor_power = 0.0; // floor x (swing share)^this: heavier weapons get a lower floor (0 = one floor)
        double pose_hold_flat_weight_two_cm = 25.0;
        bool pose_hold_flat_weight_one_handers = false; // 1 = the heavy-weapon cut on the game's one-handed weapons too (0: two-handers held in one hand only; Matthew 2026-12-07 axe)
        // 1 = one hand's whole turn first carries the weapon's weight about where that hand grips it (m g x its centre's sideways
        // distance), the heavy-weapon cut only on the rest: holding it at its balance point leaves the most to swing it with
        // (Matthew 2026-12-07). 0 = the cut on the whole turn wherever he holds it (before).
        bool pose_hold_flat_weight_at_grip = true;
        double pose_two_hand_far_strength = 1.1;        // x both arms' drive on a hafted weapon held with the hands far apart (Matthew 2026-12-07: pole arms "about 10% easier")
        double pose_hold_flat_weight_ref_kg = 1.56;  // the arming sword (Blade_F_60): mass,
        double pose_hold_flat_weight_ref_I = 471.0;  // its inertia about its centre (kg cm^2, crosswise),
        double pose_hold_flat_weight_ref_com = 11.4; // its centre of mass from the grip (cm)
        // Per weapon kind (the game's own 7: sword 1H/2H, mace 1H/2H, axe-hammer 1H/2H, polearm; Matthew 2026-12-10 "Can we do
        // per weapon type tweaking?"). Lag and trail are separate (Matthew 2026-12-11): lag x the arm's PULL stiffness (how far his
        // hand, drawn on the grip, falls behind your controller), trail x the hand's TURN stiffness (how far the weapon's angle,
        // and so its head or tip, falls behind your controller's), stop x the turn's damping (overshoot), turn x the turn's
        // strength cap (<= 1). [kind][value]: one hand lag_small, lag_big, stop_small, stop_big, turn_small, turn_big; two hands
        // lag_two_small, lag_two_big, stop_two_small, stop_two_big (by his size like pose_hold_flat_gain_*); then lag_med, stop_med,
        // turn_med, lag_two_med, stop_two_med; then trail_small, trail_big, trail_two_small, trail_two_big, trail_med,
        // trail_two_med; then turn_two_small, turn_two_big, turn_two_med (Dec 13: the weapon ladder showed the turn's strength cap,
        // not its stiffness, sets the trail of every medium/giga two-handed mace and axe, 98-100% of the swing, and two hands had
        // no turn key, so no two-handed trail note could reach them). 1 = as before (-1 on a _med = not set). Kinds 1..8 (8 = dagger: knives, daggers, Bauernwehr), 0 unused. (lag + trail replace the old stiff, which
        // scaled both at once: lag = trail = the old stiff value is exactly the old hold.)
        bool pose_kind_tuning = true;
        double pose_kind[9][24] = {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, 1, 1, 1, 1, -1, -1, 1, 1, -1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, 1, 1, 1, 1, -1, -1, 1, 1, -1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, 1, 1, 1, 1, -1, -1, 1, 1, -1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, 1, 1, 1, 1, -1, -1, 1, 1, -1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, 1, 1, 1, 1, -1, -1, 1, 1, -1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, 1, 1, 1, 1, -1, -1, 1, 1, -1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, 1, 1, 1, 1, -1, -1, 1, 1, -1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, 1, 1, 1, 1, -1, -1, 1, 1, -1}, {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1, -1, -1, -1, -1, 1, 1, 1, 1, -1, -1, 1, 1, -1}};
        // Where a medium Willie sits on that size line (0 smallest .. 1 biggest; his log: 0.46). The _med values (-1 = not set:
        // in between small and big as before) pin the value there, so min, medium and giga can each be set on their own.
        double pose_kind_med_at = 0.46;
        // Swing speed cap per weapon kind (Matthew 2026-12-11 "Add speed cap per weapon kind"): x on the swing cap (pose_swing_cap)
        // for that kind, grip speed and turn speed alike. [kind][value]: cap_small, cap_big, cap_two_small, cap_two_big (by his size
        // like pose_kind_*), cap_med, cap_two_med (-1 = not set). 1 = as before; under 1 = that kind tops out slower.
        // The giga Willie (Muscle Rate >= pose_swing_cap_free_from_mr) stays uncapped, so these never touch him.
        double pose_kind_cap[9][6] = {{1, 1, 1, 1, -1, -1}, {1, 1, 1, 1, -1, -1}, {1, 1, 1, 1, -1, -1}, {1, 1, 1, 1, -1, -1},
                                      {1, 1, 1, 1, -1, -1}, {1, 1, 1, 1, -1, -1}, {1, 1, 1, 1, -1, -1}, {1, 1, 1, 1, -1, -1},
                                      {1, 1, 1, 1, -1, -1}};
        // Thin bits on a haft the hand slides over: a wide stretch no longer than ring_max_len_cm along the
        // haft and reaching no more than ring_max_width_cm from its axis, or a gap between parts no longer
        // than gap_max_cm, with narrow haft past it (ring_max_len_cm 0 = every wide bit stops the hand).
        // rondel_stops: a Guard part on a haft (a pollaxe's rondel) stops the hand. butt_is_haft: below the
        // grip, parts that carry on toward the game's own bottom length (a pollaxe's butt) count as haft.
        double pose_slide_ring_max_len_cm = 2.5; // measured: war staff lug 2 cm; rondel and sword guards 6 cm
        double pose_slide_ring_max_width_cm = 10.5; // war staff lug 10 cm; sword guards 11-12 cm
        double pose_slide_gap_max_cm = 4.0;
        bool pose_slide_rondel_stops = true;
        bool pose_slide_butt_is_haft = true;
        // A one-handed sword (its grip module's game grip type, "Grip R Hand Default", is not one of the
        // game's two-hand types 10-16) is held at one fixed spot on its grip, the game's own grip point:
        // no trigger slide along the grip (Matthew 2026-11-20). Hand-and-a-half and two-handed swords, and
        // every non-sword, keep the slide. The blade (half-swording) is unchanged.
        bool pose_slide_fixed_1h_sword = true;
        bool pose_grip_two_hand_swords_slide = true; // Matthew 2026-11-23: all longswords, greatswords and hand-and-a-half swords slide
        // The lower zone sits just above the pommel (Matthew 2026-11-22: "you grab just above the pommel"): the
        // pommel's top is this far above its origin (measured 4.7 on a Grip_15 pommel, 8 cm long).
        double pose_grip_pommel_top_cm = 0.0; // the pommel's origin IS its top face (meshes run 5.7-7.6 cm down from it); 4.7 kept hands 4.7 cm too high
        // Daggers (no grip module, dagger or rondel icon): one fixed grip zone, no slide.
        bool pose_grip_dagger_fixed = true;
        bool pose_grip_fist_blade = true;          // a blade out of the fist (push dagger) is held like a fist round a bar, blade the knuckles' way
        double pose_grip_fist_blade_min_cm = 8.0;  // its tip at least this far to the side of the grip line (and more to the side than along it)
        double pose_slide_rate_min = 3.0;
        double pose_slide_rate_max = 40.0;
        double pose_slide_max_cm_s = 250.0; // fastest the hand runs along a weapon
        // The grab button: squeeze a grip near a loose weapon to pick it up; let go of the grip to
        // drop what that hand holds (pose_grab_release_drops).
        bool pose_grab_button = true;
        double pose_grab_radius_cm = 18.0;
        // The handle system (B&S-style grab rebuild): a hand takes only what it touches (its palm
        // within pose_grab_touch_cm of the item's real collision), on the nearest handle within
        // pose_grab_handle_cm (lined up with the hand's grip line), else where it touched. Both hands
        // work the same: the other hand's weapon is taken the same way. Sliding along a handle keeps
        // B&S's slide (spring 0 along the handle, damper 300 .. 20 N s/m by trigger). 0 = the old grab (radius, game grips, zones).
        bool pose_grab_handles = true;
        double pose_grab_touch_cm = 10.0; // B&S fight session: ~6 cm typical, up to 25 cm from the handle surface (bs_full_measured.md)
        double pose_grab_handle_cm = 10.0;
        // Draw: the scabbard seat's SetConstraintReferencePosition call with parameter names that match the
        // engine (the old names may write nothing). Off by default: draws feel as they do now.
        bool draw_seat_ref_fix = false;
        // A grab leaves the item where it was and the hold pulls it into the hand over this long (B&S);
        // also a hand-over. 0 = put it in the hand at once.
        double pose_grab_settle_s = 0.08;
        bool pose_grab_joint = true; // loose objects (cups, rocks) held on a joint like weapons (with pose_hold_joint)
        double pose_grab_joint_hz = 12.0; // that joint's spring frequency
        // Shields: every measured strap and handle is a grab point; anywhere else (the rim, an edge)
        // the hand holds it where it touched (pose_shield_free_grip; 0 = always the game's grip).
        bool pose_shield_free_grip = true;
        // Weapons: taken farther than pose_weapon_free_cm from their grip, held where the hand closed
        // (pose_weapon_free_grip; 0 = snapped onto the grip, the game's way).
        bool pose_weapon_free_grip = true;
        double pose_weapon_free_cm = 6.0;
        // How near a strap or handle the hand must close to take the shield by it (cm).
        double pose_shield_point_cm = 8.0;
        // A strap shield the game puts on the forearm (the round's own, or taken by its forearm strap)
        // is held in the hand instead, by the fitting nearest the hand (Matthew 2026-11-19: "In the
        // hand, like ones you pick up"). Fittings held in the hand are turned so the strap or handle
        // runs along the hand's grip line, and that hand's fingers take this grip type (2 = the
        // game's sword grip, curled; -1 = leave the game's).
        bool pose_shield_in_hand = true;
        double pose_shield_hand_grip_type = 2.0;
        // Shield straps and handles are fixed grips (Matthew 2026-11-20: "the grips, they should be
        // fixed... I shouldn't be able to slide up and down"): the hand always holds one at its middle,
        // at whatever angle round it the hand came in, and the trigger never slides it. 0 = slide.
        bool pose_shield_fixed_grip = true;
        // Away from its straps and handles a shield is taken only by its rim (the hand within
        // pose_shield_rim_cm of an outer edge), never by the flat front or back (Matthew 2026-11-20:
        // "I can also grab the shields anywhere... the flat front... I shouldn't be able to").
        // pose_shield_grab_rim 0 = straps and handles only; pose_shield_grab_face 1 = anywhere, as before.
        bool pose_shield_grab_rim = true;
        double pose_shield_rim_cm = 4.0;
        bool pose_shield_grab_face = false;
        // Pavises start locked to the forearm like a real pavise (Matthew 2026-11-20): the game's own
        // forearm strap grip is kept (not moved into the hand) where the game has one for that hand
        // (light pavise both hands, heavy pavise left hand). Overrides pose_shield_in_hand for pavises.
        bool pose_pavise_forearm = true;
        // A pavise the game puts in a hand by itself (spawn loadout), with that grip open, is strapped on that forearm at once.
        bool pose_pavise_spawn_on_forearm = true;
        // Pavises by their rear strap (Matthew 2026-11-22), instead of pose_pavise_forearm: off the back
        // only with the hand across from the strap and held by it, passed by it, mounted on the other
        // forearm when let go within pose_pavise_mount_cm of that forearm's back (that hand stays free),
        // taken off and hung back by it.
        bool pose_pavise_strap = true;
        double pose_pavise_mount_cm = 15.0;
        // The mounted arm's own hand closing (nothing else in reach) (Matthew 2026-11-23): 1 closes the fist on
        // the shield's handle nearest the palm (within pose_mount_handle_cm), the shield staying strapped on the
        // forearm (his 17:06 playtest: it must stay strapped until the other hand takes its back strap); 3 takes
        // that handle into the hand, as any handle is held, the strap's joint gone until the hand opens; 2 the
        // game's own forearm grip; 0 only closes the hand on the strap. Opening it leaves the shield mounted.
        int pose_mount_fist_grip = 1;
        double pose_mount_handle_cm = 8.0;
        // The mounted arm's hand on a handle of its own strapped shield: forearm, hand and shield are one piece (Matthew
        // 2026-12-07: "it needs to lock my forearm and my hand and the shield all together"). The wrist's bend is kept as it
        // was at the grip, its twist goes into the forearm; eased in and out over pose_mount_wrist_lock_s. 0 = wrist free.
        bool pose_mount_wrist_lock = true;
        double pose_mount_wrist_lock_s = 0.15;
        // ...and its fist turned onto the handle's line (the least turn) as the wrist locks, the shield sliding to keep the
        // handle in the palm: a fist on a handle as the flat game's grip pose and B&S put it (Dec 10 playtest: locked as it
        // was, the bar crossed the fist 62-65 deg off its grip line and the fingers bunched on air). 0 = locked as it was.
        bool pose_mount_hand_on_handle = true;
        // A strapped shield sits in one place, hand open or closed: where its handle is in the fist (Matthew 2026-12-26: it moved
        // a couple of inches to the forearm as he gripped and back out as he let go; "that's the position I want it to stay at
        // always"). The hand goes onto the handle, the shield does not move. 0 = the shield slides to the hand and back.
        bool pose_mount_stay = true;
        // A strapped shield is held as flat holds it: LOCKED to his forearm (Set Up Left Hand Weapon: grips 6/7 constrain it to
        // lowerarm, swing/twist locked, linear limited to 0), the lock giving only as far as his arm can push and turn (the arm drive's
        // caps). The drive reaches its push cap this far off the forearm (cm) and its turn cap this far turned (deg), critically
        // damped; touching a foe or his weapon it eases back to the arm's own spring (pose_contact_flat), as a held weapon's gain does.
        // 0 = the arm's own spring alone (x8lhgp: a 3 kg pavise sat 7-21 cm off the forearm in fast swings).
        double pose_mount_locked_cm = 1.0;
        double pose_mount_locked_deg = 2.0;
        // When the shield is pushed off where your forearm puts it (a foe, a wall), his drawn forearm goes with it, as his drawn hand
        // stays on a stopped weapon (hand_on_weapon): flat's shield is locked to his simulated forearm body, so a push moves shield and
        // forearm together and the shield never shows off the forearm. Eases in from 1 cm to pose_hold_blocked_from_cm. 0 = the drawn
        // forearm stays on your controller and the pushed shield shows off it (r6: 15-37 cm in a bash).
        bool pose_mount_arm_rides = true;
        // With pose_visible_post_physics: his visible forearm is drawn where the physics step left the strapped shield (flat draws
        // the forearm the shield is locked to from the physics), so the shield never shows off the forearm. 0 = test switch.
        bool pose_mount_drawn_on_shield = true;
        // With the flat game's order (pose_post_physics 0): the shield's drive aims at the strap socket on this frame's posed
        // skeleton, not on the visible body (drawn after the step, so a frame behind). 0 = test switch (the old aim).
        bool pose_mount_on_skeleton = true;
        // A strapped shield touching a foe or his weapon gives as flat's does (locked to his forearm body): x the hand-held contact
        // spring (pose_contact_gain) for the pull and for the turn. Fitted to rig strap-push (flat vs VR, 3 sizes). 1 = the hand's.
        double pose_mount_contact_pull = 2.0;
        double pose_mount_contact_turn = 2.5;
        // The shield slides along the forearm to put the handle in the palm over about this long (time constant), never
        // in one jump (Matthew 2026-12-07: "it snaps into place. I don't like that"). 0 = in one step.
        double pose_mount_slide_s = 0.08;
        double pose_mount_forward_cm = 16.0; // the mounted arm's hand takes the nearest handle (never a strap) within this of the palm, the shield slid so it sits in the hand (Matthew 12-06)
        // A shield on his forearm goes in his Ignore Pick Up Array, as a held or sheathed weapon does, so the
        // game's head-room trace doesn't hit it and crouch him (Head Hitting Ceiling).
        bool pose_mount_head_ignore = true;
        bool pose_grab_release_drops = true;
        // Squeezing near a loose object or a body (no weapon in reach) grabs it through the game's own grab.
        bool pose_grab_objects = true;
        // Fixed scenery (a fence, a table, a wall: anything that blocks and does not move) can be held:
        // his drawn hand stays put on it with the fingers wrapped round it until you let go or pull your
        // hand pose_grab_ride_max_cm away from it.
        bool pose_grab_world = true;
        // 1 = the ground under his feet is not scenery to grab: a surface below the hand and less than
        // pose_grab_world_floor_cm above his feet (the floor) is skipped, so a grip near the floor takes
        // what lies there or nothing.
        bool pose_grab_world_no_floor = true;
        // 1 = items before scenery: a loose weapon within pose_grab_radius_cm of the hand is taken instead of fixed scenery
        // (a table, wall, shelf), or instead of an empty fist when nothing else is in reach (Matthew 2026-12-09). Inside the
        // touch distance weapons already win; 0 = the old rule (only within pose_grab_touch_cm; past it the table won).
        bool pose_grab_items_first = true;
        double pose_grab_world_floor_cm = 12.0;
        // Two hands on one weapon (B&S rules): squeeze the free hand on a weapon the other hand holds,
        // on its grip or anywhere along its blade (half-swording, Matthew 2026-11-18). Each hand then has
        // its own joint on its own spot (THE HOLD). The blade handle starts pose_two_hand_blade_gap_cm
        // past the guard.
        bool pose_two_hand = true;
        double pose_two_hand_blade_gap_cm = 3.0;
        double pose_two_hand_reach_cm = 6.0; // how far from the zones a squeeze still lands on them
        // Flat's off-hand rules (Willie's event graph) on the second hand: it comes off the weapon at
        // Health <= 5, Consciousness <= 10, or its arm's health < 10 with tonus < 0.25, and can't take it again while any of
        // those hold or Pain >= 7.5 (Pain Shock); a release in Pain Shock also blocks it for MRC(Pain, 0..10 -> 0.5..2) s.
        bool pose_two_hand_flat_rules = true;
        // The second hand's fingers close (its grip type set to the sword grip while it holds). Off:
        // the game then drops the first hand's two-handed grip type (11 -> 2) and with it its two-handed
        // rules (Master Stroke, the two-hand stamina factor, ...; fists_eating.md).
        bool pose_two_hand_curl = false;
        // Finger shapes go only to the animation's copy of each hand's grip type (written right after
        // ABP_Willie's update), never to the pawn's, so the game's two-handed rules and Set Up never see them.
        bool pose_fingers_anim_only = true;
        // Write the body pose inside his animation update (right before it is evaluated) rather than at the
        // start of the engine tick (the drawn hand on a held item showed the previous frame's solve).
        bool pose_in_anim_update = true;
        // His posed skeleton and visible body tick after the physics step (with pose_in_anim_update). 0 = the flat game's
        // order: the skeleton is animated before the step, so the hold drives held items toward this frame's hands.
        bool pose_post_physics = false;
        // With pose_post_physics 0: his visible body ticks after the step and a drawn hand riding a held item is put on the
        // item where the step left it (flat draws its simulated body after the physics too).
        bool pose_visible_post_physics = true;
        bool pose_hold_target_now = true;
        // The capsule's height as his body and the view use it, smoothed over this time (s): walking, the
        // game's capsule hops ~2 cm about once a second. 0 = the capsule's own height.
        double pose_actor_z_smooth_s = 0.08;
        // Height changes up to this (cm) are smoothed (a stair step); bigger ones (a teleport) are taken at once.
        double pose_actor_z_smooth_max_cm = 50.0;
        // The game's swing speed (Aim Swing Speed) fed from the controllers: the faster hand that holds
        // something, lo..hi m/s relative to the body -> 0..75; falls with this time constant.
        bool pose_feed_swing_speed = true;
        // A weapon grabbed by its grip or blade sits at the game's own seat in the hand (the nearest of
        // it, edge turned, blade reversed), its handle through the seat's point (B&S fixed orientations).
        bool pose_grab_seat = true;
        // Throwing (B&S): a weapon let go while the hand moves at least pose_throw_speed m/s is thrown the
        // game's way (its hits count) and its velocity multiplied by pose_throw_multiplier (B&S 2.0).
        bool pose_throw = true;
        // Holster snap (B&S), only for weapons with no scabbard of their own (Matthew
        // 2026-11-19; scabbard weapons keep the physical sheathe): let go of one while your hand is within
        // pose_holster_zone_cm of a free slot of its kind on EITHER hip or the back, with either hand
        // (2026-11-22; nearest wins), moving slower than pose_holster_max_speed m/s (faster is a throw),
        // and the game hangs it there.
        bool pose_holster_snap = true;
        // A drawn weapon dropped, thrown or passed to the other hand leaves its scabbard on the belt (B&S);
        // the game's own release takes it off (Matthew 2026-11-19: "the scabbard despawns").
        bool pose_keep_scabbard_on_drop = true;
        // ---- Crossbow (Matthew 2026-11-22: two grips, pull the string to cock, a bolt into the
        // cradle, trigger fires). The game's own string joint, bolt loading and Event Shoot do the work.
        bool crossbow = true;
        // A free hand closing this near the string's nut (cm) takes the string (when nearer it than a grip).
        // The free hand's trigger pulled this near the string's nut (cm) takes the string (grip takes the
        // fore end; Matthew 2026-11-22).
        double crossbow_string_reach_cm = 10.0;
        // A hand closing this near the quiver at his hip (cm, from its collision) takes a bolt out.
        double crossbow_quiver_reach_cm = 12.0;
        // A held bolt this near the cradle's loaded spot (cm) is loaded (the game's own rule is 10).
        double crossbow_bolt_seat_cm = 10.0;
        // The trigger fires at this pull (0-1) and must come back under crossbow_trigger_release first.
        double crossbow_trigger_fire = 0.75;
        double crossbow_trigger_release = 0.3;
        // The hand on the rear grip (by the trigger) is the one that fires: within this of it (cm).
        double crossbow_trigger_grip_cm = 8.0;
        double pose_holster_zone_cm = 15.0;
        // A pavise goes on the back when its strap (the palm or any of the held strap) is this near where the strap hangs.
        double pose_holster_back_zone_cm = 22.0;
        // A knife or other belt item without a scabbard is held still on the belt (its slide locked; the game leaves it 5 cm).
        bool pose_hang_knife_steady = true;
        // 1 = the zone counts from any part of the item as well as the palm (B&S holders take the item's own
        // collider); 0 = the palm only (playtest 2026-11-23: his palm stayed 19-23 cm off, items dropped).
        bool pose_holster_by_item = true;
        double pose_holster_max_speed = 3.0;
        double pose_throw_speed = 2.0;
        double pose_throw_multiplier = 2.0;
        // Drawing from a scabbard: a squeeze within this distance of a sheathed weapon's grip draws it
        // (pulled out along the scabbard; the game releases it at 85%), eased into the hand over settle_s.
        bool pose_draw = true;
        // 15, not 10: a reach across the body for the left-hip falchion was refused at 14.0 cm (evening playtest 2026-12-07,
        // marker 1, t 409.3); B&S grabs reach up to 25 cm from a handle (bs_full_measured.md).
        double pose_draw_touch_cm = 15.0;
        // A weapon WITHOUT a scabbard (axe, mace, hammer on the belt) or a shield on the back is taken off
        // the body B&S-style (its HolderHips/HolderBack: playerGrabFromHandle false, the holder's touch
        // zone, Interactable.touchRadius 0.1 m): a squeeze within this distance of any part of it takes it,
        // and the hand lands on its nearest handle (Matthew 2026-11-21: "I can't grab weapons off my hip").
        double pose_draw_zone_cm = 10.0;
        bool pose_draw_fit_length = true;
        double pose_draw_fit_margin_cm = -1.0;
        bool pose_holster_free_spot = true;
        double pose_draw_step_cm = 6.0; // the most it moves along the scabbard per tick
        // A drawn blade comes out as far as your hand is from the scabbard's mouth (a belt scabbard swivels toward the
        // drawing hand), not only as far as the hand has gone along the scabbard's line: a cross draw from the far hip
        // swings the hand off that line before the tip is out (playtest 2026-12-08). Sheathing still goes by the line.
        bool pose_draw_swivel = true;
        // With the drawn hand on the weapon during a draw/sheathe too (pose_hold_hand_follows_draw), the
        // game's hand joint no longer pulls the blade along (it follows the hand, which is on the blade),
        // so the hold pulls with this share of its strength instead (test b3: 0.3 alone took 6.5 s).
        bool pose_hold_hand_follows_draw = true;
        bool pose_draw_scabbard_free = false; // the game's loose scabbard pin while drawing (else locked)
        // Sheathing: a held (scabbarded) weapon's tip within mouth_cm of its side's empty belt scabbard
        // mouth, its blade within angle_deg of the scabbard's line, goes in; the game seats it and lets go.
        bool pose_sheathe = true;
        double pose_sheathe_mouth_cm = 10.0;
        double pose_sheathe_angle_deg = 30.0;
        // Sheathing takes two hands (Matthew 2026-11-22): the other hand holds the sword's own scabbard
        // where it hangs; the blade never goes in by itself. 0 = the old one-hand sheathe at any free mouth.
        bool pose_sheathe_two_hand = true;
        bool pose_sheathe_cross = true; // a weapon whose scabbard hangs on the other hip goes back across (the game's cross path)
        // The off hand on a belt scabbard: a squeeze within touch_cm of it takes it; it turns with the hand
        // up to angle_deg on the belt (the game's own loose limit is 30) and stays pinned there; let go and it
        // turns back. follow_s: how fast it catches up with the hand's angle. let_go_cm: the hand pulled this
        // far off it for 0.3 s lets go. block_auto: keep the game's own teleporting off-hand grab from firing.
        bool pose_scabbard_grab = true;
        double pose_scabbard_touch_cm = 10.0; // 12-07: 8 -> 10, as a belt item's zone (his misses at 8.5-10.6 cm)
        // Matthew 2026-12-08: one buzz when an empty hand comes within reach of a belt scabbard it could take, two when it takes it.
        bool pose_scabbard_reach_buzz = true;
        double pose_scabbard_angle_deg = 30.0;
        double pose_scabbard_follow_s = 0.015; // ~1 tick: it carries a sheathed sword and the soft cone (0.05 left 11-18 deg)
        double pose_scabbard_let_go_cm = 25.0;
        double pose_scabbard_grip_type = 2.0;
        bool pose_scabbard_block_auto = true;
        bool pose_lantern_game_seat = true; // a lantern always sits lamp below the fist, pointing forward (Matthew 2026-12-07 evening)
        double pose_grab_seat_reverse_bias_deg = 0.0; // a reversed seat must be this much nearer to win (Matthew 2026-11-25: 0, B&S nearest pose; was 45)
        double pose_swing_speed_lo = 1.5;
        double pose_swing_speed_hi = 7.0;
        double pose_swing_aim_cm = 60.0; // the swing feed's aim: your hand this far from your chest (sideways/up) = the game's aim rim (90)
        bool pose_swing_cap = true;          // the held item can't move faster than the flat game's own arm (round 6, 2026-12-10)
        double pose_swing_cap_scale = 0.8;   // x the flat game's top speeds (Matthew 2026-12-10: 20% under flat for min and medium; refit to true flat 2026-12-13)
        double pose_swing_cap_free_from_mr = 1.99; // Muscle Rate at or above which there is no cap (the giga Willie, 2); below it the full flat cap
        bool pose_swing_cap_stamina = true; // the cap tightens with low stamina by flat's aim-rate rule (x0.57 empty, x0.43 exhausted)
        double pose_swing_cap_cold = 0.5;   // the cap at full cold shiver (flat's measured slowdown, 885fjl round 5); 1 = cold doesn't slow
        // Two hands: the turn cap's inertia about the midpoint of the two grips, where both arms push (Matthew 2026-12-12 card pick:
        // a polearm held at its butt read 6.07 kg m^2 about the rear hand -> 2.2 rad/s), when the midpoint is nearer the weapon's
        // centre than the main grip (else the main grip, so no hold gets slower); 0 = always about the main hand's grip as before.
        bool pose_swing_cap_two_mid = true;
        // Tip rule (Matthew 2026-12-13 card pick "Keep cap, fix long weapons"): the turn cap keeps the weapon's far ends at or under flat's own top
        // tip speed for that weapon (grip speed + turn at the game's grip point x its grip-to-tip length), whatever point his VR hand holds it
        // by; 0 = the turn cap by inertia about his hand's grip (a polearm held below its game grip topped out at ~0.5x flat).
        bool pose_swing_cap_tip = true;
        // The game's rest-cut by body twist (Rest Rate -= |twist change| x 0.05 x SMH Energy) fed the twist a flat cut gives: the swinging
        // hand's game-style aim (-90..90) x this / 90, in deg (flat measured +-5..8, thread 0m92i2). 0 = off (VR fights count as rest).
        double pose_rest_twist_deg = 7.0;
        // Test switch: 1 = hand swing speed (slaps, the game's swing feed) is measured against his posed chest; 0 = against his
        // capsule. Off: run 16 34f9db2 showed the run-14 slaps came from the test rig's hand jump, not the capsule, and against
        // the chest his bend and twist alone made the still left hand slap (swing speed 33-67).
        bool pose_swing_from_chest = false;
        // The swing feed's aim (the game's mouse aim disc) is centred on his posed chest (1), not his capsule (0, before Dec 13: the
        // guard hand sat high on the disc, its target past the rim, and swings almost never reached the game's swing charge).
        bool pose_swing_aim_from_chest = true;
        // The second hand turns with the weapon (locked onto it as the first hand holds it, mirrored)
        // instead of with your controller.
        bool pose_two_hand_lock_rotation = true;
        int pose_two_hand_mirror = 1; // which weapon axis the second hand mirrors across (0 = X, 1 = Y)
        // Fists: squeezing an empty grip with nothing in reach makes that hand a fist (the game's
        // Weapon_Fists_C); letting go opens it. pose_fist_class = its object path if it is not loaded.
        bool pose_fists = true;
        std::string pose_fist_class = "/Game/Assets/Weapons/Blueprints/Built_Weapons/Weapon_Fists.Weapon_Fists_C";
        // Set the game's "Fist R/L Spawned" on a fist the mod makes (so the game's own removal rules
        // apply to it). 0 = the mod alone opens it (test switch while the first-fist loss is hunted).
        bool pose_fist_mark_spawned = false;
        // Fists from your real hand (Matthew 2026-11-19): the hand is a fist while the grip, the trigger
        // (and the thumb, only if pose_fist_thumb_on > 0) are closed, and opens
        // when any of them opens. Finger curls (0 open .. 1 closed) come from SteamVR's hand skeleton
        // (input_hand_tracking, XR_EXT_hand_tracking) when it gives one, else from the trigger, grip and
        // touch sensors. index/grip/thumb_on: curls that close it; *_off: below these it opens.
        // 0 = the old way (a squeeze with nothing in reach).
        bool pose_fist_from_fingers = true;
        // 1 = the fist's grip (middle, ring, little) is the controller's grip sensor alone; 0 = the larger of it
        // and SteamVR's hand skeleton. Matthew's Steam Frame skeleton reads ring and little fingers fully bent
        // (216-266 deg) with the grip sensor at 0.00, so with the skeleton his grip read 0.64-0.77 on a hand that
        // only held the controller, and the index resting on the trigger (163 deg, 0.65) made it a fist each
        // time (playtest 2026-12-08 20:38: left fist made and taken 7 times in 8 s while walking, squeeze 0.00
        // every time; 20:41: a fist made the moment he let go of the pavise's handle). The index still counts
        // from the skeleton (his punches close on trigger touch, not a pull), and the skeleton still shapes
        // the visible fingers.
        bool pose_fist_grip_sensor = true;
        double pose_fist_index_on = 0.65;
        double pose_fist_index_off = 0.4;
        double pose_fist_grip_on = 0.65;
        double pose_fist_grip_off = 0.4;
        // The thumb does not gate the fist (Matthew 2026-11-19: stick and button touch are unreliable);
        // raise thumb_on above 0 to require it.
        double pose_fist_thumb_on = 0.0;
        double pose_fist_thumb_off = -1.0;
        // Slaps: an open hand swung at the game's fist speed (Aim Swing Speed >= slap_ass, the game's own
        // 30) carries the fist (fingers open) until keep_s after it slows.
        bool pose_fist_slap = true;
        double pose_fist_slap_ass = 30.0;
        double pose_fist_slap_keep_s = 0.3;
        double pose_fist_slap_own_weapon_cm = 20.0; // no slap fist while the open hand is this close (cm) to a weapon his other hand holds (0 = off)
        // No fist while the hand is inside another Willie (playtest 2026-11-20 588 s: a fist made at his
        // neck as a throat grab let go threw his head and neck at 37-87 m/s). The fist waits until its
        // ball (radius measured from the live fist, 13 cm until then) plus margin_cm is clear of every
        // other Willie's physics bodies, checked every pose_fist_clear_retry_s; the fingers still close.
        bool pose_fist_clear = true;
        double pose_fist_clear_margin_cm = 2.0;
        double pose_fist_clear_retry_s = 0.03;
        // Nor inside what that hand just let go of (playtest 2026-11-23: a shield let go with the fingers
        // still curled was shoved out of the hand by the fist made inside it), until the ball is clear of it.
        bool pose_fist_clear_dropped = true;
        bool pose_fist_clear_moving = true;
        // A let-go keeps the item's own velocity from the hand: for 0.15 s a velocity > 1 m/s off it is put
        // back (PC run f2e499f: shields let go from a still hand left at ~4 m/s).
        bool pose_drop_keep_velocity = true;
        // The joint hold on an item let go of is removed before the game's release, not after it.
        bool pose_drop_joint_first = true;
        // An item let go of keeps not colliding with his body until no part of it is within clear_cm of his
        // hands, forearms, chest, hips or thighs, at most ignore_s (0 = off). It pushed dropped shields.
        double pose_drop_ignore_s = 1.5;
        double pose_drop_ignore_clear_cm = 15.0;
        // A fist blow's assisted impulse (hit_assist) goes into the victim's damage as is. The game
        // scales a sliding contact by the weapon's cutting rate, ~0 for a fist ball, so without this
        // a hard punch reached his damage as impulse ~1 (playtest 2026-11-22).
        bool pose_fist_full_impulse = true;
        // Every new punch counts (Matthew 2026-11-23, "Only fix ignored punches"). The game drops a hit on
        // the bone it last damaged unless it is bigger than the last one that counted (Deal Complex Damage:
        // |impulse| x (cutting + 1) >= Last Complex Damage Impulse; Get Damage: damage >= Last Damage Taken),
        // so a run of head punches of about the same strength mostly did nothing (38 of 58 in the playtest).
        // A fist contact on a Willie more than pose_fist_new_punch_gap_s after that fist's last contact on
        // him clears both, for that punch only; the contacts within one punch keep the game's rule.
        bool pose_fist_new_punch_counts = true;
        double pose_fist_new_punch_gap_s = 0.25;
        // Grabbing a weapon someone else holds: a tug of war under the game's own grip rule; his hand
        // lets go when its joint is pulled harder than his grip strength T x disarm_grip_scale (pain
        // weakens it, out cold he has none) for disarm_hold_s, and it is yours.
        // (Matthew 2026-12-06) He only lets go if he is down or yielding (the game's Fallen, Downed,
        // Give Up, Asleep or dead) or you are a lot stronger: your strength over his at least
        // disarm_stronger_ratio. Strength = the game's Muscle Rate x his condition now (arm tonus, body
        // tonus, consciousness, pain). Down or yielding, a pull on his hand's joint above
        // disarm_yield_force_n for disarm_yield_hold_s takes it. Otherwise he keeps it and fights you for it.
        bool disarm = true;
        double disarm_grip_scale = 3.0;
        double disarm_hold_s = 0.25;
        // An item in a downed (Fallen/Downed/Give Up/Asleep/dead) foe's weapon slot comes off him when your hand takes it
        // (his slot freed like your own draw frees yours; Matthew 2026-12-07 PM).
        bool pose_take_from_foe = true;
        double disarm_stronger_ratio = 1.5;
        double disarm_yield_force_n = 30.0;
        double disarm_yield_hold_s = 0.1;
        // The fist's finger shape in his animation: -2 = the game's own, -1 = the animation's grab
        // shape (its 'Grabbed' switch), 0..17 = that grip type, 100 = its guard fist ('Guarding' for
        // that hand, with the swing speed its fist blend reads held at 75 in the animation only).
        // Unattended test 2026-11-19 (fingertips to the hand bone, four-finger mean): open/-2/0 14.8 cm,
        // -1 10.7, 1 9.0 (tightest), 5 and 9 9.1; 100 did not hold (one sample, then open).
        int pose_fist_shape = 1;
        // The game's own fist flags: 'Fist R/L Spawned' is hidden from Willie's tick (whose removal
        // rule needs 'Hand Active', always 0 in VR) and set after it while the mod's fist exists (his
        // punch rules read it on hits), and 'R/L Fisting Rate' (the punch stamina) is fed by the
        // game's own formula from the swing speed.
        bool pose_fist_game_flags = true;
        // Each finger of a free hand (empty, or making a fist) follows yours: SteamVR's hand skeleton when it
        // gives one, else the trigger, grip and touch sensors (the VR framework's empty-hand curls), with
        // the framework's per-joint bends and spread, smoothed over tau_s. Written into the visible
        // body's copy of the animated pose (ABP_CopyPose1), so gauntlets follow. 0 = the game's grip shapes.
        // Elbow strikes hit like a punch (Matthew 2026-11-20): the elbow (and 7 cm either side along the
        // arm) meeting a Willie within radius_cm at the fist's speed (min_ass, the game's Aim Swing Speed
        // for its fist) makes the fist's own damage call on him with the elbow's velocity. Rigidity, cut,
        // impulse per velocity and velocity scale are the running mean of your last fist hits once
        // learn_min_hits have landed; until then these defaults.
        bool pose_elbow_strikes = true;
        double pose_elbow_radius_cm = 6.0;
        double pose_elbow_min_ass = 30.0;
        int pose_elbow_learn_min_hits = 3;
        double pose_elbow_rigidity = 0.66;
        double pose_elbow_cut = 0.75;
        double pose_elbow_impulse_per_v = 0.1;
        double pose_elbow_velocity_scale = 0.9375;
        bool pose_fingers_tracked = true;
        double pose_fingers_tau_s = 0.05;
        // A finger's joints from one curl: the middle joint is fully bent at curl pip_full, the end joint
        // just behind it, the knuckle starts at curl mcp_lag (a half curl is a hook, not a circle).
        // 0 = every joint the same fraction (the framework's way).
        bool pose_finger_schedule = true;
        // With SteamVR's hand skeleton: each finger joint follows your own joint (not one curl per finger).
        bool pose_fingers_per_joint = true;
        // With per-joint fingers: the end joint bends this much of the middle joint's angle (the tendon
        // couples them, ~0.67); 0 = as the hand skeleton reports it.
        double pose_finger_dip_coupling = 0.67;
        // The fingers' full bend at each joint x this (knuckle / middle / end; thumb not included).
        double pose_finger_scale_mcp = 1.0;
        double pose_finger_scale_pip = 1.0;
        double pose_finger_scale_dip = 1.0;
        // 1 = finger joints turn about the finger's middle, not about Willie's bones (they sit on the
        // palm-side skin, so closing the hand rolled the fingers into loops).
        bool pose_finger_pivot_fix = true;
        // A free hand (nothing held) stops at walls and scenery: a sphere of this radius at the palm's
        // middle (reach_cm past the wrist along the fingers), swept from the shoulder.
        bool pose_hand_world_stop = true;
        double pose_hand_world_radius_cm = 3.5;
        double pose_hand_world_reach_cm = 6.0;
        // A free hand's drawn place stays this far (cm, from the palm's middle) outside a weapon the other hand holds. 0 = off.
        double pose_hand_held_weapon_stop_cm = 4.0;
        // ...and his real hand body kept at least this far (cm) off it, by moving its drawn place away, at most _body_max_cm (0 = off).
        double pose_hand_held_weapon_body_gap_cm = 1.5;
        double pose_hand_held_weapon_body_max_cm = 6.0;
        // 1 = an empty hand's arm is corrected after his body is evaluated, from this frame's shoulder
        // (the solve only has last frame's, so the hand bobbed with each step while walking).
        bool pose_arm_fresh_shoulder = true;
        // 1 = walking fast doesn't swap his arms into the game's falling-backwards swing (it opened the weapon hand).
        bool pose_no_fall_arms = true;
        bool pose_arm_fresh_shoulder_held = false; // test 2026-11-22: with the joint off it shook held weapons 1.4-2.6x more // ... and a hand holding a weapon, two-handing or on a scabbard
        // He stops at walls and scenery when walking (stick or room): his capsule, from this far above his
        // feet (so steps and the floor don't stop him) to his head, radius = his capsule's x share.
        bool pose_body_wall_stop = true;
        double pose_body_wall_step_cm = 35.0;
        double pose_body_wall_radius_share = 1.0;
        double pose_body_wall_radius_max_cm = 24.0; // Matthew 12-07: his body's half width, not the game's 32 cm capsule (0 = no cap)
        bool pose_body_wall_head_top = true;        // the wall sweep reaches only to the top of his head (crouch under a low doorway)
        double pose_body_wall_head_above_cm = 14.0; // head joint to the top of his head (helmet)
        bool body_floor_skip_items = true;          // Matthew 12-07: the feet never stand on gear, bottles or what the hands hold
        double pose_finger_mcp_lag = 0.25;
        double pose_finger_pip_full = 0.75;
        // Procedural finger wrap (his framework's grasp): fingers of a hand the game's grab holds a body or
        // loose object with curl until they touch it. Ease in/out time, how often all five are re-solved,
        // finger radius (0 = 9.5% of the hand's length, the framework's), and the open hand as its base.
        bool pose_wrap = true;
        double pose_wrap_ease_s = 0.12;
        double pose_wrap_refresh_s = 0.5;
        double pose_wrap_finger_radius_cm = 0.0;
        // Fingers stop at a Willie's skin, not his collision (measured per body: neck, clavicles, upper
        // spine stand out of it); hand armour makes the fingers this much thicker on the palm side (full gauntlets/gloves:
        // every segment; half gauntlets: the first).
        bool pose_wrap_body_pad = true;
        // 1 = on a Willie, fingers feel all his collision bodies (jaw, collarbones), not only the grabbed one.
        bool pose_wrap_all_bodies = true;
        // A finger joint that touched nothing while wrapping (past the edge): curled like its nearest
        // neighbour that touched, else your own curl but at most this.
        double pose_wrap_untouched_curl = 0.45;
        double pose_wrap_gauntlet_pad_cm = 0.85;
        double pose_wrap_halfgauntlet_pad_cm = 1.0;
        bool pose_wrap_open_base = true;
        // A held weapon whose blade comes out of the fist (push dagger): the fingers wrap its own collision (its bar), not the
        // game's dagger grip shape, which closes 31 deg off the bar (Matthew 2026-12-08). 0 = the game's grip shape.
        bool pose_wrap_fist_blade = true;
        // The handle of a targe strapped on that forearm: the fingers wrap it (a pavise's: always the game's own closed hand),
        // measured as a bar of pose_wrap_mount_handle_r_cm round the handle's line, from your curls where they touch nothing.
        // 0 = the game's grip shape pose_shield_hand_grip_type (a fixed sword-grip curl: it fit a min-size hand, not a medium one;
        // Dec 9 playtest).
        bool pose_wrap_mount_handle = true;
        double pose_wrap_mount_handle_r_cm = 1.6;
        // ...solved once the fist has settled on it (wrist locked, shield slid into the palm) against that bar held still in the
        // hand, then kept for the whole grip. The shield on its arm drive lags the forearm 0-3 cm, and re-solving each finger
        // in turn against where it was that moment made the fingers change while he held still (Dec 10 5:50 AM playtest:
        // "the fingers move around they change positions"). 0 = re-solved against the shield's live place all grip long.
        bool pose_wrap_mount_handle_in_hand = true;
        // ...a thumb that meets nothing on that bar closes to this curl (the framework's thumb on a full squeeze, pressed),
        // not your sensed thumb: lifted off the controller's face it went to a thumbs-up and back (Dec 10: "thumb is off doing
        // its own thing"). -1 = your thumb, at most pose_wrap_untouched_curl.
        double pose_wrap_mount_thumb_curl = 0.85;
        // ...measured on its bar only: its collision out along the blade past this many cm from the grip line is left out
        // (the blade lies along the straight fingers the wrap starts from). 0 = the whole part.
        double pose_wrap_fist_blade_cut_cm = 2.5;
        // What the game's grab holds is pulled onto the palm (the spot on it nearest the palm), not into
        // the fist: palm = hand bone + along x (middle knuckle - hand bone) + palm_cm toward the palm.
        bool pose_grab_seat_palm = true;
        double pose_grab_palm_cm = 2.0;
        // Scenery: the palm point stays this far off the surface (the hand sat half in the fence).
        double pose_grab_scenery_gap_cm = 1.5;
        double pose_grab_palm_along = 0.5;
        // The mod holds what the game's grab holds (its hand joint lets things hang off the hand). Loose
        // objects: driven to their place in the hand (framework physics.track): accel cap accel/heft m/s^2,
        // turn ang_accel/heft rad/s^2, heft = (1 + 2 x heft x kg)^2. Bodies: the held bone is also pulled
        // to the palm by a spring of pull_hz, capped at pull_n N x his grip strength / 121.
        bool pose_grab_drive = true;
        double pose_grab_drive_heft = 0.1;
        double pose_grab_drive_accel = 600.0;
        double pose_grab_drive_ang_accel = 1200.0;
        double pose_grab_body_pull_n = 600.0;
        double pose_grab_body_pull_hz = 4.0;
        // The pull only takes the part of your hand's distance from the held spot past this (slack):
        // holding a throat with your hand still 10-13 cm from it pulled at the cap (900+ N with his
        // trained grip) and the game's strangle knocked them out in 0.45 s (13:50 playtest).
        double pose_grab_body_pull_slack_cm = 12.0;
        // The body pull's spring is sized for at least this many kg: a throat or chest bone is light
        // (0.9 kg), but pulling it means moving his whole upper body.
        double pose_grab_body_pull_min_kg = 12.0;
        // A body grab holds him where your hand closed on him (Matthew 2026-12-06: "when I grab them, I should just
        // simply grab them"): nothing pulls the touched spot to your palm (that dragged him 6-19 cm at every grab and
        // snapped a throat to you); your drawn hand goes onto him instead, and he moves only as your hand moves
        // from there. The pull keeps this much slack (cm).
        bool pose_grab_body_in_place = true;
        double pose_grab_body_in_place_slack_cm = 2.0;
        // no_sink: a held Willie up to this far off your palm gets his drawn hand set onto his skin (at least pose_grab_radius_cm).
        // 40 (was 12): Matthew 2026-12-09 "I want my hands and my fingers to stay connected to their bodies when I grab them";
        // pulled apart on a head his hands showed 24-32 cm off it.
        double pose_grab_body_skin_reach_cm = 40.0;
        bool pose_grab_body_no_sink = true; // held in place, his drawn hand stops at the held spot's surface instead of going into him (Matthew 12-07: hand into the middle of the neck)
        bool pose_grab_body_in_place_ride = false; // the drawn hand rides onto the held spot (and the game joint's hand end with it)
        // His drawn hand rides a held body (his framework): it stays with the palm on the held spot, fully
        // once the body is ride_full_cm from where your hand wants it (from ride_from_cm). If the body gets
        // ride_max_cm further away than its closest since the grab, for pose_grab_slip_s, the grip slips.
        bool pose_grab_ride = true;
        bool pose_grab_ride_objects = false;
        double pose_grab_ride_from_cm = 0.5;
        double pose_grab_ride_full_cm = 2.0;
        // (20 dropped ~25 body grabs in 0.4-1.8 s in a real fight, 2026-11-21 11:28-11:34: fighting Willies
        // move 35-92 cm away; the 'pushed away' reaching was his hat's collision, not the ride.)
        double pose_grab_ride_max_cm = 40.0;
        double pose_grab_slip_s = 0.5; // held past ride_max_cm this long: the grip slips (let go)
        bool log_wrap = true;
        // Once a second while fingers are posed: each finger's bends before/after and where its tip went.
        bool log_fingers = true;
        // Body grabs (a Willie's throat, arm...): what the game's grab joint feels, logged every 0.1 s.
        bool log_body_grab = true;
        // While you hold a Willie: his joints as the game's Dislocate Bone reads them (each bone's forward
        // against its parent's, the bend; and its twist), with Strain / Dislocation State / part health.
        bool log_joint_strain = true;
        // Joint breaking by grappling. The game's own joint strain (Dislocate Bone) was emptied out in
        // the 11-17 update, so the mod runs the old game's rules for a Willie you hold: his neck_01,
        // upperarms, spine_03 (and calves with joint_break_legs) bent against their parent bone, or
        // twisted past joint_break_twist_free_*_deg from how they sat when you took hold, build his
        // Strain and a Dislocation State the mod keeps per part (easing off at 0.05/s); at 1 the neck snaps (the game's Snap Neck: he dies), a shoulder
        // or knee dislocates (the game relocates it by its own rules), or the back breaks (Break Back).
        // A twist's excess counts as a bend of excess x joint_break_twist_gain degrees.
        bool joint_break = true;
        // A twist counts only for a limb a hand of yours is on (his head, neck, arm or back), and the
        // free range shrinks to joint_break_free_min of itself (and the strain rate doubles) as his
        // consciousness and pain take his resistance away. His neck stops turning at about 70 deg from
        // where it sat (playtest 2026-11-22), so the neck's free range is well short of that.
        double joint_break_twist_free_neck_deg = 40.0;
        double joint_break_twist_free_arm_deg = 45.0;
        double joint_break_twist_free_back_deg = 30.0;
        double joint_break_twist_gain = 3.0;
        double joint_break_free_min = 0.4;
        // Knees too (the old rule read the calf's bend against the thigh).
        bool joint_break_legs = false;
        // Every part's strain rate x this (1 = the old game).
        double joint_break_scale = 1.0;
        // 1 = a twist counts only in the direction your own wrist (controller) turned since you took hold,
        // and no further than it turned (playtest 2026-11-23: his head flopping as you dragged or choked him
        // snapped his neck with your hand still). 0 = any twist of his while you hold him counts (old).
        bool joint_break_twist_needs_wrist = true;
        // The neck snaps only with both your hands on his head (not his neck), both wrists twisting the same way; a
        // choke's bend never snaps it (Matthew 2026-12-07: "I can accidentally do it while choking them").
        bool joint_break_neck_two_hands_head = true;
        // With that on, your wrist must have turned at least this far past where it was (degrees) before the
        // twist strains him, however weak he is (his own free range shrinks to 16 deg out cold).
        double joint_break_wrist_free_deg = 35.0;
        double joint_break_neck_wrist_free_deg = 45.0; // the same for the two-hands-on-head neck wrench
        // Your wrist turns him: once your controller has turned past joint_break_wrench_from_deg about his
        // neck (or upper arm), a torque on his head (upper arm) toward your wrist's turn, this many N m per
        // degree he lags, at most joint_break_wrench_max_nm x your grip strength (T/121). 0 = off.
        double joint_break_wrench_nm_per_deg = 1.5;
        double joint_break_wrench_from_deg = 20.0;
        double joint_break_wrench_max_nm = 150.0;
        // Quick neck snap (Matthew 2026-12-10: "When they're down, surrendered, have low consciousness, low health, I want to
        // take two hands, grab them by the head, and if I quickly twist his neck, that should snap it."): with both hands on his
        // head, a Willie who is down or yielding (Fallen, Downed, Give Up, Asleep), at or under _consciousness, or at or under
        // _health, has his neck snapped at once when both your wrists turn the same way at least _deg within _s seconds (from any
        // start). Anyone else still takes the slow strain above.
        bool joint_break_neck_quick = true;
        double joint_break_neck_quick_deg = 35.0;
        double joint_break_neck_quick_s = 0.6;
        double joint_break_neck_quick_consciousness = 30.0;
        double joint_break_neck_quick_health = 30.0;
        // The quickest a joint can go from unstrained to gone (seconds): a snap takes a held wrench, never
        // a single jolt (the neck went in 0.15 s before). 0 = no limit (old).
        double joint_break_min_s = 0.5;
        // Every other Willie's body hits (impulse, health, consciousness, what hit him), when they change.
        bool log_body_hits = true;
        // Every Get Damage on another Willie that changes his Health/Consciousness/Neck or Head Health, or has raw >= 100:
        // the game's own inputs (raw, cutting power, part, bone, what hit him) and what it did ('FoeDamage:' lines). Read only,
        // flat and VR alike (the flat reference for how much a blow does).
        bool log_foe_damage = true;
        // 1 = the game's grab joint is made soft (a capped spring, B&S-like) 0.25 s after it latches, so
        // the tracked hand no longer pulls on it without limit (the game lets go when the pull beats
        // his grip strength). 0 = the game's own joint.
        // Test 4 (2026-11-19): 2000/100 let a standing Willie go in 2.8 s; 20000/400 held like the game's
        // joint. cap_per_t: the drive cap is this x his grip strength T (the game's slip threshold), so
        // the force stays just under T (it levels off at about cap/500): his strength sets how hard he
        // can drag a body, and the stretch rule lets go when it gets away. 0 = the fixed pose_grab_body_max.
        // Test 5: the game's own joint (0) held an active Willie 15 s and choked him out; the capped spring
        // let a standing one drift off (its force levels at ~cap/400 whatever the stretch). Every grab the
        // game broke had HIS arm at tonus 0 / health 0 after hits (T = 0: the game's broken-arm rule).
        // 2 = flat's arm spring (Matthew 2026-12-12: lifting a Willie must take real effort; see pose_grab_flat_*).
        int pose_grab_body_hold = 2;
        // A loose object on the game's grab (a board, a rock, a cup) hangs on the same flat arm spring and wrist as a body (2), or is
        // carried by the mod's own joint to his drawn hand with the weight as arm lag (0, the old hold).
        int pose_grab_object_hold = 2;
        // The reach the flat arm spring's past-reach rule allows from the wrist on to the latch's point on his palm (cm).
        double pose_grab_flat_palm_cm = 15.0;
        // The past-reach pull's cap, x his grip's slip threshold T in newtons (0 = no past-reach pull).
        double pose_grab_flat_reach_cap_x = 1.0;
        double pose_grab_body_spring = 20000.0; // drive stiffness (acceleration mode)
        double pose_grab_body_damper = 400.0;
        double pose_grab_body_cap_per_t = 450.0;
        double pose_grab_body_max = 250000.0;    // drive cap when cap_per_t is 0
        double pose_grab_body_let_go_cm = 30.0; // hand this far from the grab point for 0.3 s lets go
        // The game's grip-slip (joint force > his grip strength T for ~0.1 s) is made for a physical hand;
        // a tracked hand's own motion trips it (Matthew's playtest 2026-11-19: all three throat grabs
        // released by it in 0.6-0.7 s with a healthy arm). 1 = while a body is held, the game's own
        // 'Hand Block Drop' (which it sets itself for the first 0.5 s of a grab) is kept on, and the hand
        // lets go instead when pulled pose_grab_body_let_go_cm off its hold (B&S). His grip strength T
        // still counts: below pose_grab_body_slip_below_t (a broken or numb arm) the game's slip applies.
        bool pose_grab_body_no_slip = true;
        // Grabs by weight (Matthew 2026-12-09: "if an object is too heavy, then it'll move slower, and the hand will move slower"):
        // his drawn hand follows your controller through the flat arm's spring with the grabbed mass on it (a body's part and what
        // hangs off it; the trunk, the whole body), so a heavy load lags the way a heavy weapon does. Only the load's share: an empty
        // hand or a cup moves as before. Two hands on one thing share it. 0 = the hand on your controller whatever it holds.
        bool pose_grab_load_lag = true;
        double pose_grab_load_lag_max_cm = 40.0;
        bool pose_grab_load_gain_tuned = false; // 1 = the held weapons' size gain (pose_hold_flat_gain_*) on this arm too (stiffer, ~3x less lag)
        double pose_grab_load_damping = 0.8;    // the lag's damping, at least this share of critical (no ringing under a heavy load) // the lag never puts his hand further than this behind your controller
        // A loose object's weight sinks his hand as far as flat's arm sinks under it (lift round 3: ~7 / 15 / 25 cm for 5 / 12 / 22 kg).
        // A held body hangs on flat's arm spring instead (pose_grab_body_hold 2). 0 = the old load lag (the object's mass, no weight).
        bool pose_grab_load_flat = true;
        double pose_grab_load_flat_max_cm = 90.0; // the most it puts his hand off your controller (flat: 83 cm short under a standing foe)
        double pose_grab_load_force_s = 0.25;     // the joint's force eased over this (s)
        double pose_grab_load_ref_size = 1.02;    // body_size_factor of the Willie flat's sag was measured on (test room: scale 0.9603, Mass Scale 1.096)
        // A held body on flat's arm spring (pose_grab_body_hold 2): N/m for a fresh test-room-size arm (lift round 3: 22 kg sank flat's
        // hand 25 cm), its damping (share of critical for the held body's mass), and how far off your controller it may hang before
        // the grip slips (flat never lets go by distance).
        double pose_grab_flat_k = 869.0;
        double pose_grab_flat_damping = 0.8;
        double pose_grab_flat_let_go_cm = 150.0;
        bool pose_grab_flat_wrist = true;        // the held body's turn on flat's wrist drive, not locked to his posed hand
        double pose_grab_flat_wrist_nm = 7.7;    // that wrist, N m per rad (fresh, test-room size)
        double pose_grab_flat_reach_k = 20000.0; // N/m on what hangs past his reach from his shoulder (flat's straight arm holds it)
        // A heavy loose object past his reach is held by that pull up to his grip's strength, softer at low frame rates; one-piece objects only (off: at most twice the arm's stiffness).
        bool pose_grab_flat_reach_object = true;
        bool pose_stamina_objects = true;
        bool pose_armor_real_weight = true;
        // The flat game's grip slip, on that load: once his grip T (tonus x body tonus x 5 x consciousness x pain x muscle) is under
        // 500 (hurt, tired), a load needing more force than T slips out in 1 / (10 (1 - T/500)) s. A fresh Willie never slips.
        bool pose_grab_body_flat_slip = true;
        // A hurt or tired arm lags your controller (Matthew 2026-12-09: no droop, no stagger, the arm lags): its spring is the flat
        // game's tonus product (arm, upper body, extra, All Body Tonus, stamina) against a fresh arm's. Not with a weapon in that hand.
        bool pose_hurt_arm_lag = true;
        // A body grab the mod hands to the game takes his neck only when your hand is at it. The game moves
        // any grab within 30 cm of the throat (20 for other bones) onto neck_02 unless the hand is aimed
        // ("R/L Hand Active", then 10 cm), and in VR the hand
        // is never "active": a chest grab 21 cm from the neck landed on the throat (playtest 2026-12-06).
        // While the mod's own pick (the body nearest your palm) is not the neck or head, that hand reads as
        // aimed for Willie's ticks until the game latches, so the game's own aimed-hand 10 cm applies.
        bool pose_grab_neck_precise = true;
        // A grab the mod picked on his HEAD that the game's latch still moved to neck_02 (the hand within its aimed-hand 10 cm of
        // the throat) is put back on the head: the joint re-joined to Head, Grab Bone = Head, his My Throat Is Held cleared.
        bool pose_grab_head_keep = true;
        // A grip the pick put on his neck_01/neck_02 with your hand above the base of his skull (his Head bone) and within
        // pose_grab_head_above_neck_cm as close to his head's collision goes on his head (two hands on his head can wrench his neck).
        bool pose_grab_head_above_neck = true;
        double pose_grab_head_above_neck_cm = 3.0;
        double pose_grab_body_slip_below_t = 20.0;
        // Eating and drinking: grabbed food within pose_eat_cm of your mouth is bitten (the game's
        // Bite Event); a held bottle at your mouth with its neck below pose_drink_tip (the dot of its
        // axis with up) is drunk from, at most once a second.
        bool pose_eat = true;
        double pose_eat_cm = 12.0;
        double pose_drink_tip = 0.0;
        // Seconds between sips while the bottle stays tipped at your mouth.
        double pose_drink_sip_s = 1.0;
        // A tipped bottle pours out at most this much a second (the game loses 0.1 a tick; a wine bottle holds 0.5).
        double pose_bottle_pour_per_s = 0.15;
        // A tipped bottle drinks when your mouth is in its stream: up to pose_drink_pour_drop_cm below its opening and within
        // pose_drink_pour_cm of straight under it (0 = only the pose_eat_cm touch).
        double pose_drink_pour_cm = 12.0;
        double pose_drink_pour_drop_cm = 45.0;
        bool pose_drink_vr_mouth = true;
        double pose_mouth_fwd_cm = 3.0;
        double pose_mouth_down_cm = 9.0;
        // Armour on and off with your hands: grip held and the trigger held armor_hold_s. A carried piece
        // within armor_equip_cm of its spot on your body is put on (the game's Equip Armor rules); a held
        // person is stripped where you hold him (the game's own rule: only when he is down, Fallen); an
        // empty hand within armor_take_cm of one of your worn pieces takes it off into the hand.
        // (Matthew 2026-12-06: 0.5 s, not 2; no Fallen-only rule: down or yielding = the game's Fallen,
        // Downed, Give Up, Asleep or dead.)
        bool armor_hands = true;
        double armor_hold_s = 0.5;
        double armor_trigger_on = 0.6;
        double armor_trigger_off = 0.35;
        // Distances from your palm to the body itself (the physics shapes of the slot's bones: chest,
        // belly, neck...), cm. The *_cm keys below are the old bone-centre distances, used only where no
        // bone of the slot has a shape (a shirt measured from the spine bones needed the hand inside the chest).
        double armor_equip_surface_cm = 15.0;
        // Shoes (the Feet slot) go on from farther: the feet are hard to reach in a headset (Matthew 2026-12-07 evening: "shoes
        // are kind of annoying to put on"; 763.7 s read 26 cm from the foot, needing 15). Putting on checks only the carried
        // piece's own slot, so this overlaps nothing; taking off keeps armor_take_surface_cm.
        double armor_equip_feet_surface_cm = 35.0;
        double armor_take_surface_cm = 8.0;
        double armor_strip_surface_cm = 12.0;
        double armor_equip_cm = 30.0;
        double armor_take_cm = 18.0;
        // A held foe: his worn piece whose bones are this close to your hand comes off (cm).
        double armor_strip_cm = 25.0;
        // Taking your own piece off: the count restarts whenever the hand moves faster than this (cm/s).
        double armor_take_still_cms = 25.0;
        // A piece taken off a body (yours, or a held foe's) comes out of the place it was worn, inside that body's
        // collision: it ignores that body (bones, capsule, CM_* armour proxies, the other pieces worn) until it is
        // pose_drop_ignore_clear_cm clear of all of it or armor_take_ignore_s passed, as a B&S item leaving its
        // holder ignores the ragdoll until it is out. 0 = off (the bevor hopped out of the hand, Dec 10 m16).
        bool armor_take_ignore = true;
        double armor_take_ignore_s = 3.0;
        // Logs, for the first 2.5 s after a take-off, what of that body the piece touches and how far it is from the palm.
        bool armor_take_log = true;
        // The ghost hand: while his hand stays on a stopped weapon more than pose_ghost_from_cm from
        // your real hand, a see-through glove shows where your hand is. Mesh and material are object
        // paths in the cooked game; offset (cm) and turn (deg) from the hand bone, and scale, for fitting.
        // The glove is turned so its fingers and thumb follow the hand bone's; the turn is extra, in the glove's frame.
        bool pose_ghost_hand = false; // off: Matthew 2026-11-18, it popped up on every strike
        double pose_ghost_from_cm = 4.0;
        std::string pose_ghost_mesh = "/Game/Assets/Armor/Hand/Gauntlet/StaticMeshes/WM_Armor_Hand_Gauntlet_Glove_003.WM_Armor_Hand_Gauntlet_Glove_003";
        std::string pose_ghost_material = "/Engine/EngineDebugMaterials/M_SimpleUnlitTranslucent.M_SimpleUnlitTranslucent";
        double pose_ghost_x_cm = 0.0, pose_ghost_y_cm = 0.0, pose_ghost_z_cm = 0.0;
        double pose_ghost_pitch = 180.0, pose_ghost_yaw = 0.0, pose_ghost_roll = 0.0; // 180: run 33b, fingertips along his fingers
        double pose_ghost_scale = 0.8;
        // Your arm length (shoulder to wrist, cm), measured by holding both arms straight out to the
        // sides and holding B and Y for 2 s. 0 = not measured: your hands go exactly where the
        // controllers are. Measured, your reach is scaled to his so full reach is full reach.
        double pose_user_arm_cm = 0.0;
        // The shoulder reaches with you: as your hand nears the end of his arm (the last
        // pose_shoulder_reach_start_cm), his clavicle turns toward it and brings the shoulder up to
        // pose_shoulder_reach_cm closer (at most pose_shoulder_reach_max_deg of clavicle turn). 0 = off.
        double pose_shoulder_reach_cm = 12.0;
        double pose_shoulder_reach_start_cm = 6.0;
        double pose_shoulder_reach_max_deg = 35.0;
        // B&S's arm stretch (IKControllerFIK.cs: VRIK stretchArmsCurve; measured 2026-11-27 in its logs): past
        // full reach his arm bones lengthen so the drawn hand reaches its target (on a held item: its grip),
        // the arm straight, up to this many times their length; past that the hand stops. 1 = no stretch.
        double pose_arm_stretch_max = 2.0;
        double pose_grip_strength_kg = 20.0;
        double pose_grip_hz = 20.0;
        double pose_grip_damping = 0.3;
        double pose_grip_radius_cm = 30.0;
        double pose_grip_buzz = 0.6;
        // The buzz starts when the joint stretches past this (cm). Even the game's locked grip
        // reads ~4.5-5.5 cm on this measure (headset test 1: buzzing at 6 fired a third of the time).
        double pose_grip_buzz_from_cm = 10.0;
        // The turning hold, relative to the position hold: stiffness multiplier, its own damping
        // ratio, and a multiplier on the turning cap. Test 27: at cap x1 the weapon held ~1 deg for a
        // few seconds, then broke loose and spun (up to 150 deg); x10 and up held; 4 / 0.3 / 100 held
        // 0.8 deg still and ~4.5 deg in fast swings.
        double pose_grip_turn_scale = 4.0;
        double pose_grip_turn_damping = 0.3;
        double pose_grip_turn_max_scale = 100.0;
        // Where on the weapon the hand holds it: 0 = the game's joint anchor; 1 = the weapon's own
        // "Grip R/L Hand Default Pos" marker (the handle), when it has one.
        bool pose_grip_anchor_marker = false;
        // Move his body each frame without teleporting its physics bodies (1), so held weapons follow
        // smoothly; jumps over pose_teleport_above_cm per frame still teleport.
        bool pose_move_bodies = true;
        double pose_teleport_above_cm = 30.0;
        // 1 = he crouches as low as you do (the body solver hangs him from your head) and the left stick
        // click crouch below works.
        bool pose_crouch = true;
        // Left stick click toggles a button crouch this deep (cm, eased at _cms); 0 = off.
        double pose_crouch_button_cm = 40.0;
        double pose_crouch_button_cms = 120.0;
        // Crouch control (Blade & Sorcery: PlayerControl.Turn, the turn stick pulled down past axisHeightDeadZone 0.7,
        // GameManager.options.stickCrouchMode): 0 = off, 1 = right stick down toggles the crouch (B&S Toggle,
        // Matthew's pick), 2 = held down crouches (B&S Hold), 3 = left stick click toggles it (the old way).
        int crouch_input = 1;
        double crouch_stick_dead_zone = 0.7;
        // Kick control: the game's Kick Event. 0 = off, 1 = right stick click (Matthew 2026-12-07 23:57Z: "Move kick to
        // right stick that way left stick stays free for sprinting"), 2 = a short tap (under kick_tap_s) of right A,
        // 3 = left stick click (Blade & Sorcery: InputXR, the move stick's click is Kick).
        // B&S's PlayerFoot.Kick does nothing while you move faster than Player.kickLocomotionMaxSpeed 3 m/s on the
        // ground: kick_max_speed_cms.
        int kick_input = 1;
        double kick_tap_s = 0.35;
        double kick_max_speed_cms = 300.0;
        // The game's Jump key (Space): hold to gather, let go to leap (the game jumps only once its Jump Rate has reached 0.5;
        // a quick tap is the game's own tap-kick). jump_input: 1 = right stick pushed up past crouch_stick_dead_zone (Matthew
        // 2026-12-08: "bind jump to right stick up"; the push must be more up than sideways, so a turn doesn't jump),
        // 2 = left D-pad Down (Steam Frame; left X on other controllers, the old binding; it takes the button from the weapon
        // wheel), 0 = off.
        int jump_input = 1;
        // A tap of the jump button (let go before the game's Jump Rate reached 0.5): 1 = a small hop through the game's own
        // jump (Jump Rate raised to 0.5 so its release jumps, then Last Jump Power = jump_tap_power: the game lifts his body
        // by Last Jump Power x 50 cm x his scale while Jump Pressed), 0 = the game's tap-kick (the old way).
        // Matthew 2026-12-09: "Tapping jump should do a small hop ... The kick button should be what issues a kick, nothing
        // else." With 1 a release with no foot near the ground (or already jumping) does nothing, not the game's Kick Event.
        bool jump_tap_hop = true;
        double jump_tap_power = 0.3;
        // The weapon wheel (wheel.hpp; Matthew 2026-12-08): wheel_input 1 = a press of left D-pad Down (left X on other
        // controllers) opens it in front of your view, drawn over everything (a full helmet too); each hand points at a slot
        // and its grip puts that slot's item straight into that hand; another press (or taking one) closes it. 0 = off.
        // The press waits jump_marker_guard_s and is dropped when the bug marker (D-pad Left) comes with it.
        int wheel_input = 1;
        double wheel_distance_m = 0.55; // how far in front of your eyes it opens (m)
        double wheel_size_m = 0.50;     // its width (m)
        int wheel_pixels = 768;         // its layer's resolution (pixels; read when VR starts); the picture is the game's own wheel
        // The live weapon tuning editor (tuner.hpp; Matthew 2026-12-22): tuner_input 1 = hold both stick clicks for
        // tuner_open_hold_s to open or close a panel that edits the held weapon kind's pose_kind_* values live (written to this
        // file). While it is open the sticks and A/B/X/Y go to the editor. 0 = off.
        int tuner_input = 1;
        double tuner_open_hold_s = 0.6;
        double tuner_distance_m = 0.6;  // how far in front of your eyes it opens (m)
        double tuner_left_m = 0.22;     // how far to the left of straight ahead (m), to keep your swings clear
        double tuner_width_m = 0.40;    // its width (m)
        // OFXR-Bridge's in-headset menu from the controllers (ofxr_menu.hpp; Matthew 2026-12-25): ofxr_menu_input 1 = hold both
        // bumpers (not the triggers) for ofxr_menu_hold_s to open or close it. While it is open the right stick moves its
        // pointer, A clicks, the left stick scrolls and B closes. Steam Frame controllers only. 0 = off (F10 as before).
        int ofxr_menu_input = 1;
        double ofxr_menu_hold_s = 0.5;
        double ofxr_menu_pointer_speed = 900.0; // pointer speed at full stick (menu pixels a second; the menu is 1024 wide)
        // Slow motion: the game's SloMo key (F) toggles its slow motion (Slomo Timeline: time slows to 0.75..0.25 by his
        // Body Skill, stamina drains faster, it ends by itself at stamina 0.5 or consciousness 50). Control: 0 = off, 1 = a short tap (under kick_tap_s) of right A (since the
        // kick took the right stick click, 2026-12-07), 2 = right stick click (the old way).
        int slowmo_input = 1;
        // Surrender: the game's G key, the same button as continuing after a won fight, as in flat (Matthew 2026-12-12).
        // G held: continue after a won fight; during the fight, held long enough (about 2 s at full health, less when hurt,
        // sooner when down) he gives up; pressed after giving up: takes it back. The button calls the character's own G
        // pressed/released events, so the game decides everything as with the key.
        // surrender_input 1 = right A held past kick_tap_s (a shorter tap stays slow motion), 2 = Steam Frame left D-pad
        // Right (whole presses as the key: a tap insults, two quick presses bite; dropped when the bug marker, D-pad Left,
        // comes with it within jump_marker_guard_s), 0 = off.
        int surrender_input = 1;
        // No knockdowns for your player: the game's kneel never takes his legs. While the body is posed,
        // his own R/L Kneel and R/L Kneel Falling are kept off and Legs Tonus Far Step kept at 1, just
        // before and just after his tick. In VR the game read a bent, leaning pose as kneel-falling, fired
        // its Kneel Event, and while kneeling it cuts leg tonus to 0 once the feet are 1 m from its last
        // step spot (always, with the feet posed): the pelvis drive went to 0 and the body sank 60 cm for
        // good (playtest 2026-11-20 11:20Z). Enemies are not touched; leg injuries still cut leg tonus.
        bool pose_player_no_kneel = true;
        bool pose_capsule_floor_clamp = true;
        // Every tick: the capsule never more than 15 cm under standing height over the floor (one trace),
        // and above it he falls with gravity (pits, ledges). Stops the running sink-into-the-floor collapse.
        bool pose_capsule_keep_on_floor = true;
        // His capsule's height is the mod's own (pose_capsule_own_height): standing on the floor traced under it, stepping
        // up and down up to pose_capsule_step_cm (the game's own CharacterMovement MaxStepHeight, 45) in one tick,
        // falling with gravity off anything higher, and the game's own height only while jumping. The game's height
        // (his lower foot's step end, made for a ragdoll that trails the capsule) put him on the lowest stair under a
        // foot, folded his legs and set off the fall scream (Matthew 2026-12-07).
        bool pose_capsule_own_height = true;
        double pose_capsule_step_cm = 45.0;
        // The game sets the capsule's height to (lower foot's step end) + half height + clamp(Step Height 2,
        // +-10). Step Height 2 sinks to about -4 cm through each step and snaps back to 0 as a foot lands,
        // so walking the capsule (and the view and his body on it) dropped and hopped ~2 times a second
        // (walking_floor_loss.md). On: the mod takes that step term (read before his tick) back out, except
        // while he climbs, jumps or is fallen.
        bool pose_capsule_no_step_offset = true;
        // Where the wrist sits relative to the controller's grip, in the controller's frame
        // (forward, right, up, cm), and how the hand is turned relative to the controller (degrees).
        // Defaults: the wrist 8 cm from the palm centre back along the fingers and 2 cm toward the
        // back of the hand, with the fingers tilted pose_knuckle_deg from the handle (right is
        // mirrored for the left hand, so + is toward the back of either hand).
        double pose_wrist_forward_cm = -2.7, pose_wrist_right_cm = 2.0, pose_wrist_up_cm = 7.5;
        double pose_hand_pitch = 0.0, pose_hand_yaw = 0.0, pose_hand_roll = 0.0;
        double pose_knuckle_deg = 20.0;
        // How much of the hand's turn about the forearm the forearm bone takes (0 to 1); the rest
        // shows at the wrist. Willie's forearm has no twist bones.
        double pose_forearm_twist_share = 0.5;
        // 1 = while the game's kick has a leg (Kicking L/R), the body solver leaves that leg to the game's
        // kick (playtest 2026-11-21: a planted foot turned backwards mid-kick).
        bool pose_feet_free_on_kick = true;
        // 1 = while the game's kick has a leg, that leg (thigh down) simulates as in flat, driven by the game's own leg physics
        // toward its kick pose, instead of being posed (kinematic). Posed, the leg shoved with no mass limit: rig round 6
        // pushed foes 2.4-2.8x as far as flat's kick (median 126 vs 45 cm), raw impulses up to 13309. 0 = posed (old).
        bool pose_kick_leg_physics = true;
        // Each planted foot presses whatever physics part it stands on (a trap's pressure plate) with its share of his
        // weight: his body mass x this, split over the planted feet (flat: his simulated legs stand on it). 0 = off.
        double pose_foot_press_weight = 1.0;
        double pose_foot_sole_clear_cm = 1.0; // a planted foot's collision (foot + ball bodies) stays this far over the floor; < 0 = off (the reference pose's ankle height only)
        double pose_feet_kick_free_s = 1.0; // and this long after right A / the left-X tap fires a kick (kicks rise 0.2-0.3 s after the press and last ~0.5 s)
        // The body solver (body_solver.cpp; Matthew 2026-11-24, design "VR body rebuild: our own body
        // solver"): one solver poses the hips, spine, neck, head and legs from the headset and controllers
        // (Chasm's VR Framework's IK, Blade & Sorcery's standing/moving split). 0 = those bones are the
        // game's own animation.
        bool body_solver = true;
        double body_knee_max_deg = 150.0;      // the knees fold no further; past that the spine bends instead
        double body_hips_pull_max_cm = 12.0;   // hips come down at most this far to keep a foot on the floor
        double body_step_height_cm = 8.0;
        double body_foot_spacing_cm = 24.0;
        double body_moving_cms = 100.0;        // B&S: at this speed the legs are all gait, none balance steps
        double body_turn_head_min_deg = 20.0;  // body turns toward your view past this (B&S headMinAngle 30; Matthew 2026-12-07 23:04Z: "make it 20 degrees")
        bool body_loco_from_input = true; // Matthew 12-07 "he kept readjusting his legs": the walk clips play from the stick, stick turn and room walking, not capsule creep or his root following your head
        double body_floor_cms = 200.0;
        bool body_floor_swing_at_once = true; // a foot in the air takes the floor under it at once (only a planted foot's floor is held to body_floor_cms)
        // 1 = moving, his legs play Blade & Sorcery's own walk/run/crouch-walk clips (bs-crouch folder), as B&S does;
        // 0 = the solver's computed gait.
        bool body_bs_clips = true;         // the floor under a foot changes at most this fast (a step's edge)
        // How quickly the elbow's swing around the arm follows (seconds; the hand is never smoothed).
        double pose_swivel_smooth_s = 0.06;
        // TEST ONLY: the head and hands follow a slow made-up path instead of the headset and
        // controllers, so an unattended run (no one wearing the headset) can check the posing.
        bool dev_pose_fake_tracking = false;
        // Holster jitter experiment (2026-12-08): 1 = every item hung on his belt/back slots gets no-collide pairs with his body's
        // bodies within 40 cm of it and his capsule; 2 = also with the other hung items; 3 = only with his own physics parts that
        // are not bone bodies (CM_* armour proxies, his worn gear); 4 = 1 and 3 together; 5 = only its simulating bodies vs his arms and CM_Arm proxies; 6 = his capsule's moves (sweeps) ignore the item (queries, which
        // no-collide joints do not reach); 7 = the back slot item's parts ignore his Mesh's object channel (every Willie's: test only). 8 = the back item ignores every channel. 0 = off (the game's own collision).
        double dev_hung_pass_body = 0.0;
        // Holster jitter experiment (2026-12-08): 1 = the back slot's joint gets its position and orientation drives switched off
        // (its limits stay). 0 = the game's joint. 2 = projection off; 3 = parent dominates off (no such BP function); 4 = held by the world, not his chest; 5 = held by a kinematic anchor sphere put on his drawn chest each frame.
        double dev_back_joint = 0.0;
        // Log the right-hand grip every tick (hand bone, hand physics body, weapon anchor, wrist target).
        bool dev_grip_trace = false;
        // Log how foes read his attacks ("AiSee:" lines, this many per second; 0 off): his Aim Vector, Aim Swing
        // Speed, Thrust Alpha and Threatening Stance; each near foe's parry cue (Parrying, Parry Rate, Threat
        // Location, AI Immediate Threat, Aim Vector) and his AI's own sense (Threat Level, AI Threat, Threat
        // Direction, weapon boxes seen, dodging, stamina). Read only; changes nothing in the game.
        double dev_ai_threat_log = 0.0;
        // Log the frame's order (his posed skeleton's animation, the hold, his visible body's copy, the view) and his drawn
        // hand against the held item's grip at the view (1 = on).
        int dev_order_probe = 0;
        // Log every hit of a held weapon on a person ("Stab:" lines): the game's own impulse, tip
        // alignment, cutting rate, rubber-band and stick state, and the controller's speed along the
        // blade. Read only; changes nothing in the game.
        bool stab_log = true;
        // Hit vibration, Blade & Sorcery's way (defaults\bs_haptics.md): every weapon, shield or fist
        // hit plays B&S's hit-sound envelopes on the controllers, sized by the contact speed (and,
        // for a blow taken on a held item, the game's own impulse). This is the overall strength
        // (0 off, 1 as B&S).
        double hit_buzz = 1.0;
        // B&S's scrape ticks while a contact slides (0.8 per 2 cm), x this (0 off).
        double hit_buzz_scrape = 1.0;
        // B&S makes no buzz for a blade on plate armour; 1 = give it the metal-on-metal layer.
        bool hit_buzz_blade_on_plate = true;
        // 1 = a weapon's own parts hitting each other (flail head on its haft) never buzz.
        bool hit_buzz_ignore_self = true;
        // The game's impulse (kg cm/s) that counts as a full-strength blow on a held item.
        double hit_buzz_impulse_full = 3000.0;
        // Hits under this intensity (0..1 of B&S's speed range) are touch, not hits: no buzz.
        double hit_buzz_min_intensity = 0.05;
        // An open hand, forearm or arm on a person buzzes only when it strikes this fast (m/s,
        // against him at the contact).
        double hit_buzz_limb_min_ms = 3.0;
        // Swing whoosh, B&S's WhooshPoint ported whole (Matthew 2026-11-25): every unsheathed weapon's
        // whoosh is one loop whose volume follows intensity = Lerp(intensity, InverseLerp(min, max, speed of
        // its tip through the world), dampening), B&S's effect curve (0.66 -> 0.26, 1 -> 0.6), no one-shots.
        // Defaults = B&S's median weapon (3-14 m/s, dampening 0.1, updated every 2nd frame at 90 fps).
        // Off = the game's own whoosh (one-shots and its air loop).
        bool whoosh_bs = true;
        double whoosh_bs_min_speed = 3.0;  // m/s: silent below
        double whoosh_bs_max_speed = 14.0; // m/s: full intensity
        double whoosh_bs_dampening = 0.1;  // share of the way to the new intensity per B&S update
        double whoosh_bs_update_hz = 45.0; // B&S updates a point every 2nd frame
        // x B&S's curve volume on the game's whoosh loop. B&S's curve tops out at 0.6 of its own mixer; the game's loop
        // ran to 1.0 for its own full whoosh, so 1/0.6 makes B&S's full whoosh the game's full whoosh (same curve shape).
        double whoosh_volume = 1.6667;
        // "Whoosh:" lines every 0.5 s while a held weapon's whoosh point moves faster than whoosh_log_min_speed (cm/s) or it sounds.
        bool whoosh_log = true;
        double whoosh_log_min_speed = 300.0;
        // Matthew 2026-12-06: "I swing, a whoosh plays. No other whooshing. The faster I swing, the louder."
        // 1 = one whoosh per swing (the game's own Woosh_Blunt/Sharp one-shots, which this mod plays itself), no
        // air loop at all (the loop above whooshed softly whenever the tip moved: walking, turning, holding).
        // The swing is the weapon tip's speed relative to its holder (his body, in his body's own frame: walking,
        // turning and stair steps don't count), smoothed over whoosh_swing_smooth_s. It plays at the swing's
        // peak once that passes whoosh_swing_min_speed, louder up to whoosh_swing_full_speed, and plays again
        // only after the speed falls under whoosh_swing_rearm x min. 0 = the B&S loop above (whoosh_bs).
        bool whoosh_swing = true;
        double whoosh_swing_min_speed = 4.0;   // m/s at the tip, relative to the holder
        double whoosh_swing_full_speed = 12.0; // m/s: full volume
        double whoosh_swing_rearm = 0.5;       // x min speed: the swing is over below this
        double whoosh_swing_smooth_s = 0.04;   // time constant of the tip-velocity smoothing (cancels one-tick jolts)
        double whoosh_swing_min_gap_s = 0.25;  // at least this long between two whooshes of one weapon
        double whoosh_swing_volume = 1.0;      // volume at full speed
        double whoosh_swing_min_volume = 0.2;  // volume of a swing just over the min speed
        bool whoosh_swing_others = true;       // other Willies' swings whoosh the same way (0 = only yours)
        // Log every hit buzz ("Hit buzz:" lines).
        bool hit_buzz_log = true;
        // Every this many seconds a "Perf:" line: frame rate, the mod's own time per frame by part, and
        // how many objects, actors and simulating bodies the game has (0 = off).
        double perf_log_seconds = 10.0;
        // Every this many seconds a "Strength: training:" line: his strength (Muscle Rate), the growth the
        // game has banked (Muscle Growth Due) and every input to it (0 = off).
        double strength_log_seconds = 10.0;
        // Troubleshooting: time every Blueprint call the game makes on its main thread, per class and
        // function ("Perf events" lines with each Perf line). Costs about 1 ms a frame in big fights.
        bool perf_events = false;
        // Troubleshooting: sample the game thread's stack ~1000 times a second ("Perf sample" lines,
        // logs\perf_samples.tsv). Read live; the sampling thread starts on first use.
        bool perf_sample = false;
        // Troubleshooting: time Willie's event graph (his tick) by bytecode segment ("Perf segments"
        // lines, logs\perf_segments.tsv),.
        bool perf_bp_segments = false;
        // "CPU" lines with each Perf line: the processor's cores, how busy each CPU was, and the game, render and RHI
        // threads' CPU time, priority, allowed cores and the CPUs they ran on (cpu_threads.cpp; own low-priority thread).
        bool cpu_log = true;
        // With the CPU lines, every other engine thread by name (task workers, audio, physics...).
        bool cpu_log_all = true;
        // Where the busy engine threads run: 0 = where the engine puts them; 1 = the render thread on a free fast
        // physical core of its own; 2 = the game thread and the RHI thread each on their own free fast core too.
        // Read live; 0 puts every moved thread back.
        int cpu_place = 0;
        // With cpu_place, keep the engine's task workers off the cores given to those threads.
        bool cpu_place_workers_off = true;
        // Opt the game out of Windows power throttling (EcoQoS), which can slow a process whose window is not in
        // front (the headset game's desktop window often isn't) and park it on efficient cores.
        bool cpu_no_throttle = false;
        // 1 = your character's head (and hair) is not drawn in your own view while you look out of
        // it; it still casts its shadow and is there for the game (hits, other characters). Helmets
        // and other headwear stay visible.
        bool hide_own_head = true;
        // Your worn helmet in your own view. 0 = Realistic: drawn, it blocks your view like a real one
        // and you look out through its eye slits. 1 = Invisible: everything worn on your head is not
        // drawn in your view (Blade & Sorcery's rule). 2 = see-through (faded, helmet_fade_*) and
        // 3 = clear window (parts within helmet_window_cm of your eyes not drawn): middle-ground
        // candidates. Others always see it and it always protects you.
        int helmet_view = 0;
        double helmet_window_cm = 7.0;
        // 1 = each of your eyes sees your worn helmet lined up on that eye. The eye slits are cut 2-4 cm in
        // front of the eyes, and your eyes are 6-7 cm apart: drawn as one object, each eye saw the slits
        // from 3.5 cm off centre, so the two views crossed into an X (closed sallet: the eyes shared 1.6 %
        // of the view, 32 % showed to one eye only; Matthew 2026-12-26). Drawn for each eye, both see the
        // opening as from the middle of his face and it fuses into one. helmet_view 0 and 3.
        bool helmet_eyes_lined = true;
        // Raise and lower your visor by hand: squeeze the grip with an empty hand on the front of your
        // visor and lift it (or push it down); it stays where you leave it. visor_grab_cm: how near the
        // visor's front your palm must be. Most it opens: sallet visors visor_max_deg_sallet (the game's
        // own BP_Armor_Master "Visor Max Open", 50), armet visors visor_max_deg_armet (the game has none).
        bool visor_raise = true;
        double visor_grab_cm = 12.0;
        double visor_max_deg_sallet = 50.0;
        double visor_max_deg_armet = 90.0;
        // helmet_view 2: your helmet faded in your view (an only-you-see copy drawn with a translucent
        // material the game ships). helmet_fade_see_through 0 = solid, 1 = invisible. The material has
        // no colour texture: helmet_fade_tint is the metal colour "r,g,b" (0-1).
        double helmet_fade_see_through = 0.5;
        // Which head pieces helmet_view 2 fades: those in front of your eyes (built-in list measured
        // from the meshes: helmet_fade_face.md). Comma lists of mesh names to always / never fade.
        std::string helmet_fade_always = "";
        std::string helmet_fade_never = "";
        std::string helmet_fade_tint = "0.55,0.55,0.58";
        double helmet_fade_metallic = 1.0;
        double helmet_fade_roughness = 0.35;
        std::string helmet_fade_material = "/DatasmithContent/Materials/StdTranslucent/M_StdTranslucent.M_StdTranslucent";
        // The gore skeleton under his skin (skull, jaw, teeth, throat) would show from inside the
        // hidden head: it is hidden from this bone up. Empty = not hidden. Wounds elsewhere still
        // show their bones.
        std::string hide_own_gore_from = "neck_01";
        // 1 = hits on your posed body hurt you as in the flat game. The game's Get Damage only counts
        // Health, Consciousness, Bleeding and Force Death when the victim's head body simulates
        // physics (Root Mesh, Get Damage); the posed body does not, so without this the
        // player only lost limb health and could die only by losing his head.
        bool player_takes_damage = true;
        // 1 = your posed body bumping into a person counts by how fast it moves into him, as a
        // simulated body would. The posed body is kinematic: when it sinks into a Willie the physics
        // pushes him out with an impulse set by how deep it went, not how fast (the game caps it at
        // 1500 standing), and his body-hit block passes any contact of
        // your arm, hand, calf or foot ('Beig Hit By Limbs') to Deal Complex Damage with that impulse:
        // walking slowly into him knocked his consciousness down (Matthew 2026-11-21). With this the
        // contact's impulse is at most reduced mass x closing speed (each side's body mass, your
        // contact body's x player_body_contact_mass_scale), the impulse a free body of that mass
        // would give; it is never raised. Both ways: him hitting your body too.
        bool player_body_contact_speed = true;
        double player_body_contact_mass_scale = 1.0;
        bool player_body_contact_log = true;
        // 1 = in that cap, a contact of your hand or forearm (a punch, slap or shove) counts at the tracked hand's speed
        // with hit_arm_mass_kg x your strength behind the part, as a flat Willie's simulated arm brings it; the posed
        // hand's own velocity is the pose snapping (Dec 8: closing median 70 cm/s while punching, hand hits 840 -> 46,
        // under the game's limb-hit gate of 100). 0 = the bare posed part (Nov 21 to Dec 8 behaviour).
        bool player_body_contact_arm = true;
        bool player_body_contact_held_free = true; // his body pressing into the Willie he holds does him no damage
        // 1 = a contact of your leg while the game's kick has it keeps the game's own impulse (the man kicked scores it by his
        // own rule, as a flat kick; the speed cap cut every kick to nothing, Dec 13 evening). 0 = the cap applies (posed part).
        bool player_body_contact_kick = true;
        // 1 = your thigh, calf, foot or ball touching another Willie carries no impulse (his hit event and
        // yours) unless a kick is running (yours or his): walking over a downed Willie, or into one, never
        // hurts him; only kicks do (Matthew 2026-12-08).
        bool player_legs_no_body_hits = true;
        // 1 = your own hung or strapped gear (belt/back slot items, a strapped pavise) hitting your posed body
        // carries no impulse: no footstep sounds or bumps from your own lantern swinging into your legs.
        bool player_own_gear_no_hits = true;
        // 1 = log hits on your foot/ball bones (what makes the game's footstep sounds): "Foot hit:" lines.
        bool player_foot_hit_log = true;
        // 1 = an item touching you (someone else's weapon, tool, a thrown thing) hurts by how fast it
        // comes into your body part, not by how hard your posed body squeezes it out (a passive
        // Willie's tongs pinned between you took your consciousness 95 -> 55 in 2 s). Real blows unchanged.
        bool player_item_contact_speed = true;
        // A foe weapon's blow keeps its own velocity as the flat game counts it; only the posed body's contact impulse is
        // swapped for a simulated body's (reduced mass x the weapon's speed into you).
        bool player_item_contact_weapon_velocity = true;
        // 1 = log every foe weapon touching you (flat or VR) as the game hands it over: "FoeBlade:" lines (part, edge/tip
        // alignment, cut, speed, impulse, the foe's distance). Read only.
        bool dev_foe_blade_log = true;
        // Wind-up (Matthew 2026-12-07: "a wrist flick shouldn't be enough to one tap any enemy"): your weapon's blow
        // counts by how far your arm carried it. The game hurts by Rigidity x max(weapon speed, contact impulse),
        // and a VR hand drives the weapon so hard that a flick of the wrist hits like a swing. The hit's speed and
        // impulse are x MRC(hand path over the last window_s, min_cm..full_cm -> min..1) (hand path = against
        // your body, so walking doesn't count). Stuck stabs and cuts already in him are not changed.
        bool weapon_windup = true;
        double weapon_windup_window_s = 0.3;
        double weapon_windup_min_cm = 5.0;
        double weapon_windup_full_cm = 60.0; // Matthew 12-07: his swings 70-150 cm, flicks 11-30 cm
        double weapon_windup_min = 0.15;
        bool weapon_windup_log = true;
        // 1 = blood from your own cut-off limb stays at the stump. The game sticks the fountain to a
        // bone of the cut-off limb, which it only hides; the posed body keeps moving that hidden
        // bone (hand to controller, head to headset), so the blood floated in mid-air.
        bool player_stump_blood = true;
        // Your own injuries, with the game's own limb values (Willie_BP; injuries.md). A leg counts as
        // bad for walking (injury_one_leg_speed) when its health is below injury_limb_health (the game's
        // own bone-break threshold, Get Damage: bones only break at limb health <= 25; a bone put back is
        // set to 25), or it is broken, dislocated or cut off (the game holds that limb's health at 0 then). 0 = off.
        bool injury_limbs = true;
        double injury_limb_health = 25.0;
        // One leg badly hurt: you walk at this share of your normal speed (stick walking).
        double injury_one_leg_speed = 0.7; // Matthew 2026-12-07: 30 % slower, not 50 %
        // Legs give way as in flat (thread fyu1tc, Matthew 2026-12-11: "if a leg gets cut off, that should knock you to the
        // ground like in flat screen"). Flat has no fall rule for legs: its body drops by physics (a cut leg's health 0 ->
        // tonus ~0.05, lower-leg bodies switched off, the capsule handles' hold halved; both legs broken/dislocated or the
        // back broken -> both tonus 0), then the tilt check sets Fallen. The posed VR body can't sag, so when one of those
        // happens (a leg cut off, both legs at the game's zero tonus, the back broken) the mod hands his body to the game
        // (physics on, the view on his head) and gives it back when the game has him up again: Fallen set and then cleared
        // (tilt under 15 deg after the game's own Get Up Rate, raised by moving the stick as flat's keys do). Not Fallen for
        // injury_fall_wait_s without a get-up = the game's body holds him up: posed again.
        // Leg health alone never drops you (flat with both legs at 5 health sags but stays up: round 2 legs_low).
        bool injury_leg_collapse = true;
        double injury_fall_wait_s = 12.0; // flat fell 4-9 s after a cut (round 2)
        double injury_held_pelvis_cm = 20.0; // "held him" only with his pelvis this close to its standing height
        // A broken, cut-off or badly hurt arm: the controller no longer moves it; it hangs and swings
        // from the shoulder and its hand lets go. (Dislocated without broken: it flops after your
        // controller, this lag, s, and this much sag, cm; normal Willies never get that flag.)
        double injury_dislocated_follow_s = 0.15;
        double injury_dislocated_sag_cm = 12.0;
        // Swing a broken arm back in, the game's own rule (his tick): while that
        // hand swings at Aim Swing Speed > 60 it calls Restore Bone(arm, MRC(speed, 60..90 -> 0..50)
        // x dt); at Dislocation State 0 the game clears Broken, sets health 25 and the joint "Motor".
        // The game gates it on "R/L Hand Active" (mouse buttons, always 0 in VR), so the mod makes the
        // call with your controller's speed (pose_swing_speed_lo..hi m/s -> 0..75, as the swing feed).
        bool injury_swing_relocate = true;
        // You die: the mod stops posing you, physics goes on and he falls as a ragdoll; the view stays
        // on his head (no fade).
        bool death_ragdoll = true;
        // Knocked out (Matthew 2026-12-10, overrides "the player is never knocked down" for this case): while the game has
        // him Asleep (its Fall Asleep at Consciousness Cap 0; awake again from its Wake Up Event) the mod stops posing you,
        // physics goes on and his own body goes limp as in the flat game (All Body Tonus 0), the view stays on his head and
        // walking is off. Posed from the headset again when he wakes.
        bool knockout_collapse = true;
        // Awake again, he stays down until the game has him off the ground (Fallen 0) or his All Body Tonus is back to this (0..100)
        // and he has some stamina (flat can't stand at 0 stamina).
        double knockout_getup_tonus = 50.0;
        // While knocked out the headset shows a very aggressive vignette (motion sickness while falling): darkness up to
        // knockout_vignette_max, none within knockout_clear_deg of straight ahead, full knockout_ramp_deg further out. It comes
        // in over knockout_fade_in_s and goes after he wakes over knockout_fade_out_s. On top of the game's own blackout.
        double knockout_vignette_max = 1.0;
        double knockout_clear_deg = 6.0;
        double knockout_ramp_deg = 10.0;
        double knockout_fade_in_s = 0.2;
        double knockout_fade_out_s = 1.5;
        // Foes push you like the flat game (Matthew 2026-12-11; 0 = the old way: only your walking moves you). A foe's
        // kick, shove or blow pushes a pretend flat body (his Body Mass, else knock_body_kg) by the impulse it brings
        // (x knock_body_scale for bodies, x knock_item_scale for weapons and thrown things); the LowerBody handle's
        // spring (knock_spring per s^2, knock_damp per s) pulls it back, and the game's own leash (Capsule Max
        // Dislocation round body + the game's Pain Stumble and Stumble Direction when knock_stumbles) moves your
        // capsule, so your view, after it. knock_max_cm caps the body's lag; knock_log writes "Shove:" lines.
        bool knock_on = true;
        double knock_body_scale = 1.0;
        double knock_item_scale = 1.0;
        double knock_body_kg = 0.0;
        double knock_spring = 100.0;
        double knock_damp = 20.0;
        double knock_max_cm = 150.0;
        bool knock_stumbles = true;
        bool knock_log = true;
    };

    // The headset's blackout vignette: how dark (black, 0..1, capped at max) and between which angles from straight ahead
    // it comes in (none inside clear_deg, full from full_deg). From the game's blackout (BLACK alpha, < 0 = not known) and the
    // knocked-out share ko (0..1), which moves the shape toward knockout_* and darkens it to at least ko.
    struct BlackoutShape
    {
        double black = 0.0, max = 0.0, clear_deg = 0.0, full_deg = 0.0;
    };
    inline BlackoutShape blackout_shape(const Config& c, double game_black, double ko)
    {
        ko = std::clamp(ko, 0.0, 1.0);
        auto mix = [ko](double a, double b) { return a + (b - a) * ko; };
        double clear0 = std::clamp(c.hud_black_clear_deg, 0.0, 80.0), full0 = std::clamp(clear0 + (std::max)(c.hud_black_ramp_deg, 0.5), 0.0, 85.0);
        double clear1 = std::clamp(c.knockout_clear_deg, 0.0, 80.0), full1 = std::clamp(clear1 + (std::max)(c.knockout_ramp_deg, 0.5), 0.0, 85.0);
        BlackoutShape b;
        b.black = (std::max)(std::clamp(game_black, 0.0, 1.0), ko);
        b.max = mix(std::clamp(c.hud_black_max, 0.0, 1.0), std::clamp(c.knockout_vignette_max, 0.0, 1.0));
        b.clear_deg = mix(clear0, clear1);
        b.full_deg = (std::max)(b.clear_deg + 0.5, mix(full0, full1));
        return b;
    }

    // The current settings: a reference to a copy that is never changed or freed (a reload makes a new
    // one), so reading a field is free and a reference stays good. Copy it (Config c = config()) only
    // to change values locally.
    const Config& config();
    // How many times config() was called since the start (Perf: lines).
    uint64_t config_reads();
    // Loads the file, writing a default one if it is missing. Returns true if values changed.
    bool config_reload_if_changed(bool force = false);
    void config_set(const std::string& key, const std::string& value);
} // namespace hsvr
