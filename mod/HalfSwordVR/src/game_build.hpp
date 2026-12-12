// Which Half Sword build the mod runs on, and whether it is one the mod was tested on (game_build.cpp).
// Read-only: it reads the game's exe and Steam's app manifest and changes nothing in the game.
#pragma once

#include <string>
#include <vector>

namespace hsvr
{
    struct GameBuildInfo
    {
        bool done = false;            // every check finished (the exe hash runs on its own thread)
        int known = -1;               // 1 = a build the mod was tested on, 0 = not (or not identifiable), -1 = not decided yet
        int source = 0;               // what decided it: 2 = Steam build id, 1 = exe hash, 0 = nothing could be read
        std::string steam_appid;      // from steamapps\appmanifest_<id>.acf whose installdir is the game's folder ("" = none)
        std::string steam_buildid;
        std::string exe_sha256;       // lower-case hex ("" = not read)
        std::string engine_version;   // KismetSystemLibrary GetEngineVersion / GetBuildVersion (game thread, "" = not asked)
        std::string build_version;
        std::string why;              // one line for the log and the headset note
    };

    // Starts the checks (Steam manifest at once, exe hash on a thread) and logs the verdict as soon as it is known.
    // extra_known: ini game_builds_known (comma list of steam:<id> / exe:<sha256>); forget_builtin: test aid. Once a launch.
    void game_build_start(const std::string& game_root_override, const std::string& extra_known, bool forget_builtin);
    // The game's own version strings (asked on the game thread).
    void game_build_set_engine_strings(const std::string& engine_version, const std::string& build_version);
    // What is known so far (cheap).
    GameBuildInfo game_build_poll();

    // Pure helpers (also used by tools/game_build_test.cpp on Linux).
    // Top-level "key" "value" pairs of a Steam .acf (AppState block); nested blocks are skipped.
    bool acf_read(const std::string& text, std::string& appid, std::string& installdir, std::string& buildid);
    // Splits "a, b,c" into lower-case trimmed entries.
    std::vector<std::string> split_fingerprints(const std::string& list);
    // known = 1/0 from the fingerprints; source as in GameBuildInfo. An exe: entry matches as a prefix (12+ hex digits).
    int game_build_decide(const std::vector<std::string>& known_list, const std::string& steam_buildid, const std::string& exe_sha256, int& source);
} // namespace hsvr
