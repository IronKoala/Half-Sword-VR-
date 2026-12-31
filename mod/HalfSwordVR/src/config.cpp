#include "config.hpp"

#include "log.hpp"

#include <windows.h>

#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <cstring>
#include <atomic>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace hsvr
{
    static std::mutex g_cfg_mutex;
    // The settings as last loaded, never changed in place: a reload makes a new copy and points at it,
    // and every earlier copy is kept (a few KB each, one per edit of the ini), so a reference a caller
    // took stays good. config() was a locked copy of all ~900 settings on every call, and the mod called
    // it hundreds of times a frame (one per hsvr::config().x read in the hooks) - measured Dec 11 2026.
    static std::vector<std::unique_ptr<const Config>> g_cfg_kept;
    static std::atomic<const Config*> g_cfg_now{nullptr};
    static const Config& cfg_default()
    {
        static const Config d;
        return d;
    }
    static FILETIME g_cfg_time{};
    static double g_last_check = -100.0;

    static std::wstring ini_path()
    {
        return mod_dir() + L"HalfSwordVR.ini";
    }

    static std::string trim(const std::string& s)
    {
        size_t a = s.find_first_not_of(" \t\r\n");
        if (a == std::string::npos) return {};
        size_t b = s.find_last_not_of(" \t\r\n");
        return s.substr(a, b - a + 1);
    }

    static void write_default_file()
    {
        FILE* f = _wfopen(ini_path().c_str(), L"w");
        if (!f) return;
        Config d;
        fprintf(f,
                "; Half Sword VR settings. Edit and save; the mod re-reads this file while the game runs.\n"
                "enabled=%d\n"
                "; 1 = VR and the mod only when SteamVR is already running as the game starts; otherwise the game\n"
                "; plays flat as if the mod weren't there. 0 = always start VR (opens SteamVR if it is closed).\n"
                "vr_auto=%d\n"
                "vr_auto_processes=%s\n"
                "; Per-eye resolution as a fraction of what the headset asks for (1.0 = full).\n"
                "render_scale=%.2f\n"
                "world_scale=%.2f\n"
                "; head = view from the character's head, camera = the game's own camera position.\n"
                "anchor=%s\n"
                "head_bone=%s\n"
                "; Straight ahead follows: aim (where you aim with the mouse) or camera (the game's camera).\n"
                "heading=%s\n"
                "eye_forward_cm=%.1f\n"
                "eye_up_cm=%.1f\n"
                "anchor_smoothing=%.3f\n"
                "near_clip_cm=%.1f\n"
                "gamma_mode=%d\n"
                "ui_panel=%d\n"
                "; The game's HUD during play (pain, blood, heat, cold, limb splats): 1 = laid over the eyes as flat shows it, 0 = not shown.\n"
                "; The panel itself shows only while a menu is up (the menu-panel key puts it up during play too).\n"
                "hud_vignette=%d\n"
                "ui_distance_m=%.2f\n"
                "ui_width_m=%.2f\n"
                "ui_height_offset_m=%.2f\n"
                "; Opacity of menus/HUD on the panel = brightness x ui_opacity_gain.\n"
                "ui_opacity_gain=%.1f\n"
                "; Dark sheet behind the panel while a menu is up: 0 = none, 1 = solid.\n"
                "ui_menu_backdrop=%.2f\n"
                "; 1 = also use the window's own alpha for the panel (coarse; off by default).\n"
                "ui_use_alpha=%d\n"
                "; Show the left eye's picture in the game window on the monitor.\n"
                "mirror_window=%d\n"
                "; Keys are Windows virtual key codes: 0x24 = Home (recenter), 0x23 = End (show/hide menu panel),\n"
                "; 0x2D = Insert (switch between first-person and the game's own third-person camera).\n"
                "recenter_key=0x%X\n"
                "toggle_ui_key=0x%X\n"
                "toggle_view_key=0x%X\n"
                "; 0x22 = Page Down: flip between full-resolution mode and the fallback while playing.\n"
                "toggle_mode_key=0x%X\n"
                "; Head positions older than this many finished pictures are not used (2 is right for this game; -1 = off).\n"
                "pose_max_age=%d\n"
                "; 1 = full headset resolution with menus on a floating panel, 0 = fallback through the game window.\n"
                "separate_render_target=%d\n"
                "; Picture tuning (-1 = leave the game's own value): sharpen 0 to 1, screen_percentage 50 to 100.\n"
                "sharpen=%.2f\n"
                "screen_percentage=%.0f\n"
                "; Extra engine console commands, separated by semicolons (for tuning; normally empty).\n"
                "extra_commands=%s\n"
                "; 1 = keep the clouds behind buildings in both eyes (works around an engine fault).\n"
                "fix_clouds=%d\n"
                "; Which cloud mode replaces the faulty one: 2 (thin far things stay clean) or 0.\n"
                "cloud_mode=%d\n"
                "; Bounce lighting: one light sample per this many pixels. The game uses 64, which flickers\n"
                "; in the headset. 32 = twice as dense, 16 = four times, 8 = eight times (each slower), 0 = leave the game's value.\n"
                "light_samples=%d\n"
                "; 1 = keep the game at normal speed while the headset is asleep.\n"
                "idle_helper=%d\n"
                "log_poses=%d\n"
                "; Record in the log what the keyboard, mouse pointer and any gamepad are doing.\n"
                "log_input=%d\n"
                "; Save troubleshooting pictures every this many seconds into the captures folder (0 = off).\n"
                "capture_seconds=%.0f\n"
                "stereo_slot_offset=%d\n"
                "dev_fake_headset=%d\n",
                d.enabled, d.vr_auto, d.vr_auto_processes.c_str(), d.render_scale, d.world_scale, d.anchor.c_str(), d.head_bone.c_str(), d.heading.c_str(),
                d.eye_forward_cm, d.eye_up_cm, d.anchor_smoothing, d.near_clip_cm, d.gamma_mode, d.ui_panel, d.hud_vignette,
                d.ui_distance_m, d.ui_width_m, d.ui_height_offset_m, d.ui_opacity_gain, d.ui_menu_backdrop, d.ui_use_alpha, d.mirror_window, (unsigned)d.recenter_key, (unsigned)d.toggle_ui_key, (unsigned)d.toggle_view_key, (unsigned)d.toggle_mode_key,
                d.pose_max_age, d.separate_render_target, d.sharpen, d.screen_percentage, d.extra_commands.c_str(), d.fix_clouds, d.cloud_mode, d.light_samples, d.idle_helper, d.log_poses, d.log_input, d.capture_seconds, d.stereo_slot_offset, d.dev_fake_headset);
        fprintf(f,
                "; Controllers: write their positions and buttons to the log once a second.\n"
                "log_controllers=%d\n"
                "hand_bone_left=%s\n"
                "hand_bone_right=%s\n"
                "; 1 = short buzz when a trigger is pulled all the way (vibration check).\n"
                "haptics_test=%d\n",
                d.log_controllers, d.hand_bone_left.c_str(), d.hand_bone_right.c_str(), d.haptics_test);
        fclose(f);
    }

    // The key on an ini line ("" for comments, section headers and blank lines).
    static std::string line_key(const std::string& line)
    {
        std::string t = trim(line);
        if (t.empty() || t[0] == ';' || t[0] == '#' || t[0] == '[') return {};
        size_t eq = t.find('=');
        return eq == std::string::npos ? std::string() : trim(t.substr(0, eq));
    }

    struct MissingSetting
    {
        std::string key;
        std::string line;  // key=default
        std::string after; // the setting it goes under ("" = none in the file)
    };

    // Puts each missing setting on the line after the setting it follows in the reading order (its
    // last line, as the last one counts), so it lands in that setting's section. One with nothing
    // to follow goes at the end, under a note, as before.
    static void add_missing_settings(const std::vector<MissingSetting>& missing)
    {
        std::vector<std::string> lines;
        if (FILE* f = _wfopen(ini_path().c_str(), L"r"))
        {
            char chunk[512];
            std::string line;
            while (fgets(chunk, sizeof(chunk), f))
            {
                line += chunk;
                if (line.back() != '\n') continue;
                lines.push_back(line);
                line.clear();
            }
            if (!line.empty()) lines.push_back(line + "\n");
            fclose(f);
        }
        else
            return;
        std::vector<std::string> tail;
        int placed = 0;
        for (const MissingSetting& m : missing)
        {
            bool found = false;
            size_t at = 0;
            if (!m.after.empty())
                for (size_t i = lines.size(); i-- > 0;)
                    if (line_key(lines[i]) == m.after)
                    {
                        found = true;
                        at = i + 1;
                        break;
                    }
            if (!found)
            {
                tail.push_back(m.line + "\n");
                continue;
            }
            lines.insert(lines.begin() + (std::ptrdiff_t)at, m.line + "\n");
            ++placed;
        }
        if (!tail.empty())
        {
            lines.push_back("\n; Added by HalfSwordVR: settings from a newer version, at their defaults (see the docs for what each does).\n");
            lines.insert(lines.end(), tail.begin(), tail.end());
        }
        if (FILE* out = _wfopen(ini_path().c_str(), L"w"))
        {
            for (const std::string& l : lines) std::fputs(l.c_str(), out);
            fclose(out);
            HSVR_LOG("Settings: added %d new settings to the ini at their defaults (%d next to their section, %d at the end)",
                     (int)missing.size(), placed, (int)tail.size());
        }
    }

    // Writes one setting into the ini (replacing its line, or adding it), for values the mod measures
    // itself (your arm length). The 1 s reload then picks it up.
    void config_set(const std::string& key, const std::string& value)
    {
        std::vector<std::string> lines;
        bool found = false;
        if (FILE* f = _wfopen(ini_path().c_str(), L"r"))
        {
            char chunk[512];
            std::string line;
            while (fgets(chunk, sizeof(chunk), f))
            {
                line += chunk;
                if (line.back() != '\n') continue;
                std::string t = trim(line);
                size_t eq = t.find('=');
                if (!found && eq != std::string::npos && trim(t.substr(0, eq)) == key)
                {
                    line = key + "=" + value + "\n";
                    found = true;
                }
                lines.push_back(line);
                line.clear();
            }
            if (!line.empty()) lines.push_back(line + "\n");
            fclose(f);
        }
        if (!found) lines.push_back(key + "=" + value + "\n");
        if (FILE* out = _wfopen(ini_path().c_str(), L"w"))
        {
            for (const std::string& l : lines) std::fputs(l.c_str(), out);
            fclose(out);
        }
        HSVR_LOG("Settings: %s set to %s", key.c_str(), value.c_str());
    }

    static std::atomic<uint64_t> g_cfg_reads{0};
    uint64_t config_reads() { return g_cfg_reads.load(std::memory_order_relaxed); }
    const Config& config()
    {
        g_cfg_reads.fetch_add(1, std::memory_order_relaxed);
        const Config* c = g_cfg_now.load(std::memory_order_acquire);
        return c ? *c : cfg_default();
    }

    bool config_reload_if_changed(bool force)
    {
        double t = now_seconds();
        {
            std::lock_guard<std::mutex> lock(g_cfg_mutex);
            if (!force && t - g_last_check < 1.0) return false;
            g_last_check = t;
        }
        WIN32_FILE_ATTRIBUTE_DATA info{};
        if (!GetFileAttributesExW(ini_path().c_str(), GetFileExInfoStandard, &info))
        {
            write_default_file();
            if (!GetFileAttributesExW(ini_path().c_str(), GetFileExInfoStandard, &info)) return false;
        }
        {
            std::lock_guard<std::mutex> lock(g_cfg_mutex);
            if (!force && CompareFileTime(&info.ftLastWriteTime, &g_cfg_time) == 0) return false;
            g_cfg_time = info.ftLastWriteTime;
        }
        FILE* f = _wfopen(ini_path().c_str(), L"r");
        if (!f) return false;
        std::map<std::string, std::string> kv;
        // Lines of any length (a dev_script can be long): read in pieces up to the end of the line.
        char chunk[512];
        std::string line;
        bool more = true;
        while (more)
        {
            line.clear();
            more = false;
            while (fgets(chunk, sizeof(chunk), f))
            {
                more = true;
                line += chunk;
                if (!line.empty() && line.back() == '\n') break;
            }
            if (!more) break;
            std::string s = trim(line);
            if (s.empty() || s[0] == ';' || s[0] == '#' || s[0] == '[') continue;
            size_t eq = s.find('=');
            if (eq == std::string::npos) continue;
            kv[trim(s.substr(0, eq))] = trim(s.substr(eq + 1));
        }
        fclose(f);

        Config c;
        // Settings added in newer versions are missing from an older file: they get added at their
        // defaults (test switches, dev_*, are left out), so every setting can be found in the file.
        // Each goes in right under the setting read just before it below (the one that is in the file),
        // so it lands in that setting's section of the organized ini: read a new setting next to the
        // ones it belongs with.
        std::vector<MissingSetting> missing;
        std::string last_in_file;
        auto note_missing = [&](const char* key, const std::string& value) {
            if (kv.find(key) != kv.end())
            {
                last_in_file = key;
                return;
            }
            if (std::strncmp(key, "dev_", 4) == 0) return;
            for (const MissingSetting& m : missing)
                if (m.key == key) return;
            missing.push_back({key, std::string(key) + "=" + value, last_in_file});
            last_in_file = key;
        };
        auto num = [&](const char* key, double& out) {
            auto it = kv.find(key);
            if (it != kv.end() && !it->second.empty()) out = strtod(it->second.c_str(), nullptr);
            char v[64];
            std::snprintf(v, sizeof(v), "%g", out);
            note_missing(key, v);
        };
        auto integer = [&](const char* key, int& out) {
            auto it = kv.find(key);
            if (it != kv.end() && !it->second.empty()) out = (int)strtol(it->second.c_str(), nullptr, 0);
            note_missing(key, std::to_string(out));
        };
        auto flag = [&](const char* key, bool& out) {
            int v = out ? 1 : 0;
            integer(key, v);
            out = v != 0;
        };
        auto text = [&](const char* key, std::string& out) {
            auto it = kv.find(key);
            if (it != kv.end() && !it->second.empty()) out = it->second;
            note_missing(key, out);
        };
        flag("enabled", c.enabled);
        integer("vr_auto", c.vr_auto);
        text("vr_auto_processes", c.vr_auto_processes);
        flag("xr_api_layers", c.xr_api_layers);
        text("xr_api_layers_skip", c.xr_api_layers_skip);
        flag("xr_bundled_layers", c.xr_bundled_layers);
        flag("xr_depth", c.xr_depth);
        flag("xr_frame_synthesis", c.xr_frame_synthesis);
        flag("xr_frame_synthesis_relaxed", c.xr_frame_synthesis_relaxed);
        flag("xr_pace_hold_late", c.xr_pace_hold_late);
        {
            // Older name: only read when it is in the file, never added.
            auto it = kv.find("require_steamvr_running");
            if (it != kv.end() && !it->second.empty()) c.require_steamvr_running = strtol(it->second.c_str(), nullptr, 0) != 0;
        }
        flag("game_build_check", c.game_build_check);
        num("game_build_warning_s", c.game_build_warning_s);
        num("game_build_note_cm", c.game_build_note_cm);
        num("game_build_note_down_deg", c.game_build_note_down_deg);
        text("game_builds_known", c.game_builds_known);
        num("render_scale", c.render_scale);
        num("world_scale", c.world_scale);
        text("anchor", c.anchor);
        text("head_bone", c.head_bone);
        text("heading", c.heading);
        num("eye_forward_cm", c.eye_forward_cm);
        num("eye_up_cm", c.eye_up_cm);
        flag("view_height_from_standing", c.view_height_from_standing);
        num("view_height_hold_s", c.view_height_hold_s);
        num("view_height_steady_cm", c.view_height_steady_cm);
        num("view_height_level_deg", c.view_height_level_deg);
        num("view_height_ease_cms", c.view_height_ease_cms);
        num("anchor_smoothing", c.anchor_smoothing);
        flag("tracking_current_anchor", c.tracking_current_anchor);
        flag("anchor_room_unsmoothed", c.anchor_room_unsmoothed);
        num("near_clip_cm", c.near_clip_cm);
        integer("gamma_mode", c.gamma_mode);
        flag("ui_panel", c.ui_panel);
        flag("hud_vignette", c.hud_vignette);
        num("hud_picture_deg", c.hud_picture_deg);
        num("hud_picture_deg_v", c.hud_picture_deg_v);
        flag("hud_window_8bit", c.hud_window_8bit);
        num("hud_black_max", c.hud_black_max);
        num("hud_black_clear_deg", c.hud_black_clear_deg);
        num("hud_black_ramp_deg", c.hud_black_ramp_deg);
        flag("ui_pointer", c.ui_pointer);
        flag("menu_buttons", c.menu_buttons);
        flag("ui_panel_at_view", c.ui_panel_at_view);
        text("ui_panel_widgets", c.ui_panel_widgets);
        num("ui_distance_m", c.ui_distance_m);
        num("ui_width_m", c.ui_width_m);
        num("ui_height_offset_m", c.ui_height_offset_m);
        num("ui_opacity_gain", c.ui_opacity_gain);
        num("ui_menu_backdrop", c.ui_menu_backdrop);
        flag("ui_use_alpha", c.ui_use_alpha);
        flag("mirror_window", c.mirror_window);
        integer("mirror_view", c.mirror_view);
        num("mirror_aspect", c.mirror_aspect);
        text("mirror_window_res", c.mirror_window_res);
        flag("mouse_clip_window", c.mouse_clip_window);
        num("mirror_fov_deg", c.mirror_fov_deg);
        num("mirror_smooth_s", c.mirror_smooth_s);
        flag("mirror_level", c.mirror_level);
        integer("recenter_key", c.recenter_key);
        integer("toggle_ui_key", c.toggle_ui_key);
        integer("toggle_view_key", c.toggle_view_key);
        integer("toggle_mode_key", c.toggle_mode_key);
        integer("pose_max_age", c.pose_max_age);
        flag("separate_render_target", c.separate_render_target);
        num("sharpen", c.sharpen);
        num("screen_percentage", c.screen_percentage);
        flag("vr_dlss", c.vr_dlss);
        text("extra_commands", c.extra_commands);
        flag("fix_clouds", c.fix_clouds);
        integer("cloud_mode", c.cloud_mode);
        integer("light_samples", c.light_samples);
        flag("wipe_standins", c.wipe_standins);
        flag("log_sliders", c.log_sliders);
        flag("idle_helper", c.idle_helper);
        flag("log_poses", c.log_poses);
        flag("log_input", c.log_input);
        num("capture_seconds", c.capture_seconds);
        flag("capture_menus_only", c.capture_menus_only);
        integer("stereo_slot_offset", c.stereo_slot_offset);
        integer("cpu_place", c.cpu_place);
        flag("cpu_place_workers_off", c.cpu_place_workers_off);
        flag("cpu_no_throttle", c.cpu_no_throttle);
        flag("dev_fake_headset", c.dev_fake_headset);
        flag("dev_grab_wait_reel", c.dev_grab_wait_reel);
        flag("dev_grab_flat_no_stretch", c.dev_grab_flat_no_stretch);
        flag("dev_fake_still", c.dev_fake_still);
        flag("dev_fake_depth", c.dev_fake_depth);
        flag("dev_build_forget_builtin", c.dev_build_forget_builtin);
        text("dev_build_game_root", c.dev_build_game_root);
        flag("dev_overswing", c.dev_overswing);
        flag("dev_inertia_probe", c.dev_inertia_probe);
        num("dev_fake_yaw", c.dev_fake_yaw);
        num("dev_fake_pitch", c.dev_fake_pitch);
        num("dev_fake_scale", c.dev_fake_scale);
        text("dev_script", c.dev_script);
        flag("test_room", c.test_room);
        flag("test_room_button", c.test_room_button);
        text("test_room_map", c.test_room_map);
        flag("test_room_blackout", c.test_room_blackout);
        flag("test_room_books", c.test_room_books);
        flag("test_room_wall_layout", c.test_room_wall_layout);
        flag("test_room_freeze_props", c.test_room_freeze_props);
        num("test_room_book_light", c.test_room_book_light);
        num("test_room_fight_x", c.test_room_fight_x);
        num("test_room_fight_y", c.test_room_fight_y);
        integer("test_room_foes", c.test_room_foes);
        integer("test_room_tier", c.test_room_tier);
        integer("test_room_weapon_tier", c.test_room_weapon_tier);
        flag("test_room_respawn", c.test_room_respawn);
        num("test_room_respawn_seconds", c.test_room_respawn_seconds);
        num("test_room_despawn_seconds", c.test_room_despawn_seconds);
        integer("test_room_crossbow", c.test_room_crossbow);
        flag("log_controllers", c.log_controllers);
        text("hand_bone_left", c.hand_bone_left);
        text("hand_bone_right", c.hand_bone_right);
        flag("haptics_test", c.haptics_test);
        flag("log_body", c.log_body);
        flag("dev_pose_probe", c.dev_pose_probe);
        text("dev_pose_bone", c.dev_pose_bone);
        num("dev_pose_pitch", c.dev_pose_pitch);
        num("dev_pose_yaw", c.dev_pose_yaw);
        num("dev_pose_roll", c.dev_pose_roll);
        flag("pose_body", c.pose_body);
        flag("pose_head", c.pose_head);
        flag("pose_head_lock", c.pose_head_lock);
        num("pose_room_neck_base_cm", c.pose_room_neck_base_cm);
        flag("pose_no_uro", c.pose_no_uro);
        flag("pose_helmet_late", c.pose_helmet_late);
        flag("pose_mesh_after_driver", c.pose_mesh_after_driver);
        flag("pose_arms", c.pose_arms);
        flag("pose_arm_chest_frame", c.pose_arm_chest_frame);
        num("pose_elbow_wrist_weight", c.pose_elbow_wrist_weight);
        num("pose_elbow_wrist_flex_deg", c.pose_elbow_wrist_flex_deg);
        num("pose_elbow_wrist_dev_a_deg", c.pose_elbow_wrist_dev_a_deg);
        num("pose_elbow_wrist_dev_b_deg", c.pose_elbow_wrist_dev_b_deg);
        num("pose_elbow_twist_weight", c.pose_elbow_twist_weight);
        num("pose_elbow_twist_deg", c.pose_elbow_twist_deg);
        num("pose_elbow_ribs_half_cm", c.pose_elbow_ribs_half_cm);
        num("pose_elbow_tuck_weight", c.pose_elbow_tuck_weight);
        flag("pose_follow_room", c.pose_follow_room);
        flag("pose_hold_capsule", c.pose_hold_capsule);
        flag("pose_capsule_no_push", c.pose_capsule_no_push);
        flag("pose_legs_pass_loose", c.pose_legs_pass_loose);
        flag("pose_shoulder_slot_on_chest", c.pose_shoulder_slot_on_chest);
        flag("pose_slot_anchor", c.pose_slot_anchor);
        flag("pose_slot_anchor_belt", c.pose_slot_anchor_belt);
        num("pose_stamina_still_m_s", c.pose_stamina_still_m_s);
        num("pose_legs_pass_loose_cm", c.pose_legs_pass_loose_cm);
        flag("pose_legs_pass_capsule_channel", c.pose_legs_pass_capsule_channel);
        flag("pose_body_turn", c.pose_body_turn);
        flag("pose_mouse_off_with_controllers", c.pose_mouse_off_with_controllers);
        text("input_mode", c.input_mode);
        num("input_kbm_quiet_s", c.input_kbm_quiet_s);
        integer("input_mode_key", c.input_mode_key);
        flag("input_kbm_mouse_pitch", c.input_kbm_mouse_pitch);
        num("pose_turn_dead_zone_deg", c.pose_turn_dead_zone_deg);
        num("pose_turn_speed_dps", c.pose_turn_speed_dps);
        num("pose_turn_max_deg", c.pose_turn_max_deg);
        flag("pose_turn_spawn_guard", c.pose_turn_spawn_guard);
        flag("pose_calib_body_facing", c.pose_calib_body_facing);
        flag("pose_stick_walk", c.pose_stick_walk);
        text("pose_move_relative", c.pose_move_relative);
        text("pose_stick_turn", c.pose_stick_turn);
        num("pose_stick_turn_dps", c.pose_stick_turn_dps);
        num("pose_snap_turn_deg", c.pose_snap_turn_deg);
        num("pose_stick_dead_zone", c.pose_stick_dead_zone);
        num("pose_move_walk_rate", c.pose_move_walk_rate);
        flag("pose_sprint", c.pose_sprint);
        num("pose_sprint_min_ms", c.pose_sprint_min_ms);
        num("pose_sprint_max_ms", c.pose_sprint_max_ms);
        num("pose_sprint_smoothing", c.pose_sprint_smoothing);
        num("pose_sprint_run_dot", c.pose_sprint_run_dot);
        integer("pose_sprint_mode", c.pose_sprint_mode);
        num("pose_sprint_release_s", c.pose_sprint_release_s);
        flag("pose_move_dir", c.pose_move_dir);
        flag("pose_move_weight", c.pose_move_weight);
        num("pose_move_weight_floor", c.pose_move_weight_floor);
        flag("pose_grip_spring", c.pose_grip_spring);
        flag("pose_grip_hold", c.pose_grip_hold);
        flag("pose_body_strength", c.pose_body_strength);
        num("pose_body_stamina_floor", c.pose_body_stamina_floor);
        num("pose_body_strength_min", c.pose_body_strength_min);
        num("pose_stamina_scale", c.pose_stamina_scale);
        flag("pose_stamina_game_rule", c.pose_stamina_game_rule);
        flag("pose_stamina_arm_cap", c.pose_stamina_arm_cap);
        flag("pose_stamina_rigid", c.pose_stamina_rigid);
        num("pose_stamina_cap_power", c.pose_stamina_cap_power);
        num("pose_stamina_gate", c.pose_stamina_gate);
        num("pose_stamina_fist_scale", c.pose_stamina_fist_scale);
        flag("pose_tier_weight", c.pose_tier_weight);
        num("pose_tier_weakest", c.pose_tier_weakest);
        num("pose_tier_drive_power", c.pose_tier_drive_power);
        num("pose_tier_stamina_gain", c.pose_tier_stamina_gain);
        num("pose_tier_stamina_power", c.pose_tier_stamina_power);
        flag("pose_no_lawnmower", c.pose_no_lawnmower);
        flag("pose_no_shiver", c.pose_no_shiver);
        flag("pose_vr_stance", c.pose_vr_stance);
        flag("foe_aim_weak_spots", c.foe_aim_weak_spots);
        flag("foe_aim_around_guard", c.foe_aim_around_guard);
        num("foe_aim_open_cm", c.foe_aim_open_cm);
        num("foe_aim_pull_undo", c.foe_aim_pull_undo);
        num("pose_vr_stance_deg", c.pose_vr_stance_deg);
        num("pose_vr_stance_still_cms", c.pose_vr_stance_still_cms);
        flag("pose_vr_blade_space_guard_off", c.pose_vr_blade_space_guard_off);
        flag("pose_vr_parry", c.pose_vr_parry);
        num("pose_vr_parry_cm", c.pose_vr_parry_cm);
        num("pose_vr_parry_cms", c.pose_vr_parry_cms);
        num("pose_vr_blade_space_cm", c.pose_vr_blade_space_cm);
        flag("pose_vr_blade_defend", c.pose_vr_blade_defend);
        flag("pose_vr_blade_defend_attack_free", c.pose_vr_blade_defend_attack_free);
        flag("foe_point_answers", c.foe_point_answers);
        num("foe_point_two_skill", c.foe_point_two_skill);
        num("foe_point_three_skill", c.foe_point_three_skill);
        num("foe_point_reach_cm", c.foe_point_reach_cm);
        num("foe_point_beat_s", c.foe_point_beat_s);
        num("foe_point_side_s", c.foe_point_side_s);
        num("foe_point_side_cm", c.foe_point_side_cm);
        num("foe_side_accel", c.foe_side_accel);
        num("foe_side_body_speed", c.foe_side_body_speed);
        num("foe_side_body_accel", c.foe_side_body_accel);
        num("foe_side_reask_s", c.foe_side_reask_s);
        flag("foe_point_beat_hands", c.foe_point_beat_hands);
        flag("foe_answers_cuts", c.foe_answers_cuts);
        flag("foe_hold_attack", c.foe_hold_attack);
        num("foe_reach_body_cm", c.foe_reach_body_cm);
        flag("foe_riposte_reach", c.foe_riposte_reach);
        num("foe_riposte_close_s", c.foe_riposte_close_s);
        flag("foe_press", c.foe_press);
        num("foe_press_idle_s", c.foe_press_idle_s);
        num("foe_press_open_s", c.foe_press_open_s);
        num("foe_press_low_cm", c.foe_press_low_cm);
        num("foe_press_gap_s", c.foe_press_gap_s);
        num("foe_press_combo", c.foe_press_combo);
        num("foe_hold_speed_min", c.foe_hold_speed_min);
        num("foe_hold_speed_max", c.foe_hold_speed_max);
        num("foe_hold_hurt_s", c.foe_hold_hurt_s);
        num("foe_back_step_cm", c.foe_back_step_cm);
        num("foe_back_step_rolls", c.foe_back_step_rolls);
        num("foe_riposte_block_chance", c.foe_riposte_block_chance);
        num("foe_blocked_recoil", c.foe_blocked_recoil);
        num("foe_blocked_abort", c.foe_blocked_abort);
        num("foe_recoil_s", c.foe_recoil_s);
        num("pose_vr_slip_chance", c.pose_vr_slip_chance);
        num("pose_vr_lean_parry_chance", c.pose_vr_lean_parry_chance);
        num("pose_vr_slip_s", c.pose_vr_slip_s);
        num("pose_vr_parry_chance", c.pose_vr_parry_chance);
        num("pose_vr_parry_aim_rate", c.pose_vr_parry_aim_rate);
        num("pose_vr_riposte_chance", c.pose_vr_riposte_chance);
        flag("foe_back_off", c.foe_back_off);
        num("foe_back_off_stamina", c.foe_back_off_stamina);
        num("foe_back_off_hit_health", c.foe_back_off_hit_health);
        num("foe_back_off_hit_s", c.foe_back_off_hit_s);
        num("foe_back_off_health", c.foe_back_off_health);
        num("foe_back_off_consciousness", c.foe_back_off_consciousness);
        num("foe_back_off_resume_stamina", c.foe_back_off_resume_stamina);
        num("foe_back_off_min_s", c.foe_back_off_min_s);
        num("foe_back_off_max_s", c.foe_back_off_max_s);
        num("foe_back_off_cooldown_s", c.foe_back_off_cooldown_s);
        num("pose_stamina_force_cap_n", c.pose_stamina_force_cap_n);
        num("pose_stamina_torque_cap_nm", c.pose_stamina_torque_cap_nm);
        flag("pose_hold_ignore_body", c.pose_hold_ignore_body);
        flag("pose_hold_self_collision", c.pose_hold_self_collision);
        flag("pose_free_joint_at_com", c.pose_free_joint_at_com);
        flag("pose_hold_solver_inertia", c.pose_hold_solver_inertia);
        flag("pose_hold_ignore_own_helmet", c.pose_hold_ignore_own_helmet);
        flag("hold_blocker_log", c.hold_blocker_log);
        flag("pose_hold_hand_on_weapon", c.pose_hold_hand_on_weapon);
        flag("pose_arm_solve_drawn_hand", c.pose_arm_solve_drawn_hand);
        num("pose_hold_blocked_from_cm", c.pose_hold_blocked_from_cm);
        flag("pose_hold_hand_follows", c.pose_hold_hand_follows);
        integer("pose_hold_hand_follows_predict", c.pose_hold_hand_follows_predict);
        num("pose_hold_follow_predict_max_cm", c.pose_hold_follow_predict_max_cm);
        num("pose_hold_follow_predict_smooth_s", c.pose_hold_follow_predict_smooth_s);
        flag("pose_hold_hand_follows_draw", c.pose_hold_hand_follows_draw);
        flag("pose_hold_joint", c.pose_hold_joint);
        flag("pose_hold_free_hand_collides", c.pose_hold_free_hand_collides);
        flag("pose_hold_free_arm_collides", c.pose_hold_free_arm_collides);
        num("pose_hold_release_ignore_s", c.pose_hold_release_ignore_s);
        num("pose_hold_release_clear_cm", c.pose_hold_release_clear_cm);
        flag("pose_hold_ignore_hand", c.pose_hold_ignore_hand);
        flag("pose_hold_block_offhand_search", c.pose_hold_block_offhand_search);
        flag("pose_slide", c.pose_slide);
        num("pose_slide_hand_half_cm", c.pose_slide_hand_half_cm);
        flag("pose_slide_zone_measured", c.pose_slide_zone_measured);
        num("pose_slide_wide_cm", c.pose_slide_wide_cm);
        flag("pose_grab_from_controller", c.pose_grab_from_controller);
        num("pose_grab_controller_gap_cm", c.pose_grab_controller_gap_cm);
        num("pose_grab_controller_max_cm", c.pose_grab_controller_max_cm);
        flag("pose_scabbard_handle", c.pose_scabbard_handle);
        flag("pose_grab_weapon_handles_only", c.pose_grab_weapon_handles_only);
        flag("pose_body_size_strength", c.pose_body_size_strength);
        flag("pose_hold_flat_arm", c.pose_hold_flat_arm);
        num("pose_hold_flat_gain_small", c.pose_hold_flat_gain_small);
        num("pose_hold_flat_gain_big", c.pose_hold_flat_gain_big);
        num("pose_hold_flat_damp_small", c.pose_hold_flat_damp_small);
        num("pose_hold_flat_damp_big", c.pose_hold_flat_damp_big);
        flag("pose_contact_flat", c.pose_contact_flat);
        num("pose_contact_hold_s", c.pose_contact_hold_s);
        num("pose_contact_ease_s", c.pose_contact_ease_s);
        num("pose_contact_gain", c.pose_contact_gain);
        flag("pose_stuck_flat", c.pose_stuck_flat);
        num("pose_stuck_gain", c.pose_stuck_gain);
        num("pose_stuck_ease_s", c.pose_stuck_ease_s);
        num("pose_stuck_rearm_cm_s", c.pose_stuck_rearm_cm_s);
        flag("pose_stuck_world_stop", c.pose_stuck_world_stop);
        num("pose_hold_stretch_max_cm", c.pose_hold_stretch_max_cm);
        num("pose_hold_flat_weight_max_power", c.pose_hold_flat_weight_max_power);
        num("pose_hold_flat_weight_max_from", c.pose_hold_flat_weight_max_from);
        num("pose_hold_flat_weight_max_floor", c.pose_hold_flat_weight_max_floor);
        num("pose_hold_flat_weight_max_floor_power", c.pose_hold_flat_weight_max_floor_power);
        num("pose_hold_flat_weight_two_cm", c.pose_hold_flat_weight_two_cm);
        flag("pose_hold_flat_weight_one_handers", c.pose_hold_flat_weight_one_handers);
        flag("pose_hold_flat_weight_at_grip", c.pose_hold_flat_weight_at_grip);
        num("pose_two_hand_far_strength", c.pose_two_hand_far_strength);
        num("pose_hold_flat_weight_ref_kg", c.pose_hold_flat_weight_ref_kg);
        num("pose_hold_flat_weight_ref_I", c.pose_hold_flat_weight_ref_I);
        num("pose_hold_flat_weight_ref_com", c.pose_hold_flat_weight_ref_com);
        flag("pose_kind_tuning", c.pose_kind_tuning);
        num("pose_kind_med_at", c.pose_kind_med_at);
        {
            static const char* kinds[9] = {"", "sword1h", "sword2h", "mace1h", "mace2h", "axe1h", "axe2h", "polearm", "dagger"};
            static const char* vals[24] = {"lag_small", "lag_big", "stop_small", "stop_big", "turn_small", "turn_big", "lag_two_small", "lag_two_big",
                                           "stop_two_small", "stop_two_big", "lag_med", "stop_med", "turn_med", "lag_two_med", "stop_two_med",
                                           "trail_small", "trail_big", "trail_two_small", "trail_two_big", "trail_med", "trail_two_med",
                                           "turn_two_small", "turn_two_big", "turn_two_med"};
            static std::string names[9][24];
            for (int k = 1; k < 9; ++k)
                for (int v = 0; v < 24; ++v)
                {
                    if (names[k][v].empty()) names[k][v] = std::string("pose_kind_") + kinds[k] + "_" + vals[v];
                    num(names[k][v].c_str(), c.pose_kind[k][v]);
                }
        }
        {
            static const char* kinds[9] = {"", "sword1h", "sword2h", "mace1h", "mace2h", "axe1h", "axe2h", "polearm", "dagger"};
            static const char* vals[6] = {"cap_small", "cap_big", "cap_two_small", "cap_two_big", "cap_med", "cap_two_med"};
            static std::string names[9][6];
            for (int k = 1; k < 9; ++k)
                for (int v = 0; v < 6; ++v)
                {
                    if (names[k][v].empty()) names[k][v] = std::string("pose_kind_") + kinds[k] + "_" + vals[v];
                    num(names[k][v].c_str(), c.pose_kind_cap[k][v]);
                }
        }
        num("pose_slide_ring_max_len_cm", c.pose_slide_ring_max_len_cm);
        num("pose_slide_ring_max_width_cm", c.pose_slide_ring_max_width_cm);
        num("pose_slide_gap_max_cm", c.pose_slide_gap_max_cm);
        flag("pose_slide_rondel_stops", c.pose_slide_rondel_stops);
        flag("pose_slide_butt_is_haft", c.pose_slide_butt_is_haft);
        flag("pose_slide_fixed_1h_sword", c.pose_slide_fixed_1h_sword);
        flag("pose_grip_two_hand_swords_slide", c.pose_grip_two_hand_swords_slide);
        num("pose_grip_pommel_top_cm", c.pose_grip_pommel_top_cm);
        flag("pose_grip_dagger_fixed", c.pose_grip_dagger_fixed);
        flag("pose_grip_fist_blade", c.pose_grip_fist_blade);
        num("pose_grip_fist_blade_min_cm", c.pose_grip_fist_blade_min_cm);
        num("pose_slide_rate_min", c.pose_slide_rate_min);
        num("pose_slide_rate_max", c.pose_slide_rate_max);
        num("pose_slide_max_cm_s", c.pose_slide_max_cm_s);
        flag("pose_grab_button", c.pose_grab_button);
        num("pose_grab_radius_cm", c.pose_grab_radius_cm);
        flag("pose_grab_handles", c.pose_grab_handles);
        num("pose_grab_touch_cm", c.pose_grab_touch_cm);
        num("pose_grab_handle_cm", c.pose_grab_handle_cm);
        flag("draw_seat_ref_fix", c.draw_seat_ref_fix);
        num("pose_grab_settle_s", c.pose_grab_settle_s);
        flag("pose_grab_joint", c.pose_grab_joint);
        num("pose_grab_joint_hz", c.pose_grab_joint_hz);
        flag("pose_shield_free_grip", c.pose_shield_free_grip);
        flag("pose_weapon_free_grip", c.pose_weapon_free_grip);
        num("pose_weapon_free_cm", c.pose_weapon_free_cm);
        num("pose_shield_point_cm", c.pose_shield_point_cm);
        flag("pose_shield_in_hand", c.pose_shield_in_hand);
        num("pose_shield_hand_grip_type", c.pose_shield_hand_grip_type);
        flag("pose_shield_fixed_grip", c.pose_shield_fixed_grip);
        flag("pose_shield_grab_rim", c.pose_shield_grab_rim);
        num("pose_shield_rim_cm", c.pose_shield_rim_cm);
        flag("pose_shield_grab_face", c.pose_shield_grab_face);
        flag("pose_pavise_forearm", c.pose_pavise_forearm);
        flag("pose_pavise_spawn_on_forearm", c.pose_pavise_spawn_on_forearm);
        flag("pose_pavise_strap", c.pose_pavise_strap);
        num("pose_pavise_mount_cm", c.pose_pavise_mount_cm);
        integer("pose_mount_fist_grip", c.pose_mount_fist_grip);
        num("pose_mount_handle_cm", c.pose_mount_handle_cm);
        num("pose_mount_forward_cm", c.pose_mount_forward_cm);
        flag("pose_mount_wrist_lock", c.pose_mount_wrist_lock);
        num("pose_mount_wrist_lock_s", c.pose_mount_wrist_lock_s);
        flag("pose_mount_hand_on_handle", c.pose_mount_hand_on_handle);
        flag("pose_mount_stay", c.pose_mount_stay);
        num("pose_mount_locked_cm", c.pose_mount_locked_cm);
        num("pose_mount_locked_deg", c.pose_mount_locked_deg);
        flag("pose_mount_arm_rides", c.pose_mount_arm_rides);
        flag("pose_mount_drawn_on_shield", c.pose_mount_drawn_on_shield);
        flag("pose_mount_on_skeleton", c.pose_mount_on_skeleton);
        num("pose_mount_contact_pull", c.pose_mount_contact_pull);
        num("pose_mount_contact_turn", c.pose_mount_contact_turn);
        num("pose_mount_slide_s", c.pose_mount_slide_s);
        flag("pose_mount_head_ignore", c.pose_mount_head_ignore);
        flag("pose_two_hand", c.pose_two_hand);
        num("pose_two_hand_blade_gap_cm", c.pose_two_hand_blade_gap_cm);
        num("pose_two_hand_reach_cm", c.pose_two_hand_reach_cm);
        flag("pose_two_hand_flat_rules", c.pose_two_hand_flat_rules);
        flag("pose_two_hand_curl", c.pose_two_hand_curl);
        flag("pose_fingers_anim_only", c.pose_fingers_anim_only);
        flag("pose_in_anim_update", c.pose_in_anim_update);
        flag("pose_post_physics", c.pose_post_physics);
        flag("pose_visible_post_physics", c.pose_visible_post_physics);
        flag("pose_hold_target_now", c.pose_hold_target_now);
        num("pose_actor_z_smooth_s", c.pose_actor_z_smooth_s);
        num("pose_actor_z_smooth_max_cm", c.pose_actor_z_smooth_max_cm);
        flag("pose_feed_swing_speed", c.pose_feed_swing_speed);
        flag("pose_grab_seat", c.pose_grab_seat);
        flag("pose_throw", c.pose_throw);
        num("pose_throw_speed", c.pose_throw_speed);
        flag("pose_holster_snap", c.pose_holster_snap);
        flag("log_frames", c.log_frames);
        flag("replay_capture", c.replay_capture);
        num("replay_hold_s", c.replay_hold_s);
        num("jump_marker_guard_s", c.jump_marker_guard_s);
        num("replay_before_s", c.replay_before_s);
        num("replay_after_s", c.replay_after_s);
        num("keep_logs_gb", c.keep_logs_gb);
        integer("keep_logs_count", c.keep_logs_count);
        num("keep_replays_gb", c.keep_replays_gb);
        integer("keep_save_backups", c.keep_save_backups);
        flag("pose_keep_scabbard_on_drop", c.pose_keep_scabbard_on_drop);
        flag("crossbow", c.crossbow);
        num("crossbow_string_reach_cm", c.crossbow_string_reach_cm);
        num("crossbow_quiver_reach_cm", c.crossbow_quiver_reach_cm);
        num("crossbow_bolt_seat_cm", c.crossbow_bolt_seat_cm);
        num("crossbow_trigger_fire", c.crossbow_trigger_fire);
        num("crossbow_trigger_release", c.crossbow_trigger_release);
        num("crossbow_trigger_grip_cm", c.crossbow_trigger_grip_cm);
        num("pose_holster_zone_cm", c.pose_holster_zone_cm);
        num("pose_holster_back_zone_cm", c.pose_holster_back_zone_cm);
        flag("pose_hang_knife_steady", c.pose_hang_knife_steady);
        flag("pose_holster_by_item", c.pose_holster_by_item);
        num("pose_holster_max_speed", c.pose_holster_max_speed);
        num("pose_throw_multiplier", c.pose_throw_multiplier);
        flag("pose_draw", c.pose_draw);
        num("pose_draw_touch_cm", c.pose_draw_touch_cm);
        num("pose_draw_zone_cm", c.pose_draw_zone_cm);
        flag("pose_draw_fit_length", c.pose_draw_fit_length);
        num("pose_draw_fit_margin_cm", c.pose_draw_fit_margin_cm);
        flag("pose_holster_free_spot", c.pose_holster_free_spot);
        num("pose_draw_step_cm", c.pose_draw_step_cm);
        flag("pose_draw_swivel", c.pose_draw_swivel);
        flag("pose_draw_scabbard_free", c.pose_draw_scabbard_free);
        flag("weapon_fix_blade_point", c.weapon_fix_blade_point);
        flag("hit_assist", c.hit_assist);
        num("hit_arm_mass_kg", c.hit_arm_mass_kg);
        num("hit_assist_min_cms", c.hit_assist_min_cms);
        flag("hit_assist_fists", c.hit_assist_fists);
        flag("grip_flip", c.grip_flip);
        flag("grip_flip_short_only", c.grip_flip_short_only);
        num("stab_yank_cm", c.stab_yank_cm);
        num("stab_yank_s", c.stab_yank_s);
        num("grip_flip_s", c.grip_flip_s);
        num("grip_flip_open_hand", c.grip_flip_open_hand);
        num("grip_flip_tap_s", c.grip_flip_tap_s);
        flag("grip_flip_finger_turn", c.grip_flip_finger_turn);
        num("grip_flip_turn_margin", c.grip_flip_turn_margin);
        num("grip_flip_turn_floor", c.grip_flip_turn_floor);
        num("grip_flip_done_deg", c.grip_flip_done_deg);
        num("grip_flip_give_up_s", c.grip_flip_give_up_s);
        flag("pose_sheathe", c.pose_sheathe);
        num("pose_sheathe_mouth_cm", c.pose_sheathe_mouth_cm);
        num("pose_sheathe_angle_deg", c.pose_sheathe_angle_deg);
        flag("pose_sheathe_two_hand", c.pose_sheathe_two_hand);
        flag("pose_sheathe_cross", c.pose_sheathe_cross);
        flag("pose_scabbard_grab", c.pose_scabbard_grab);
        num("pose_scabbard_touch_cm", c.pose_scabbard_touch_cm);
        flag("pose_scabbard_reach_buzz", c.pose_scabbard_reach_buzz);
        num("pose_scabbard_angle_deg", c.pose_scabbard_angle_deg);
        num("pose_scabbard_follow_s", c.pose_scabbard_follow_s);
        num("pose_scabbard_let_go_cm", c.pose_scabbard_let_go_cm);
        num("pose_scabbard_grip_type", c.pose_scabbard_grip_type);
        flag("pose_scabbard_block_auto", c.pose_scabbard_block_auto);
        num("pose_grab_seat_reverse_bias_deg", c.pose_grab_seat_reverse_bias_deg);
        flag("pose_lantern_game_seat", c.pose_lantern_game_seat);
        num("pose_swing_speed_lo", c.pose_swing_speed_lo);
        num("pose_swing_aim_cm", c.pose_swing_aim_cm);
        num("pose_swing_speed_hi", c.pose_swing_speed_hi);
        flag("pose_swing_cap", c.pose_swing_cap);
        num("pose_swing_cap_scale", c.pose_swing_cap_scale);
        num("pose_swing_cap_free_from_mr", c.pose_swing_cap_free_from_mr);
        flag("pose_swing_cap_stamina", c.pose_swing_cap_stamina);
        num("pose_swing_cap_cold", c.pose_swing_cap_cold);
        flag("pose_swing_cap_two_mid", c.pose_swing_cap_two_mid);
        flag("pose_swing_cap_tip", c.pose_swing_cap_tip);
        num("pose_rest_twist_deg", c.pose_rest_twist_deg);
        flag("pose_swing_from_chest", c.pose_swing_from_chest);
        flag("pose_swing_aim_from_chest", c.pose_swing_aim_from_chest);
        flag("pose_two_hand_lock_rotation", c.pose_two_hand_lock_rotation);
        {
            double m = c.pose_two_hand_mirror;
            num("pose_two_hand_mirror", m);
            c.pose_two_hand_mirror = (int)m;
        }
        flag("pose_two_hand_bs", c.pose_two_hand_bs);
        num("pose_two_hand_auto_slide_cm", c.pose_two_hand_auto_slide_cm);
        flag("pose_fists", c.pose_fists);
        text("pose_fist_class", c.pose_fist_class);
        flag("pose_fist_mark_spawned", c.pose_fist_mark_spawned);
        flag("pose_fist_from_fingers", c.pose_fist_from_fingers);
        flag("pose_fist_grip_sensor", c.pose_fist_grip_sensor);
        num("pose_fist_index_on", c.pose_fist_index_on);
        num("pose_fist_index_off", c.pose_fist_index_off);
        num("pose_fist_grip_on", c.pose_fist_grip_on);
        num("pose_fist_grip_off", c.pose_fist_grip_off);
        num("pose_fist_thumb_on", c.pose_fist_thumb_on);
        num("pose_fist_thumb_off", c.pose_fist_thumb_off);
        flag("pose_fist_slap", c.pose_fist_slap);
        num("pose_fist_slap_ass", c.pose_fist_slap_ass);
        num("pose_fist_slap_keep_s", c.pose_fist_slap_keep_s);
        num("pose_fist_slap_own_weapon_cm", c.pose_fist_slap_own_weapon_cm);
        flag("pose_fist_clear", c.pose_fist_clear);
        num("pose_fist_clear_margin_cm", c.pose_fist_clear_margin_cm);
        num("pose_fist_clear_retry_s", c.pose_fist_clear_retry_s);
        flag("pose_fist_clear_dropped", c.pose_fist_clear_dropped);
        flag("pose_fist_clear_moving", c.pose_fist_clear_moving);
        flag("pose_drop_keep_velocity", c.pose_drop_keep_velocity);
        flag("pose_drop_joint_first", c.pose_drop_joint_first);
        num("pose_drop_ignore_s", c.pose_drop_ignore_s);
        num("pose_drop_ignore_clear_cm", c.pose_drop_ignore_clear_cm);
        flag("pose_fist_full_impulse", c.pose_fist_full_impulse);
        flag("pose_fist_new_punch_counts", c.pose_fist_new_punch_counts);
        num("pose_fist_new_punch_gap_s", c.pose_fist_new_punch_gap_s);
        flag("disarm", c.disarm);
        num("disarm_grip_scale", c.disarm_grip_scale);
        num("disarm_hold_s", c.disarm_hold_s);
        flag("pose_take_from_foe", c.pose_take_from_foe);
        num("disarm_stronger_ratio", c.disarm_stronger_ratio);
        num("disarm_yield_force_n", c.disarm_yield_force_n);
        num("disarm_yield_hold_s", c.disarm_yield_hold_s);
        integer("pose_fist_shape", c.pose_fist_shape);
        flag("pose_fist_game_flags", c.pose_fist_game_flags);
        flag("pose_fingers_tracked", c.pose_fingers_tracked);
        flag("pose_elbow_strikes", c.pose_elbow_strikes);
        num("pose_elbow_radius_cm", c.pose_elbow_radius_cm);
        num("pose_elbow_min_ass", c.pose_elbow_min_ass);
        integer("pose_elbow_learn_min_hits", c.pose_elbow_learn_min_hits);
        num("pose_elbow_rigidity", c.pose_elbow_rigidity);
        num("pose_elbow_cut", c.pose_elbow_cut);
        num("pose_elbow_impulse_per_v", c.pose_elbow_impulse_per_v);
        num("pose_elbow_velocity_scale", c.pose_elbow_velocity_scale);
        num("pose_fingers_tau_s", c.pose_fingers_tau_s);
        flag("pose_finger_schedule", c.pose_finger_schedule);
        flag("pose_fingers_per_joint", c.pose_fingers_per_joint);
        num("pose_finger_dip_coupling", c.pose_finger_dip_coupling);
        num("pose_finger_scale_mcp", c.pose_finger_scale_mcp);
        num("pose_finger_scale_pip", c.pose_finger_scale_pip);
        num("pose_finger_scale_dip", c.pose_finger_scale_dip);
        flag("pose_finger_pivot_fix", c.pose_finger_pivot_fix);
        flag("pose_hand_world_stop", c.pose_hand_world_stop);
        num("pose_hand_world_radius_cm", c.pose_hand_world_radius_cm);
        num("pose_hand_world_reach_cm", c.pose_hand_world_reach_cm);
        num("pose_hand_held_weapon_stop_cm", c.pose_hand_held_weapon_stop_cm);
        num("pose_hand_held_weapon_body_gap_cm", c.pose_hand_held_weapon_body_gap_cm);
        num("pose_hand_held_weapon_body_max_cm", c.pose_hand_held_weapon_body_max_cm);
        flag("pose_arm_fresh_shoulder", c.pose_arm_fresh_shoulder);
        flag("pose_arm_fresh_shoulder_held", c.pose_arm_fresh_shoulder_held);
        flag("pose_no_fall_arms", c.pose_no_fall_arms);
        flag("pose_body_wall_stop", c.pose_body_wall_stop);
        num("pose_body_wall_step_cm", c.pose_body_wall_step_cm);
        num("pose_body_wall_radius_share", c.pose_body_wall_radius_share);
        num("pose_body_wall_radius_max_cm", c.pose_body_wall_radius_max_cm);
        flag("pose_body_wall_head_top", c.pose_body_wall_head_top);
        num("pose_body_wall_head_above_cm", c.pose_body_wall_head_above_cm);
        flag("body_floor_skip_items", c.body_floor_skip_items);
        num("pose_finger_mcp_lag", c.pose_finger_mcp_lag);
        num("pose_finger_pip_full", c.pose_finger_pip_full);
        flag("pose_wrap", c.pose_wrap);
        num("pose_wrap_ease_s", c.pose_wrap_ease_s);
        num("pose_wrap_refresh_s", c.pose_wrap_refresh_s);
        num("pose_wrap_finger_radius_cm", c.pose_wrap_finger_radius_cm);
        flag("pose_wrap_body_pad", c.pose_wrap_body_pad);
        flag("pose_wrap_all_bodies", c.pose_wrap_all_bodies);
        num("pose_wrap_untouched_curl", c.pose_wrap_untouched_curl);
        num("pose_wrap_gauntlet_pad_cm", c.pose_wrap_gauntlet_pad_cm);
        num("pose_wrap_halfgauntlet_pad_cm", c.pose_wrap_halfgauntlet_pad_cm);
        flag("pose_wrap_open_base", c.pose_wrap_open_base);
        flag("pose_wrap_fist_blade", c.pose_wrap_fist_blade);
        flag("pose_wrap_mount_handle", c.pose_wrap_mount_handle);
        num("pose_wrap_mount_handle_r_cm", c.pose_wrap_mount_handle_r_cm);
        flag("pose_wrap_mount_handle_in_hand", c.pose_wrap_mount_handle_in_hand);
        num("pose_wrap_mount_thumb_curl", c.pose_wrap_mount_thumb_curl);
        num("pose_wrap_fist_blade_cut_cm", c.pose_wrap_fist_blade_cut_cm);
        flag("pose_grab_seat_palm", c.pose_grab_seat_palm);
        num("pose_grab_palm_cm", c.pose_grab_palm_cm);
        num("pose_grab_scenery_gap_cm", c.pose_grab_scenery_gap_cm);
        num("pose_grab_palm_along", c.pose_grab_palm_along);
        flag("pose_grab_drive", c.pose_grab_drive);
        num("pose_grab_drive_heft", c.pose_grab_drive_heft);
        num("pose_grab_drive_accel", c.pose_grab_drive_accel);
        num("pose_grab_drive_ang_accel", c.pose_grab_drive_ang_accel);
        num("pose_grab_body_pull_n", c.pose_grab_body_pull_n);
        num("pose_grab_body_pull_hz", c.pose_grab_body_pull_hz);
        num("pose_grab_body_pull_slack_cm", c.pose_grab_body_pull_slack_cm);
        num("pose_grab_body_pull_min_kg", c.pose_grab_body_pull_min_kg);
        flag("pose_grab_body_in_place", c.pose_grab_body_in_place);
        num("pose_grab_body_in_place_slack_cm", c.pose_grab_body_in_place_slack_cm);
        flag("pose_grab_body_no_sink", c.pose_grab_body_no_sink);
        num("pose_grab_body_skin_reach_cm", c.pose_grab_body_skin_reach_cm);
        flag("pose_grab_body_in_place_ride", c.pose_grab_body_in_place_ride);
        flag("pose_grab_ride", c.pose_grab_ride);
        flag("pose_grab_ride_objects", c.pose_grab_ride_objects);
        num("pose_grab_ride_from_cm", c.pose_grab_ride_from_cm);
        num("pose_grab_ride_full_cm", c.pose_grab_ride_full_cm);
        num("pose_grab_ride_max_cm", c.pose_grab_ride_max_cm);
        num("pose_grab_slip_s", c.pose_grab_slip_s);
        flag("log_wrap", c.log_wrap);
        flag("log_fingers", c.log_fingers);
        flag("log_body_grab", c.log_body_grab);
        flag("log_joint_strain", c.log_joint_strain);
        flag("joint_break", c.joint_break);
        num("joint_break_twist_free_neck_deg", c.joint_break_twist_free_neck_deg);
        num("joint_break_twist_free_arm_deg", c.joint_break_twist_free_arm_deg);
        num("joint_break_twist_free_back_deg", c.joint_break_twist_free_back_deg);
        num("joint_break_twist_gain", c.joint_break_twist_gain);
        num("joint_break_free_min", c.joint_break_free_min);
        flag("joint_break_legs", c.joint_break_legs);
        num("joint_break_scale", c.joint_break_scale);
        flag("joint_break_twist_needs_wrist", c.joint_break_twist_needs_wrist);
        flag("joint_break_neck_two_hands_head", c.joint_break_neck_two_hands_head);
        num("joint_break_wrist_free_deg", c.joint_break_wrist_free_deg);
        num("joint_break_neck_wrist_free_deg", c.joint_break_neck_wrist_free_deg);
        num("joint_break_wrench_nm_per_deg", c.joint_break_wrench_nm_per_deg);
        num("joint_break_wrench_from_deg", c.joint_break_wrench_from_deg);
        num("joint_break_wrench_max_nm", c.joint_break_wrench_max_nm);
        flag("joint_break_neck_quick", c.joint_break_neck_quick);
        num("joint_break_neck_quick_deg", c.joint_break_neck_quick_deg);
        num("joint_break_neck_quick_s", c.joint_break_neck_quick_s);
        num("joint_break_neck_quick_consciousness", c.joint_break_neck_quick_consciousness);
        num("joint_break_neck_quick_health", c.joint_break_neck_quick_health);
        num("joint_break_min_s", c.joint_break_min_s);
        flag("log_body_hits", c.log_body_hits);
        flag("log_foe_damage", c.log_foe_damage);
        integer("pose_grab_body_hold", c.pose_grab_body_hold);
        integer("pose_grab_object_hold", c.pose_grab_object_hold);
        num("pose_grab_flat_palm_cm", c.pose_grab_flat_palm_cm);
        num("pose_grab_flat_reach_cap_x", c.pose_grab_flat_reach_cap_x);
        num("pose_grab_body_spring", c.pose_grab_body_spring);
        num("pose_grab_body_damper", c.pose_grab_body_damper);
        num("pose_grab_body_max", c.pose_grab_body_max);
        num("pose_grab_body_cap_per_t", c.pose_grab_body_cap_per_t);
        flag("pose_grab_body_no_slip", c.pose_grab_body_no_slip);
        flag("pose_grab_load_lag", c.pose_grab_load_lag);
        num("pose_grab_load_lag_max_cm", c.pose_grab_load_lag_max_cm);
        flag("pose_grab_load_gain_tuned", c.pose_grab_load_gain_tuned);
        num("pose_grab_load_damping", c.pose_grab_load_damping);
        flag("pose_grab_load_flat", c.pose_grab_load_flat);
        num("pose_grab_load_flat_max_cm", c.pose_grab_load_flat_max_cm);
        num("pose_grab_load_force_s", c.pose_grab_load_force_s);
        num("pose_grab_load_ref_size", c.pose_grab_load_ref_size);
        num("pose_grab_flat_k", c.pose_grab_flat_k);
        num("pose_grab_flat_damping", c.pose_grab_flat_damping);
        num("pose_grab_flat_let_go_cm", c.pose_grab_flat_let_go_cm);
        num("pose_grab_flat_reach_k", c.pose_grab_flat_reach_k);
        flag("pose_grab_flat_reach_object", c.pose_grab_flat_reach_object);
        flag("pose_stamina_objects", c.pose_stamina_objects);
        flag("pose_armor_real_weight", c.pose_armor_real_weight);
        flag("pose_grab_flat_wrist", c.pose_grab_flat_wrist);
        num("pose_grab_flat_wrist_nm", c.pose_grab_flat_wrist_nm);
        flag("pose_grab_body_flat_slip", c.pose_grab_body_flat_slip);
        flag("pose_hurt_arm_lag", c.pose_hurt_arm_lag);
        flag("pose_grab_neck_precise", c.pose_grab_neck_precise);
        flag("pose_grab_head_keep", c.pose_grab_head_keep);
        flag("pose_grab_head_above_neck", c.pose_grab_head_above_neck);
        num("pose_grab_head_above_neck_cm", c.pose_grab_head_above_neck_cm);
        num("pose_grab_body_slip_below_t", c.pose_grab_body_slip_below_t);
        num("pose_grab_body_let_go_cm", c.pose_grab_body_let_go_cm);
        flag("input_hand_tracking", c.input_hand_tracking);
        flag("input_frame_layout", c.input_frame_layout);
        flag("input_jump_filter", c.input_jump_filter);
        num("input_jump_cms", c.input_jump_cms);
        num("input_jump_slack_cm", c.input_jump_slack_cm);
        integer("input_jump_calm_ticks", c.input_jump_calm_ticks);
        num("input_jump_hold_max_s", c.input_jump_hold_max_s);
        num("input_jump_ease_s", c.input_jump_ease_s);
        flag("pose_eat", c.pose_eat);
        num("pose_eat_cm", c.pose_eat_cm);
        num("pose_drink_tip", c.pose_drink_tip);
        num("pose_drink_sip_s", c.pose_drink_sip_s);
        num("pose_bottle_pour_per_s", c.pose_bottle_pour_per_s);
        num("pose_drink_pour_cm", c.pose_drink_pour_cm);
        num("pose_drink_pour_drop_cm", c.pose_drink_pour_drop_cm);
        flag("pose_drink_vr_mouth", c.pose_drink_vr_mouth);
        num("pose_mouth_fwd_cm", c.pose_mouth_fwd_cm);
        num("pose_mouth_down_cm", c.pose_mouth_down_cm);
        flag("armor_hands", c.armor_hands);
        num("armor_hold_s", c.armor_hold_s);
        num("armor_trigger_on", c.armor_trigger_on);
        num("armor_trigger_off", c.armor_trigger_off);
        num("armor_equip_surface_cm", c.armor_equip_surface_cm);
        num("armor_equip_feet_surface_cm", c.armor_equip_feet_surface_cm);
        num("armor_take_surface_cm", c.armor_take_surface_cm);
        num("armor_strip_surface_cm", c.armor_strip_surface_cm);
        num("armor_equip_cm", c.armor_equip_cm);
        num("armor_take_cm", c.armor_take_cm);
        num("armor_strip_cm", c.armor_strip_cm);
        num("armor_take_still_cms", c.armor_take_still_cms);
        flag("armor_take_ignore", c.armor_take_ignore);
        num("armor_take_ignore_s", c.armor_take_ignore_s);
        flag("armor_take_log", c.armor_take_log);
        flag("pose_grab_release_drops", c.pose_grab_release_drops);
        flag("pose_grab_objects", c.pose_grab_objects);
        flag("pose_grab_world", c.pose_grab_world);
        flag("pose_grab_world_no_floor", c.pose_grab_world_no_floor);
        flag("pose_grab_items_first", c.pose_grab_items_first);
        num("pose_grab_world_floor_cm", c.pose_grab_world_floor_cm);
        flag("pose_ghost_hand", c.pose_ghost_hand);
        num("pose_ghost_from_cm", c.pose_ghost_from_cm);
        text("pose_ghost_mesh", c.pose_ghost_mesh);
        text("pose_ghost_material", c.pose_ghost_material);
        num("pose_ghost_x_cm", c.pose_ghost_x_cm);
        num("pose_ghost_y_cm", c.pose_ghost_y_cm);
        num("pose_ghost_z_cm", c.pose_ghost_z_cm);
        num("pose_ghost_pitch", c.pose_ghost_pitch);
        num("pose_ghost_yaw", c.pose_ghost_yaw);
        num("pose_ghost_roll", c.pose_ghost_roll);
        num("pose_ghost_scale", c.pose_ghost_scale);
        num("pose_user_arm_cm", c.pose_user_arm_cm);
        num("pose_shoulder_reach_cm", c.pose_shoulder_reach_cm);
        num("pose_shoulder_reach_start_cm", c.pose_shoulder_reach_start_cm);
        num("pose_shoulder_reach_max_deg", c.pose_shoulder_reach_max_deg);
        num("pose_arm_stretch_max", c.pose_arm_stretch_max);
        num("pose_grip_strength_kg", c.pose_grip_strength_kg);
        num("pose_grip_hz", c.pose_grip_hz);
        num("pose_grip_damping", c.pose_grip_damping);
        num("pose_grip_radius_cm", c.pose_grip_radius_cm);
        num("pose_grip_buzz", c.pose_grip_buzz);
        num("pose_grip_buzz_from_cm", c.pose_grip_buzz_from_cm);
        num("pose_grip_turn_scale", c.pose_grip_turn_scale);
        num("pose_grip_turn_damping", c.pose_grip_turn_damping);
        num("pose_grip_turn_max_scale", c.pose_grip_turn_max_scale);
        flag("pose_grip_anchor_marker", c.pose_grip_anchor_marker);
        flag("pose_move_bodies", c.pose_move_bodies);
        num("pose_teleport_above_cm", c.pose_teleport_above_cm);
        flag("pose_crouch", c.pose_crouch);
        num("pose_crouch_button_cm", c.pose_crouch_button_cm);
        num("pose_crouch_button_cms", c.pose_crouch_button_cms);
        integer("crouch_input", c.crouch_input);
        num("crouch_stick_dead_zone", c.crouch_stick_dead_zone);
        integer("kick_input", c.kick_input);
        num("kick_tap_s", c.kick_tap_s);
        num("kick_max_speed_cms", c.kick_max_speed_cms);
        integer("jump_input", c.jump_input);
        flag("jump_tap_hop", c.jump_tap_hop);
        num("jump_tap_power", c.jump_tap_power);
        integer("wheel_input", c.wheel_input);
        num("wheel_distance_m", c.wheel_distance_m);
        num("wheel_size_m", c.wheel_size_m);
        integer("wheel_pixels", c.wheel_pixels);
        integer("tuner_input", c.tuner_input);
        num("tuner_open_hold_s", c.tuner_open_hold_s);
        num("tuner_distance_m", c.tuner_distance_m);
        num("tuner_left_m", c.tuner_left_m);
        num("tuner_width_m", c.tuner_width_m);
        integer("slowmo_input", c.slowmo_input);
        integer("ofxr_menu_input", c.ofxr_menu_input);
        num("ofxr_menu_hold_s", c.ofxr_menu_hold_s);
        num("ofxr_menu_pointer_speed", c.ofxr_menu_pointer_speed);
        integer("surrender_input", c.surrender_input);
        flag("pose_player_no_kneel", c.pose_player_no_kneel);
        flag("pose_capsule_floor_clamp", c.pose_capsule_floor_clamp);
        flag("pose_capsule_keep_on_floor", c.pose_capsule_keep_on_floor);
        flag("pose_capsule_own_height", c.pose_capsule_own_height);
        num("pose_capsule_step_cm", c.pose_capsule_step_cm);
        flag("pose_capsule_no_step_offset", c.pose_capsule_no_step_offset);
        num("pose_wrist_forward_cm", c.pose_wrist_forward_cm);
        num("pose_wrist_right_cm", c.pose_wrist_right_cm);
        num("pose_wrist_up_cm", c.pose_wrist_up_cm);
        num("pose_hand_pitch", c.pose_hand_pitch);
        num("pose_hand_yaw", c.pose_hand_yaw);
        num("pose_hand_roll", c.pose_hand_roll);
        num("pose_knuckle_deg", c.pose_knuckle_deg);
        num("pose_swivel_smooth_s", c.pose_swivel_smooth_s);
        num("pose_forearm_twist_share", c.pose_forearm_twist_share);
        flag("pose_feet_free_on_kick", c.pose_feet_free_on_kick);
        flag("pose_kick_leg_physics", c.pose_kick_leg_physics);
        num("pose_feet_kick_free_s", c.pose_feet_kick_free_s);
        num("pose_foot_sole_clear_cm", c.pose_foot_sole_clear_cm);
        num("pose_foot_press_weight", c.pose_foot_press_weight);
        flag("body_solver", c.body_solver);
        num("body_knee_max_deg", c.body_knee_max_deg);
        num("body_hips_pull_max_cm", c.body_hips_pull_max_cm);
        num("body_step_height_cm", c.body_step_height_cm);
        num("body_foot_spacing_cm", c.body_foot_spacing_cm);
        num("body_moving_cms", c.body_moving_cms);
        num("body_turn_head_min_deg", c.body_turn_head_min_deg);
        flag("body_loco_from_input", c.body_loco_from_input);
        num("body_floor_cms", c.body_floor_cms);
        flag("body_floor_swing_at_once", c.body_floor_swing_at_once);
        flag("body_bs_clips", c.body_bs_clips);
        flag("dev_pose_fake_tracking", c.dev_pose_fake_tracking);
        num("dev_hung_pass_body", c.dev_hung_pass_body);
        num("dev_back_joint", c.dev_back_joint);
        flag("dev_grip_trace", c.dev_grip_trace);
        num("dev_ai_threat_log", c.dev_ai_threat_log);
        integer("dev_order_probe", c.dev_order_probe);
        flag("stab_log", c.stab_log);
        num("hit_buzz", c.hit_buzz);
        num("hit_buzz_scrape", c.hit_buzz_scrape);
        flag("hit_buzz_blade_on_plate", c.hit_buzz_blade_on_plate);
        flag("hit_buzz_ignore_self", c.hit_buzz_ignore_self);
        num("hit_buzz_impulse_full", c.hit_buzz_impulse_full);
        flag("hit_buzz_log", c.hit_buzz_log);
        num("perf_log_seconds", c.perf_log_seconds);
        num("strength_log_seconds", c.strength_log_seconds);
        flag("perf_events", c.perf_events);
        flag("perf_sample", c.perf_sample);
        flag("perf_bp_segments", c.perf_bp_segments);
        flag("cpu_log", c.cpu_log);
        flag("cpu_log_all", c.cpu_log_all);
        num("hit_buzz_min_intensity", c.hit_buzz_min_intensity);
        num("hit_buzz_limb_min_ms", c.hit_buzz_limb_min_ms);
        flag("whoosh_bs", c.whoosh_bs);
        num("whoosh_bs_min_speed", c.whoosh_bs_min_speed);
        num("whoosh_bs_max_speed", c.whoosh_bs_max_speed);
        num("whoosh_bs_dampening", c.whoosh_bs_dampening);
        num("whoosh_bs_update_hz", c.whoosh_bs_update_hz);
        num("whoosh_volume", c.whoosh_volume);
        flag("whoosh_log", c.whoosh_log);
        num("whoosh_log_min_speed", c.whoosh_log_min_speed);
        flag("whoosh_swing", c.whoosh_swing);
        num("whoosh_swing_min_speed", c.whoosh_swing_min_speed);
        num("whoosh_swing_full_speed", c.whoosh_swing_full_speed);
        num("whoosh_swing_rearm", c.whoosh_swing_rearm);
        num("whoosh_swing_smooth_s", c.whoosh_swing_smooth_s);
        num("whoosh_swing_min_gap_s", c.whoosh_swing_min_gap_s);
        num("whoosh_swing_volume", c.whoosh_swing_volume);
        num("whoosh_swing_min_volume", c.whoosh_swing_min_volume);
        flag("whoosh_swing_others", c.whoosh_swing_others);
        flag("hide_own_head", c.hide_own_head);
        integer("helmet_view", c.helmet_view);
        num("helmet_window_cm", c.helmet_window_cm);
        flag("helmet_fit", c.helmet_fit);
        num("helmet_fit_up_cm", c.helmet_fit_up_cm);
        num("helmet_fit_down_deg", c.helmet_fit_down_deg);
        flag("visor_raise", c.visor_raise);
        num("visor_grab_cm", c.visor_grab_cm);
        num("visor_max_deg_sallet", c.visor_max_deg_sallet);
        num("visor_max_deg_armet", c.visor_max_deg_armet);
        num("helmet_fade_see_through", c.helmet_fade_see_through);
        text("helmet_fade_always", c.helmet_fade_always);
        text("helmet_fade_never", c.helmet_fade_never);
        text("helmet_fade_tint", c.helmet_fade_tint);
        num("helmet_fade_metallic", c.helmet_fade_metallic);
        num("helmet_fade_roughness", c.helmet_fade_roughness);
        text("helmet_fade_material", c.helmet_fade_material);
        text("hide_own_gore_from", c.hide_own_gore_from);
        flag("player_takes_damage", c.player_takes_damage);
        flag("player_body_contact_speed", c.player_body_contact_speed);
        flag("player_body_contact_arm", c.player_body_contact_arm);
        flag("player_body_contact_held_free", c.player_body_contact_held_free);
        flag("player_body_contact_kick", c.player_body_contact_kick);
        num("player_body_contact_mass_scale", c.player_body_contact_mass_scale);
        flag("player_body_contact_log", c.player_body_contact_log);
        flag("player_legs_no_body_hits", c.player_legs_no_body_hits);
        flag("player_own_gear_no_hits", c.player_own_gear_no_hits);
        flag("player_foot_hit_log", c.player_foot_hit_log);
        flag("player_item_contact_speed", c.player_item_contact_speed);
        flag("player_item_contact_weapon_velocity", c.player_item_contact_weapon_velocity);
        flag("dev_foe_blade_log", c.dev_foe_blade_log);
        flag("weapon_windup", c.weapon_windup);
        num("weapon_windup_window_s", c.weapon_windup_window_s);
        num("weapon_windup_min_cm", c.weapon_windup_min_cm);
        num("weapon_windup_full_cm", c.weapon_windup_full_cm);
        num("weapon_windup_min", c.weapon_windup_min);
        flag("weapon_windup_log", c.weapon_windup_log);
        flag("player_stump_blood", c.player_stump_blood);
        flag("injury_limbs", c.injury_limbs);
        num("injury_limb_health", c.injury_limb_health);
        num("injury_one_leg_speed", c.injury_one_leg_speed);
        flag("injury_leg_collapse", c.injury_leg_collapse);
        num("injury_fall_wait_s", c.injury_fall_wait_s);
        num("injury_held_pelvis_cm", c.injury_held_pelvis_cm);
        num("injury_dislocated_follow_s", c.injury_dislocated_follow_s);
        num("injury_dislocated_sag_cm", c.injury_dislocated_sag_cm);
        flag("injury_swing_relocate", c.injury_swing_relocate);
        flag("death_ragdoll", c.death_ragdoll);
        flag("knockout_collapse", c.knockout_collapse);
        num("knockout_getup_tonus", c.knockout_getup_tonus);
        num("knockout_vignette_max", c.knockout_vignette_max);
        num("knockout_clear_deg", c.knockout_clear_deg);
        num("knockout_ramp_deg", c.knockout_ramp_deg);
        num("knockout_fade_in_s", c.knockout_fade_in_s);
        num("knockout_fade_out_s", c.knockout_fade_out_s);
        flag("knock_on", c.knock_on);
        num("knock_body_scale", c.knock_body_scale);
        num("knock_item_scale", c.knock_item_scale);
        num("knock_body_kg", c.knock_body_kg);
        num("knock_spring", c.knock_spring);
        num("knock_damp", c.knock_damp);
        num("knock_max_cm", c.knock_max_cm);
        flag("knock_stumbles", c.knock_stumbles);
        flag("knock_log", c.knock_log);
        if (c.render_scale < 0.2) c.render_scale = 0.2;
        if (c.render_scale > 2.0) c.render_scale = 2.0;
        if (c.world_scale < 0.1) c.world_scale = 0.1;
        if (c.near_clip_cm < 0.5) c.near_clip_cm = 0.5;
        {
            std::lock_guard<std::mutex> lock(g_cfg_mutex);
            g_cfg_kept.push_back(std::make_unique<const Config>(c));
            g_cfg_now.store(g_cfg_kept.back().get(), std::memory_order_release);
        }
        if (!missing.empty()) add_missing_settings(missing);
        HSVR_LOG("Settings loaded: render_scale=%.2f world_scale=%.2f anchor=%s head_bone=%s eye_fwd=%.1f eye_up=%.1f smoothing=%.3f "
                 "near=%.1f gamma=%d ui_panel=%d separate_rt=%d",
                 c.render_scale, c.world_scale, c.anchor.c_str(), c.head_bone.c_str(), c.eye_forward_cm, c.eye_up_cm,
                 c.anchor_smoothing, c.near_clip_cm, c.gamma_mode, c.ui_panel, c.separate_render_target);
        return true;
    }
} // namespace hsvr
