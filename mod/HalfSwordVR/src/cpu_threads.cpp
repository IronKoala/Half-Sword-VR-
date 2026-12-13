// See cpu_threads.hpp.
#include "cpu_threads.hpp"

#include <cstdint>

#include "config.hpp"
#include "log.hpp"

#include <windows.h>
#include <tlhelp32.h>
#include <intrin.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <thread>
#include <vector>

#pragma comment(lib, "PowrProf.lib")
extern "C" __declspec(dllimport) LONG __stdcall CallNtPowerInformation(int InformationLevel, void* InputBuffer, ULONG InputBufferLength,
                                                                       void* OutputBuffer, ULONG OutputBufferLength);

namespace hsvr::cpu
{
    namespace
    {
        constexpr int kMaxCpu = 64; // one processor group; the log says when the machine has more

        std::atomic<DWORD> g_game_tid{0}, g_render_tid{0};
        std::atomic<uint64_t> g_game_frames{0};
        std::array<std::atomic<uint32_t>, kMaxCpu> g_game_on{}, g_render_on{};
        std::atomic<bool> g_started{false};

        // ---- Processor layout ------------------------------------------------------------------------------------
        struct Core
        {
            KAFFINITY mask = 0;  // its logical CPUs (group 0)
            int efficiency = 0;  // Windows EfficiencyClass: higher = faster core (P-core on hybrid chips)
            int first = 0;       // lowest logical CPU
            int count = 0;       // logical CPUs (2 with SMT)
            unsigned max_mhz = 0;
        };
        std::vector<Core> g_cores;
        int g_logical = 0;
        int g_groups = 1;

        struct PowerInfo { ULONG Number, MaxMhz, CurrentMhz, MhzLimit, MaxIdleState, CurrentIdleState; };

        std::string cpu_brand()
        {
            int r[4] = {};
            char b[49] = {};
            __cpuid(r, 0x80000000);
            if ((unsigned)r[0] < 0x80000004) return "unknown";
            for (int i = 0; i < 3; ++i)
            {
                __cpuid(r, 0x80000002 + i);
                std::memcpy(b + 16 * i, r, 16);
            }
            std::string s(b);
            while (!s.empty() && s.front() == ' ') s.erase(s.begin());
            return s;
        }

        void read_layout()
        {
            DWORD len = 0;
            GetLogicalProcessorInformationEx(RelationProcessorCore, nullptr, &len);
            std::vector<uint8_t> buf(len);
            if (!len || !GetLogicalProcessorInformationEx(RelationProcessorCore, reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(buf.data()), &len))
                return;
            for (DWORD off = 0; off < len;)
            {
                auto* p = reinterpret_cast<PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX>(buf.data() + off);
                off += p->Size;
                if (p->Relationship != RelationProcessorCore) continue;
                for (WORD g = 0; g < p->Processor.GroupCount; ++g)
                {
                    const GROUP_AFFINITY& ga = p->Processor.GroupMask[g];
                    if (ga.Group != 0)
                    {
                        g_groups = (std::max)(g_groups, (int)ga.Group + 1);
                        continue;
                    }
                    Core c;
                    c.mask = ga.Mask;
                    c.efficiency = p->Processor.EfficiencyClass;
                    c.count = (int)__popcnt64(ga.Mask);
                    unsigned long first = 0;
                    _BitScanForward64(&first, ga.Mask);
                    c.first = (int)first;
                    g_cores.push_back(c);
                    g_logical += c.count;
                }
            }
            std::sort(g_cores.begin(), g_cores.end(), [](const Core& a, const Core& b) { return a.first < b.first; });
            std::vector<PowerInfo> pi(g_logical > 0 ? g_logical : 1);
            if (CallNtPowerInformation(11 /* ProcessorInformation */, nullptr, 0, pi.data(), (ULONG)(pi.size() * sizeof(PowerInfo))) == 0)
                for (Core& c : g_cores)
                    for (const PowerInfo& p : pi)
                        if ((int)p.Number < kMaxCpu && (c.mask >> p.Number & 1)) c.max_mhz = (std::max)(c.max_mhz, (unsigned)p.MaxMhz);
        }

        void log_layout()
        {
            int top = 0, bottom = 1 << 30;
            for (const Core& c : g_cores) top = (std::max)(top, c.efficiency), bottom = (std::min)(bottom, c.efficiency);
            int fast = 0;
            for (const Core& c : g_cores) fast += c.efficiency == top;
            HSVR_LOG("CPU: %s; %d cores, %d logical CPUs, %d processor group(s); %d fast cores (efficiency class %d)%s", cpu_brand().c_str(),
                     (int)g_cores.size(), g_logical, g_groups, fast, top, top != bottom ? ", the rest efficient cores" : "");
            std::string line;
            for (size_t i = 0; i < g_cores.size(); ++i)
            {
                const Core& c = g_cores[i];
                char b[96];
                if (c.count > 1)
                    snprintf(b, sizeof b, "%sc%zu=cpu%d+%d e%d %uMHz", line.empty() ? "" : ", ", i, c.first, c.first + 1, c.efficiency, c.max_mhz);
                else
                    snprintf(b, sizeof b, "%sc%zu=cpu%d e%d %uMHz", line.empty() ? "" : ", ", i, c.first, c.efficiency, c.max_mhz);
                line += b;
            }
            HSVR_LOG("CPU cores: %s", line.c_str());
            DWORD_PTR pm = 0, sm = 0;
            GetProcessAffinityMask(GetCurrentProcess(), &pm, &sm);
            HSVR_LOG("CPU: game process allowed CPUs %llx, priority class %lx", (unsigned long long)pm, GetPriorityClass(GetCurrentProcess()));
        }

        // ---- How busy each logical CPU was ----------------------------------------------------------------------
        struct ProcPerf { LARGE_INTEGER Idle, Kernel, User, Dpc, Interrupt; ULONG InterruptCount; };
        using NtQuerySystemInformationFn = LONG(NTAPI*)(ULONG, PVOID, ULONG, PULONG);
        NtQuerySystemInformationFn g_ntqsi = nullptr;
        std::vector<ProcPerf> g_last_perf;
        std::vector<double> g_busy; // 0..1 over the last period, per logical CPU

        void sample_busy()
        {
            if (!g_ntqsi || g_logical <= 0) return;
            std::vector<ProcPerf> now(g_logical);
            ULONG got = 0;
            if (g_ntqsi(8 /* SystemProcessorPerformanceInformation */, now.data(), (ULONG)(now.size() * sizeof(ProcPerf)), &got) != 0) return;
            now.resize(got / sizeof(ProcPerf));
            if (g_last_perf.size() == now.size())
            {
                g_busy.assign(now.size(), 0.0);
                for (size_t i = 0; i < now.size(); ++i)
                {
                    double idle = (double)(now[i].Idle.QuadPart - g_last_perf[i].Idle.QuadPart);
                    double all = (double)(now[i].Kernel.QuadPart - g_last_perf[i].Kernel.QuadPart + now[i].User.QuadPart - g_last_perf[i].User.QuadPart);
                    g_busy[i] = all > 0.0 ? (std::max)(0.0, (std::min)(1.0, 1.0 - idle / all)) : 0.0;
                }
            }
            g_last_perf = std::move(now);
        }

        // ---- The game's threads ---------------------------------------------------------------------------------
        using GetThreadDescriptionFn = HRESULT(WINAPI*)(HANDLE, PWSTR*);
        GetThreadDescriptionFn g_get_desc = nullptr;

        struct Thread
        {
            HANDLE h = nullptr;
            std::string name;
            uint64_t cpu_100ns = 0; // kernel + user at the last look
            double ms = 0.0;        // this period, a frame
            double share = 0.0;     // this period, of one CPU
            // Placement the mod changed, to put back.
            bool moved = false;
            KAFFINITY orig_mask = 0;
            PROCESSOR_NUMBER orig_ideal{};
            KAFFINITY mask_set = 0;
        };
        std::map<DWORD, Thread> g_threads;

        std::string narrow_name(const wchar_t* w)
        {
            std::string s;
            for (; w && *w; ++w) s.push_back(*w < 128 ? (char)*w : '?');
            return s;
        }

        // "Foreground Worker #12" -> "Foreground Worker"; "RenderThread 1" -> "RenderThread".
        std::string group_of(const std::string& name)
        {
            std::string g = name;
            while (!g.empty() && (isdigit((unsigned char)g.back()) || g.back() == '#' || g.back() == ' ')) g.pop_back();
            return g.empty() ? std::string("(unnamed)") : g;
        }

        void refresh_threads()
        {
            DWORD pid = GetCurrentProcessId();
            HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
            if (snap == INVALID_HANDLE_VALUE) return;
            std::vector<DWORD> alive;
            THREADENTRY32 te{sizeof te};
            for (BOOL ok = Thread32First(snap, &te); ok; ok = Thread32Next(snap, &te))
            {
                if (te.th32OwnerProcessID != pid) continue;
                alive.push_back(te.th32ThreadID);
                Thread& t = g_threads[te.th32ThreadID];
                if (!t.h)
                    t.h = OpenThread(THREAD_QUERY_INFORMATION | THREAD_SET_INFORMATION, FALSE, te.th32ThreadID);
                if (t.h && t.name.empty() && g_get_desc)
                {
                    PWSTR d = nullptr;
                    if (SUCCEEDED(g_get_desc(t.h, &d)) && d)
                    {
                        t.name = narrow_name(d);
                        LocalFree(d);
                    }
                }
            }
            CloseHandle(snap);
            std::sort(alive.begin(), alive.end());
            for (auto it = g_threads.begin(); it != g_threads.end();)
            {
                if (!std::binary_search(alive.begin(), alive.end(), it->first))
                {
                    if (it->second.h) CloseHandle(it->second.h);
                    it = g_threads.erase(it);
                }
                else
                    ++it;
            }
        }

        void measure_threads(double seconds, double frames)
        {
            for (auto& [tid, t] : g_threads)
            {
                FILETIME c, e, k, u;
                if (!t.h || !GetThreadTimes(t.h, &c, &e, &k, &u)) continue;
                uint64_t now = ((uint64_t)k.dwHighDateTime << 32 | k.dwLowDateTime) + ((uint64_t)u.dwHighDateTime << 32 | u.dwLowDateTime);
                uint64_t used = t.cpu_100ns ? now - t.cpu_100ns : 0;
                t.cpu_100ns = now;
                t.share = seconds > 0.0 ? used * 1e-7 / seconds : 0.0;
                t.ms = frames > 0.0 ? used * 1e-4 / frames : 0.0;
            }
        }

        DWORD find_named(const char* name)
        {
            for (auto& [tid, t] : g_threads)
                if (t.name == name) return tid;
            return 0;
        }

        // The render thread as the stereo device saw it, else by the engine's name for it ("RenderThread N").
        DWORD render_thread()
        {
            if (DWORD tid = g_render_tid.load()) return tid;
            for (auto& [tid, t] : g_threads)
                if (t.name.rfind("RenderThread", 0) == 0) return tid;
            return 0;
        }

        std::string ran_on(std::array<std::atomic<uint32_t>, kMaxCpu>& hist)
        {
            std::vector<std::pair<uint32_t, int>> v;
            uint32_t all = 0;
            for (int i = 0; i < kMaxCpu; ++i)
            {
                uint32_t n = hist[i].exchange(0);
                if (n) v.push_back({n, i}), all += n;
            }
            std::sort(v.rbegin(), v.rend());
            std::string s;
            for (size_t i = 0; i < v.size() && i < 4; ++i)
            {
                char b[32];
                snprintf(b, sizeof b, "%scpu%d %.0f%%", s.empty() ? "" : " ", v[i].second, 100.0 * v[i].first / all);
                s += b;
            }
            if (v.size() > 4) s += " ...";
            return s.empty() ? std::string("-") : s;
        }

        std::string describe(DWORD tid)
        {
            auto it = g_threads.find(tid);
            if (it == g_threads.end() || !it->second.h) return "not found";
            Thread& t = it->second;
            GROUP_AFFINITY ga{};
            PROCESSOR_NUMBER ideal{};
            GetThreadGroupAffinity(t.h, &ga);
            GetThreadIdealProcessorEx(t.h, &ideal);
            char b[192];
            snprintf(b, sizeof b, "\"%s\" %.2f ms a frame (%.0f%% of a CPU), priority %d, allowed %llx, ideal cpu%u", t.name.c_str(), t.ms, 100.0 * t.share,
                     GetThreadPriority(t.h), (unsigned long long)ga.Mask, (unsigned)ideal.Number);
            return b;
        }

        // ---- Moving threads -------------------------------------------------------------------------------------
        int g_applied_mode = 0;
        bool g_applied_workers_off = false;
        DWORD g_applied_render = 0, g_applied_game = 0, g_applied_rhi = 0;
        KAFFINITY g_reserved = 0;

        void move_thread(Thread& t, KAFFINITY mask)
        {
            if (!t.h || t.mask_set == mask) return;
            GROUP_AFFINITY ga{};
            PROCESSOR_NUMBER ideal{};
            if (!t.moved)
            {
                if (!GetThreadGroupAffinity(t.h, &ga) || !GetThreadIdealProcessorEx(t.h, &ideal)) return;
                t.orig_mask = ga.Mask;
                t.orig_ideal = ideal;
            }
            if (!SetThreadAffinityMask(t.h, mask)) return;
            unsigned long first = 0;
            _BitScanForward64(&first, mask);
            PROCESSOR_NUMBER want{0, (BYTE)first, 0};
            SetThreadIdealProcessorEx(t.h, &want, nullptr);
            t.moved = true;
            t.mask_set = mask;
        }

        void put_back_all()
        {
            for (auto& [tid, t] : g_threads)
            {
                if (!t.moved || !t.h) continue;
                SetThreadAffinityMask(t.h, t.orig_mask);
                SetThreadIdealProcessorEx(t.h, &t.orig_ideal, nullptr);
                t.moved = false;
                t.mask_set = 0;
            }
            g_reserved = 0;
            g_applied_mode = 0;
            g_applied_render = g_applied_game = g_applied_rhi = 0;
        }

        bool is_worker(const std::string& name) { return name.find("Worker") != std::string::npos; }

        void place(int mode, bool workers_off)
        {
            DWORD render = render_thread(), game = g_game_tid.load(), rhi = find_named("RHIThread");
            if (mode <= 0 || !render || g_busy.empty())
            {
                if (g_applied_mode) HSVR_LOG("CPU place: off; every moved thread is back where the engine put it");
                put_back_all();
                return;
            }
            bool same = mode == g_applied_mode && workers_off == g_applied_workers_off && render == g_applied_render &&
                        (mode < 2 || (game == g_applied_game && rhi == g_applied_rhi));
            if (!same)
            {
                put_back_all();
                // Fast cores the process may use; core 0 last (it takes most of the system's interrupts).
                DWORD_PTR pm = 0, sm = 0;
                GetProcessAffinityMask(GetCurrentProcess(), &pm, &sm);
                int top = 0;
                for (const Core& c : g_cores) top = (std::max)(top, c.efficiency);
                std::vector<const Core*> fast;
                for (const Core& c : g_cores)
                    if (c.efficiency == top && (c.mask & pm) == c.mask) fast.push_back(&c);
                auto load = [](const Core* c) {
                    double s = 0.0;
                    for (int i = 0; i < (int)g_busy.size(); ++i)
                        if (c->mask >> i & 1) s += g_busy[i];
                    return s + (c->first == 0 ? 10.0 : 0.0);
                };
                std::sort(fast.begin(), fast.end(), [&](const Core* a, const Core* b) { return load(a) < load(b); });
                std::vector<std::pair<DWORD, const char*>> want = {{render, "render thread"}};
                if (mode >= 2)
                {
                    want.insert(want.begin(), {game, "game thread"});
                    if (rhi) want.push_back({rhi, "RHI thread"});
                }
                // Leave the task workers at least half the fast cores.
                if ((int)fast.size() < 2 * (int)want.size())
                {
                    HSVR_LOG("CPU place: not moving anything: %d fast cores for %d threads (needs twice as many)", (int)fast.size(), (int)want.size());
                    g_applied_mode = mode, g_applied_workers_off = workers_off, g_applied_render = render, g_applied_game = game, g_applied_rhi = rhi;
                    return;
                }
                std::string line;
                for (size_t i = 0; i < want.size(); ++i)
                {
                    auto it = g_threads.find(want[i].first);
                    if (it == g_threads.end()) continue;
                    move_thread(it->second, fast[i]->mask);
                    if (!it->second.moved) continue;
                    g_reserved |= fast[i]->mask;
                    char b[128];
                    snprintf(b, sizeof b, "%s%s -> cpu%d%s (was %.0f%% busy)", line.empty() ? "" : ", ", want[i].second, fast[i]->first,
                             fast[i]->count > 1 ? "+sibling" : "", 100.0 * (load(fast[i]) - (fast[i]->first == 0 ? 10.0 : 0.0)) / fast[i]->count);
                    line += b;
                }
                HSVR_LOG("CPU place %d: %s; task workers %s", mode, line.c_str(), workers_off ? "kept off those cores" : "left anywhere");
                g_applied_mode = mode, g_applied_workers_off = workers_off, g_applied_render = render, g_applied_game = game, g_applied_rhi = rhi;
            }
            // Workers (also ones that start later) stay off the reserved cores.
            if (workers_off && g_reserved)
                for (auto& [tid, t] : g_threads)
                {
                    if (t.moved || !t.h || !is_worker(t.name)) continue;
                    GROUP_AFFINITY ga{};
                    if (!GetThreadGroupAffinity(t.h, &ga)) continue;
                    KAFFINITY m = ga.Mask & ~g_reserved;
                    if (m && m != ga.Mask) move_thread(t, m);
                }
        }

        void power_throttling(bool off)
        {
            static int applied = -1;
            if (applied == (int)off) return;
            PROCESS_POWER_THROTTLING_STATE s{};
            s.Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
            s.ControlMask = off ? PROCESS_POWER_THROTTLING_EXECUTION_SPEED : 0; // 0 = let Windows decide again
            s.StateMask = 0;
            if (SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling, &s, sizeof s))
            {
                applied = (int)off;
                HSVR_LOG("CPU: Windows power throttling (EcoQoS) %s", off ? "turned off for the game: full speed even when its window is not in front" : "left to Windows");
            }
        }

        // ---- The watcher thread ---------------------------------------------------------------------------------
        void report(double seconds, double frames)
        {
            const Config& cfg = config();
            HWND fg = GetForegroundWindow();
            DWORD fg_pid = 0;
            if (fg) GetWindowThreadProcessId(fg, &fg_pid);
            std::string busy;
            for (size_t i = 0; i < g_busy.size(); ++i)
            {
                char b[16];
                snprintf(b, sizeof b, "%s%.0f", i ? " " : "", 100.0 * g_busy[i]);
                busy += b;
            }
            HSVR_LOG("CPU busy %% per logical CPU over %.0f s (cpu0 first): %s; game window %s", seconds, busy.c_str(),
                     fg_pid == GetCurrentProcessId() ? "in front" : "not in front");
            DWORD game = g_game_tid.load(), render = render_thread(), rhi = find_named("RHIThread");
            HSVR_LOG("CPU game thread %s, ran on %s", describe(game).c_str(), ran_on(g_game_on).c_str());
            HSVR_LOG("CPU render thread %s, ran on %s", render ? describe(render).c_str() : "not seen yet", ran_on(g_render_on).c_str());
            if (rhi) HSVR_LOG("CPU RHI thread %s", describe(rhi).c_str());
            if (!cfg.cpu_log_all) return;
            // Every other thread, by name group, busiest first.
            struct Group { int n = 0; double ms = 0.0, share = 0.0, top = 0.0; };
            std::map<std::string, Group> groups;
            for (auto& [tid, t] : g_threads)
            {
                if (tid == game || tid == render || tid == rhi) continue;
                Group& g = groups[group_of(t.name)];
                ++g.n, g.ms += t.ms, g.share += t.share, g.top = (std::max)(g.top, t.share);
            }
            std::vector<std::pair<std::string, Group>> v(groups.begin(), groups.end());
            std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.second.share > b.second.share; });
            std::string line;
            for (auto& [name, g] : v)
            {
                if (g.share < 0.01 && line.size() > 0) continue;
                if (line.size() > 900) break;
                char b[160];
                snprintf(b, sizeof b, "%s%s x%d %.2f ms (%.0f%% of a CPU, busiest %.0f%%)", line.empty() ? "" : "; ", name.c_str(), g.n, g.ms,
                         100.0 * g.share, 100.0 * g.top);
                line += b;
            }
            HSVR_LOG("CPU other threads (ms a frame): %s; %d threads in all", line.c_str(), (int)g_threads.size());
        }

        void watcher()
        {
            SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
            using SetThreadDescriptionFn = HRESULT(WINAPI*)(HANDLE, PCWSTR);
            if (HMODULE k = GetModuleHandleW(L"kernel32.dll"))
                if (auto set = reinterpret_cast<SetThreadDescriptionFn>(GetProcAddress(k, "SetThreadDescription"))) set(GetCurrentThread(), L"HalfSwordVR CPU watch");
            read_layout();
            log_layout();
            double last = now_seconds();
            uint64_t last_frames = g_game_frames.load();
            sample_busy();
            refresh_threads();
            measure_threads(0.0, 0.0);
            for (;;)
            {
                const Config& cfg = config();
                double period = cfg.perf_log_seconds > 0.0 ? cfg.perf_log_seconds : 10.0;
                Sleep((DWORD)(1000.0 * (std::min)(period, 2.0)));
                double now = now_seconds();
                if (now - last < period) continue;
                uint64_t frames = g_game_frames.load();
                sample_busy();
                refresh_threads();
                measure_threads(now - last, (double)(frames - last_frames));
                power_throttling(cfg.cpu_no_throttle);
                place(cfg.cpu_place, cfg.cpu_place_workers_off);
                if (cfg.cpu_log && cfg.perf_log_seconds > 0.0) report(now - last, (double)(frames - last_frames));
                last = now, last_frames = frames;
            }
        }
    } // namespace

    void note_game_thread()
    {
        DWORD tid = GetCurrentThreadId();
        if (g_game_tid.load(std::memory_order_relaxed) != tid) g_game_tid = tid;
        g_game_frames.fetch_add(1, std::memory_order_relaxed);
        DWORD c = GetCurrentProcessorNumber();
        if (c < kMaxCpu) g_game_on[c].fetch_add(1, std::memory_order_relaxed);
    }

    void note_render_thread()
    {
        DWORD tid = GetCurrentThreadId();
        if (g_render_tid.load(std::memory_order_relaxed) != tid) g_render_tid = tid;
        DWORD c = GetCurrentProcessorNumber();
        if (c < kMaxCpu) g_render_on[c].fetch_add(1, std::memory_order_relaxed);
    }

    void start()
    {
        if (g_started.exchange(true)) return;
        if (HMODULE nt = GetModuleHandleW(L"ntdll.dll")) g_ntqsi = reinterpret_cast<NtQuerySystemInformationFn>(GetProcAddress(nt, "NtQuerySystemInformation"));
        if (HMODULE k = GetModuleHandleW(L"kernel32.dll")) g_get_desc = reinterpret_cast<GetThreadDescriptionFn>(GetProcAddress(k, "GetThreadDescription"));
        std::thread(watcher).detach();
    }
} // namespace hsvr::cpu
