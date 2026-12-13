#include "log.hpp"

#include <windows.h>

#include <cstdarg>
#include <cstdio>
#include <algorithm>
#include <map>
#include <vector>
#include <atomic>
#include <mutex>
#include <unordered_map>
#include <string>

namespace hsvr
{
    static std::mutex g_log_mutex;
    static std::atomic<uint64_t> g_log_lines{0}, g_log_ticks{0}; // lines written and time spent writing them (all threads)
    static FILE* g_log_file = nullptr;
    static LARGE_INTEGER g_qpc_freq{};
    static LARGE_INTEGER g_qpc_start{};

    static void anchor_function()
    {
    }

    const std::wstring& mod_dir()
    {
        static std::wstring dir = [] {
            HMODULE self = nullptr;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               reinterpret_cast<LPCWSTR>(&anchor_function),
                               &self);
            wchar_t path[MAX_PATH * 2]{};
            GetModuleFileNameW(self, path, MAX_PATH * 2 - 1);
            std::wstring p(path); // ...\Mods\HalfSwordVR\dlls\main.dll
            size_t cut = p.find_last_of(L"\\/");
            if (cut != std::wstring::npos) p.resize(cut); // ...\dlls
            cut = p.find_last_of(L"\\/");
            if (cut != std::wstring::npos) p.resize(cut + 1); // ...\HalfSwordVR\ (keeps the slash)
            return p;
        }();
        return dir;
    }

    double now_seconds()
    {
        if (g_qpc_freq.QuadPart == 0)
        {
            QueryPerformanceFrequency(&g_qpc_freq);
            QueryPerformanceCounter(&g_qpc_start);
        }
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        return double(now.QuadPart - g_qpc_start.QuadPart) / double(g_qpc_freq.QuadPart);
    }

    void log_open()
    {
        std::lock_guard<std::mutex> lock(g_log_mutex);
        if (g_log_file) return;
        now_seconds();
        std::wstring path = mod_dir() + L"HalfSwordVR.log";
        // Every earlier run is also kept in logs\ under the time it ended, so a headset session is not
        // lost to the unattended tests that follow it. HalfSwordVR.previous.log and that logs\ entry are
        // one file under two names (a hard link): a long run's log is not stored twice. How many are
        // kept is prune_old_files' job (keep_logs_*), run once the settings are read.
        WIN32_FILE_ATTRIBUTE_DATA info{};
        bool had = GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &info) != 0;
        std::wstring previous = mod_dir() + L"HalfSwordVR.previous.log";
        bool moved = had && MoveFileExW(path.c_str(), previous.c_str(), MOVEFILE_REPLACE_EXISTING);
        if (had)
        {
            std::wstring dir = mod_dir() + L"logs\\";
            CreateDirectoryW(dir.c_str(), nullptr);
            FILETIME local{};
            SYSTEMTIME st{};
            FileTimeToLocalFileTime(&info.ftLastWriteTime, &local);
            FileTimeToSystemTime(&local, &st);
            wchar_t name[64];
            swprintf(name, 64, L"HalfSwordVR-%04u-%02u-%02u_%02u-%02u-%02u.log", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
            std::wstring kept = dir + name;
            // Linked only to the moved file: HalfSwordVR.log itself is opened with "w" below, which
            // would empty every name of it. Not moved (previous.log held open): a plain copy.
            if (GetFileAttributesW(kept.c_str()) == INVALID_FILE_ATTRIBUTES)
            {
                if (!moved || !CreateHardLinkW(kept.c_str(), previous.c_str(), nullptr))
                    CopyFileW((moved ? previous : path).c_str(), kept.c_str(), TRUE);
            }
        }
        g_log_file = _wfopen(path.c_str(), L"w");
    }

    namespace
    {
        struct Entry
        {
            std::wstring name;  // file or folder name in its folder
            std::wstring stamp; // the time in its name ("2026-12-08_01-59-01"), sorts oldest first
            bool folder = false;
            int kind = 0;       // per folder: which "newest N are never deleted" group it is in
            unsigned long long bytes = 0;
        };

        unsigned long long folder_bytes(const std::wstring& dir)
        {
            unsigned long long total = 0;
            WIN32_FIND_DATAW fd{};
            HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
            if (h == INVALID_HANDLE_VALUE) return 0;
            do
            {
                std::wstring n = fd.cFileName;
                if (n == L"." || n == L"..") continue;
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) continue; // never follow a link out
                if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) total += folder_bytes(dir + L"\\" + n);
                else total += ((unsigned long long)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
            } while (FindNextFileW(h, &fd));
            FindClose(h);
            return total;
        }

        bool remove_tree(const std::wstring& dir)
        {
            WIN32_FIND_DATAW fd{};
            HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
            if (h != INVALID_HANDLE_VALUE)
            {
                do
                {
                    std::wstring n = fd.cFileName;
                    if (n == L"." || n == L"..") continue;
                    std::wstring p = dir + L"\\" + n;
                    if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && !(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) remove_tree(p);
                    else if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) RemoveDirectoryW(p.c_str());
                    else
                    {
                        if (fd.dwFileAttributes & FILE_ATTRIBUTE_READONLY) SetFileAttributesW(p.c_str(), FILE_ATTRIBUTE_NORMAL);
                        DeleteFileW(p.c_str());
                    }
                } while (FindNextFileW(h, &fd));
                FindClose(h);
            }
            return RemoveDirectoryW(dir.c_str()) != 0;
        }

        // Every entry of `dir` whose name starts with `prefix` (and ends with `suffix`, for files).
        void collect(const std::wstring& dir, const wchar_t* prefix, const wchar_t* suffix, bool folders, int kind, std::vector<Entry>& out)
        {
            WIN32_FIND_DATAW fd{};
            HANDLE h = FindFirstFileW((dir + prefix + L"*").c_str(), &fd);
            if (h == INVALID_HANDLE_VALUE) return;
            size_t plen = wcslen(prefix), slen = wcslen(suffix);
            do
            {
                std::wstring n = fd.cFileName;
                bool is_dir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
                if (is_dir != folders || (fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) continue;
                if (n.size() < plen + slen || n.compare(n.size() - slen, slen, suffix) != 0) continue;
                Entry e;
                e.name = n;
                e.stamp = n.substr(plen, n.size() - plen - slen);
                e.folder = folders;
                e.kind = kind;
                e.bytes = folders ? folder_bytes(dir + n) : (((unsigned long long)fd.nFileSizeHigh << 32) | fd.nFileSizeLow);
                out.push_back(std::move(e));
            } while (FindNextFileW(h, &fd));
            FindClose(h);
        }

        // Deletes the oldest entries until at most `max_count` of each kind are left (0 = any number)
        // and they add up to at most `max_bytes` (0 = any size). The newest `keep_newest` of each kind
        // are never deleted, whatever their size.
        void prune(const std::wstring& dir, const char* what, std::vector<Entry> list, int kinds, int max_count, unsigned long long max_bytes, int keep_newest)
        {
            std::sort(list.begin(), list.end(), [](const Entry& a, const Entry& b) { return a.stamp != b.stamp ? a.stamp < b.stamp : a.name < b.name; });
            std::vector<int> left(kinds, 0); // entries of each kind not deleted (yet)
            unsigned long long total = 0;
            for (const Entry& e : list)
            {
                left[e.kind]++;
                total += e.bytes;
            }
            std::vector<int> newer(kinds, 0); // of each kind, how many are newer than the one looked at
            std::vector<bool> protect(list.size(), false);
            for (size_t i = list.size(); i-- > 0;)
                if (newer[list[i].kind]++ < keep_newest) protect[i] = true;
            int deleted = 0;
            unsigned long long freed = 0;
            for (size_t i = 0; i < list.size(); ++i)
            {
                const Entry& e = list[i];
                bool too_many = max_count > 0 && left[e.kind] > max_count;
                bool too_big = max_bytes > 0 && total > max_bytes;
                if (!too_many && !too_big) continue;
                if (protect[i]) continue;
                std::wstring p = dir + e.name;
                bool ok = e.folder ? remove_tree(p) : DeleteFileW(p.c_str()) != 0;
                if (!ok) continue; // in use or locked: left as it is
                left[e.kind]--;
                total -= e.bytes;
                freed += e.bytes;
                deleted++;
            }
            int remaining = 0;
            for (int n : left) remaining += n;
            if (deleted)
                logf("Cleanup: %s: deleted the %d oldest (%.2f GB), kept %d (%.2f GB)", what, deleted, freed / 1e9, remaining, total / 1e9);
            else
                logf("Cleanup: %s: %d kept (%.2f GB), nothing over the cap", what, remaining, total / 1e9);
        }
    } // namespace

    void prune_old_files(double logs_gb, int logs_count, double replays_gb, int save_backups)
    {
        const auto gb = [](double v) { return v > 0.0 ? (unsigned long long)(v * 1e9) : 0ull; };
        {
            // logs\: the earlier runs' logs (HalfSwordVR-<time>.log) and deep recordings (deep-<time>\),
            // one cap for both. The newest 2 of each always stay. This run's log is HalfSwordVR.log in
            // the mod folder (not in logs\) and its deep folder is made later.
            std::wstring dir = mod_dir() + L"logs\\";
            std::vector<Entry> list;
            collect(dir, L"HalfSwordVR-", L".log", false, 0, list);
            collect(dir, L"deep-", L"", true, 1, list);
            prune(dir, "logs", std::move(list), 2, logs_count, gb(logs_gb), 2);
        }
        {
            // replays\: bug-marker replays. The newest 50 always stay.
            std::wstring dir = mod_dir() + L"replays\\";
            std::vector<Entry> list;
            collect(dir, L"replay-", L".csv", false, 0, list);
            prune(dir, "replays", std::move(list), 1, 0, gb(replays_gb), 50);
        }
        {
            // xr_layers\ofxr\: the bundled OFXR-Bridge writes a flight log per game run next to its dll
            // (ofxr_bridge.ini [diagnostics] logging_enabled=1, 32 MB cap each) and never deletes them. Newest 10 stay.
            std::wstring dir = mod_dir() + L"xr_layers\\ofxr\\";
            std::vector<Entry> list;
            collect(dir, L"ofxr-bridge-flight-", L".log", false, 0, list);
            if (!list.empty()) prune(dir, "OFXR flight logs", std::move(list), 1, 10, 0, 10);
        }
        if (save_backups > 0)
        {
            // save_backups\: the test room's copy of the save from each launch. This launch's copy is
            // made later, so it is never touched; the newest save_backups older ones stay.
            std::wstring dir = mod_dir() + L"save_backups\\";
            std::vector<Entry> list;
            collect(dir, L"GameProgress.sav.", L".bak", false, 0, list);
            prune(dir, "save backups", std::move(list), 1, save_backups, 0, save_backups);
        }
    }

    void logf(const char* fmt, ...)
    {
        char buf[2048];
        va_list args;
        va_start(args, fmt);
        vsnprintf(buf, sizeof(buf), fmt, args);
        va_end(args);
        double t = now_seconds();
        LARGE_INTEGER a;
        QueryPerformanceCounter(&a);
        std::lock_guard<std::mutex> lock(g_log_mutex);
        if (!g_log_file) return;
        fprintf(g_log_file, "[%9.3f] [t%05lu] %s\n", t, (unsigned long)GetCurrentThreadId(), buf);
        fflush(g_log_file);
        LARGE_INTEGER b;
        QueryPerformanceCounter(&b);
        g_log_lines.fetch_add(1, std::memory_order_relaxed);
        g_log_ticks.fetch_add((uint64_t)(b.QuadPart - a.QuadPart), std::memory_order_relaxed);
    }

    void log_stats(uint64_t& lines, uint64_t& qpc_ticks)
    {
        lines = g_log_lines.load(std::memory_order_relaxed);
        qpc_ticks = g_log_ticks.load(std::memory_order_relaxed);
    }

    bool log_throttle(const char* key, double seconds)
    {
        // Keyed by the call site's own string (one literal per HSVR_LOG_EVERY line, the same pointer every time):
        // the old std::map<std::string> built a string and searched by text on every call, throttled or not.
        static std::unordered_map<const char*, double> last;
        double t = now_seconds();
        std::lock_guard<std::mutex> lock(g_log_mutex);
        auto it = last.find(key);
        if (it != last.end() && t - it->second < seconds) return false;
        last[key] = t;
        return true;
    }
} // namespace hsvr
