// Which Half Sword build the mod runs on (roadmap: "Warning on an unknown game build").
//
// Two fingerprints, read without touching the game:
//  - Steam's build id: <library>\steamapps\appmanifest_<appid>.acf, the one whose installdir is the game's folder. Steam gives
//    every update of the game a new build id, content-only updates (paks, Blueprints) included, which the exe would not show.
//  - the SHA-256 of the running exe, for copies that are not in a Steam library (test copies, other stores).
// The Steam id decides when there is one; else the exe hash. The game's own version strings (GetEngineVersion /
// GetBuildVersion, e.g. ++Halfsword+Main-CL-2980) are logged and shown, but don't decide: the studio need not bump them.
// The builds the mod was tested on: known_builds.inc (built in) plus ini game_builds_known.
#include "game_build.hpp"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <mutex>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <bcrypt.h>
#include <thread>
#pragma comment(lib, "bcrypt.lib")
#include "log.hpp"
#else
#define HSVR_LOG(...) ((void)0)
#endif

namespace hsvr
{
    namespace
    {
        const char* const kBuiltinKnown[] = {
#include "known_builds.inc"
            nullptr};

        std::string lower(std::string s)
        {
            for (char& c : s) c = (char)std::tolower((unsigned char)c);
            return s;
        }
        std::string trim(const std::string& s)
        {
            size_t a = 0, b = s.size();
            while (a < b && std::isspace((unsigned char)s[a])) ++a;
            while (b > a && std::isspace((unsigned char)s[b - 1])) --b;
            return s.substr(a, b - a);
        }
    } // namespace

    bool acf_read(const std::string& text, std::string& appid, std::string& installdir, std::string& buildid)
    {
        appid.clear(), installdir.clear(), buildid.clear();
        int depth = 0;
        std::string key;
        bool have_key = false;
        for (size_t i = 0; i < text.size();)
        {
            char c = text[i];
            if (c == '/' && i + 1 < text.size() && text[i + 1] == '/')
            {
                while (i < text.size() && text[i] != '\n') ++i;
                continue;
            }
            if (c == '{')
            {
                if (depth == 1) have_key = false; // a nested block's name, not a value
                ++depth, ++i;
                continue;
            }
            if (c == '}')
            {
                --depth, ++i;
                have_key = false;
                if (depth <= 0 && (!appid.empty() || !buildid.empty())) break; // end of AppState
                continue;
            }
            if (c != '"')
            {
                ++i;
                continue;
            }
            std::string s;
            ++i;
            while (i < text.size() && text[i] != '"')
            {
                if (text[i] == '\\' && i + 1 < text.size()) ++i;
                s.push_back(text[i++]);
            }
            ++i; // closing quote
            if (depth != 1) continue;
            if (!have_key)
            {
                key = lower(s);
                have_key = true;
                continue;
            }
            have_key = false;
            if (key == "appid") appid = s;
            else if (key == "installdir") installdir = s;
            else if (key == "buildid") buildid = s;
        }
        return !buildid.empty();
    }

    std::vector<std::string> split_fingerprints(const std::string& list)
    {
        std::vector<std::string> out;
        size_t at = 0;
        while (at <= list.size())
        {
            size_t comma = list.find(',', at);
            if (comma == std::string::npos) comma = list.size();
            std::string one = lower(trim(list.substr(at, comma - at)));
            if (!one.empty()) out.push_back(one);
            at = comma + 1;
        }
        return out;
    }

    int game_build_decide(const std::vector<std::string>& known_list, const std::string& steam_buildid, const std::string& exe_sha256, int& source)
    {
        if (!steam_buildid.empty())
        {
            source = 2;
            const std::string want = "steam:" + lower(trim(steam_buildid));
            return std::find(known_list.begin(), known_list.end(), want) != known_list.end() ? 1 : 0;
        }
        if (!exe_sha256.empty())
        {
            source = 1;
            const std::string hash = lower(exe_sha256);
            for (const std::string& k : known_list)
            {
                if (k.compare(0, 4, "exe:") != 0) continue;
                std::string h = k.substr(4);
                if (h.size() >= 12 && hash.compare(0, h.size(), h) == 0) return 1;
            }
            return 0;
        }
        source = 0;
        return 0;
    }

#ifdef _WIN32
    namespace
    {
        std::mutex g_mu;
        GameBuildInfo g_info;
        bool g_started = false, g_hash_done = false;

        std::string narrow(const std::wstring& w)
        {
            if (w.empty()) return {};
            int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
            std::string s(n, '\0');
            WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), n, nullptr, nullptr);
            return s;
        }
        std::wstring widen(const std::string& s)
        {
            if (s.empty()) return {};
            int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
            std::wstring w(n, L'\0');
            MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), w.data(), n);
            return w;
        }
        std::wstring parent(std::wstring p)
        {
            while (!p.empty() && (p.back() == L'\\' || p.back() == L'/')) p.pop_back();
            size_t cut = p.find_last_of(L"\\/");
            return cut == std::wstring::npos ? std::wstring() : p.substr(0, cut);
        }
        std::wstring leaf(std::wstring p)
        {
            while (!p.empty() && (p.back() == L'\\' || p.back() == L'/')) p.pop_back();
            size_t cut = p.find_last_of(L"\\/");
            return cut == std::wstring::npos ? p : p.substr(cut + 1);
        }
        bool read_text(const std::wstring& path, std::string& out)
        {
            HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, 0, nullptr);
            if (f == INVALID_HANDLE_VALUE) return false;
            LARGE_INTEGER size{};
            GetFileSizeEx(f, &size);
            out.clear();
            if (size.QuadPart > 0 && size.QuadPart < (1 << 20))
            {
                out.resize((size_t)size.QuadPart);
                DWORD got = 0;
                ReadFile(f, out.data(), (DWORD)out.size(), &got, nullptr);
                out.resize(got);
            }
            CloseHandle(f);
            return !out.empty();
        }

        std::string sha256_file(const std::wstring& path)
        {
            HANDLE f = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
            if (f == INVALID_HANDLE_VALUE) return {};
            BCRYPT_ALG_HANDLE alg = nullptr;
            BCRYPT_HASH_HANDLE h = nullptr;
            std::string hex;
            if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) == 0 && BCryptCreateHash(alg, &h, nullptr, 0, nullptr, 0, 0) == 0)
            {
                std::vector<unsigned char> buf(1 << 20);
                DWORD got = 0;
                bool ok = true;
                while (ReadFile(f, buf.data(), (DWORD)buf.size(), &got, nullptr) && got > 0)
                    if (BCryptHashData(h, buf.data(), got, 0) != 0)
                    {
                        ok = false;
                        break;
                    }
                unsigned char digest[32];
                if (ok && BCryptFinishHash(h, digest, sizeof digest, 0) == 0)
                {
                    static const char* d = "0123456789abcdef";
                    for (unsigned char b : digest) hex.push_back(d[b >> 4]), hex.push_back(d[b & 15]);
                }
            }
            if (h) BCryptDestroyHash(h);
            if (alg) BCryptCloseAlgorithmProvider(alg, 0);
            CloseHandle(f);
            return hex;
        }

        // The Steam manifest whose installdir is the game's folder: <root>\..\..\appmanifest_*.acf.
        void read_steam(const std::wstring& root, GameBuildInfo& info, std::string& note)
        {
            const std::wstring folder = leaf(root);
            const std::wstring steamapps = parent(parent(root));
            if (folder.empty() || steamapps.empty())
            {
                note = "no Steam library above the game folder";
                return;
            }
            WIN32_FIND_DATAW fd{};
            HANDLE find = FindFirstFileW((steamapps + L"\\appmanifest_*.acf").c_str(), &fd);
            if (find == INVALID_HANDLE_VALUE)
            {
                note = "no Steam app manifest in " + narrow(steamapps);
                return;
            }
            const std::string want = lower(narrow(folder));
            do
            {
                std::string text, appid, dir, build;
                if (!read_text(steamapps + L"\\" + fd.cFileName, text) || !acf_read(text, appid, dir, build)) continue;
                if (lower(dir) != want) continue;
                info.steam_appid = appid;
                info.steam_buildid = build;
                note = "Steam manifest " + narrow(fd.cFileName);
                break;
            } while (FindNextFileW(find, &fd));
            FindClose(find);
            if (info.steam_buildid.empty() && note.empty()) note = "no Steam app manifest names the folder \"" + narrow(folder) + "\"";
        }
        std::string g_steam_note;
        std::string g_extra;
        bool g_forget = false;
        // Under g_mu. The Steam id decides on its own; without one, the hash (once it is in).
        void decide_locked()
        {
            if (g_info.known != -1) return;
            if (g_info.steam_buildid.empty() && !g_hash_done) return;
            std::vector<std::string> list;
            if (!g_forget)
                for (const char* const* k = kBuiltinKnown; *k; ++k)
                    for (const std::string& s : split_fingerprints(*k)) list.push_back(s);
            for (const std::string& s : split_fingerprints(g_extra)) list.push_back(s);
            int source = 0;
            g_info.known = game_build_decide(list, g_info.steam_buildid, g_info.exe_sha256, source);
            g_info.source = source;
            if (source == 2) g_info.why = "Steam build " + g_info.steam_buildid;
            else if (source == 1) g_info.why = "exe " + g_info.exe_sha256.substr(0, 12);
            else g_info.why = "the build could not be identified";
            HSVR_LOG("Game build: %s -> %s (%d tested build fingerprint(s)%s)", g_info.why.c_str(),
                     g_info.known == 1 ? "a build the mod was tested on" : "NOT a build the mod was tested on: things may break", (int)list.size(),
                     g_forget ? ", built-in list ignored (dev_build_forget_builtin)" : "");
        }
    } // namespace

    void game_build_start(const std::string& game_root_override, const std::string& extra_known, bool forget_builtin)
    {
        std::lock_guard<std::mutex> lock(g_mu);
        if (g_started) return;
        g_started = true;
        g_extra = extra_known;
        g_forget = forget_builtin;
        wchar_t path[MAX_PATH * 2]{};
        GetModuleFileNameW(nullptr, path, MAX_PATH * 2 - 1);
        const std::wstring exe(path); // <root>\HalfswordUE5\Binaries\Win64\HalfswordUE5-Win64-Shipping.exe
        std::wstring root = game_root_override.empty() ? parent(parent(parent(parent(exe)))) : widen(game_root_override);
        read_steam(root, g_info, g_steam_note);
        HSVR_LOG("Game build: exe %s; game folder %s%s; %s%s%s", narrow(exe).c_str(), narrow(root).c_str(), game_root_override.empty() ? "" : " (dev_build_game_root)",
                 g_steam_note.c_str(), g_info.steam_buildid.empty() ? "" : ", Steam build id ", g_info.steam_buildid.c_str());
        decide_locked();
        std::thread([exe] {
            double t0 = now_seconds();
            std::string hex = sha256_file(exe);
            std::lock_guard<std::mutex> l(g_mu);
            g_info.exe_sha256 = hex;
            g_hash_done = true;
            g_info.done = true;
            HSVR_LOG("Game build: exe SHA-256 %s (%.2f s)", hex.empty() ? "could not be read" : hex.c_str(), now_seconds() - t0);
            decide_locked();
        }).detach();
    }

    void game_build_set_engine_strings(const std::string& engine_version, const std::string& build_version)
    {
        std::lock_guard<std::mutex> lock(g_mu);
        g_info.engine_version = engine_version;
        g_info.build_version = build_version;
        HSVR_LOG("Game build: engine version \"%s\", build version \"%s\"", engine_version.c_str(), build_version.c_str());
    }

    GameBuildInfo game_build_poll()
    {
        std::lock_guard<std::mutex> lock(g_mu);
        return g_info;
    }
#endif
} // namespace hsvr
