// Thread-safe log file for the VR mod: <game>\...\ue4ss\Mods\HalfSwordVR\HalfSwordVR.log
#pragma once

#include <cstdint>
#include <string>

namespace hsvr
{
    // Folder that holds the mod (the parent of "dlls"), with a trailing backslash.
    const std::wstring& mod_dir();
    void log_open();
    // Deletes the oldest earlier-run logs, deep recordings, bug-marker replays and test-room save
    // copies past the caps (keep_logs_gb / keep_logs_count / keep_replays_gb / keep_save_backups).
    void prune_old_files(double logs_gb, int logs_count, double replays_gb, int save_backups);
    void logf(const char* fmt, ...);
    // Lines written and QueryPerformanceCounter ticks spent writing them since the start (Perf: lines).
    void log_stats(uint64_t& lines, uint64_t& qpc_ticks);
    // Logs at most once every `seconds` per call site key.
    bool log_throttle(const char* key, double seconds);
    double now_seconds();
} // namespace hsvr

#define HSVR_LOG(...) ::hsvr::logf(__VA_ARGS__)
#define HSVR_LOG_EVERY(seconds, ...)                          \
    do                                                        \
    {                                                         \
        if (::hsvr::log_throttle(__FILE__ ":" HSVR_STR(__LINE__), (seconds))) ::hsvr::logf(__VA_ARGS__); \
    } while (0)
#define HSVR_STR2(x) #x
#define HSVR_STR(x) HSVR_STR2(x)
