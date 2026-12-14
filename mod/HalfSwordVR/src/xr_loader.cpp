#include "xr_loader.hpp"

#include "log.hpp"

#include <openxr/openxr_loader_negotiation.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace hsvr
{
    static std::wstring read_active_runtime_manifest()
    {
        HKEY key = nullptr;
        if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\Khronos\\OpenXR\\1", 0, KEY_READ | KEY_WOW64_64KEY, &key) != ERROR_SUCCESS)
        {
            return {};
        }
        wchar_t value[1024]{};
        DWORD size = sizeof(value) - sizeof(wchar_t);
        DWORD type = 0;
        LSTATUS status = RegQueryValueExW(key, L"ActiveRuntime", nullptr, &type, reinterpret_cast<LPBYTE>(value), &size);
        RegCloseKey(key);
        if (status != ERROR_SUCCESS || (type != REG_SZ && type != REG_EXPAND_SZ)) return {};
        return value;
    }

    static std::string read_text_file(const std::wstring& path)
    {
        FILE* f = _wfopen(path.c_str(), L"rb");
        if (!f) return {};
        std::string text;
        char buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), f)) > 0) text.append(buf, n);
        fclose(f);
        return text;
    }

    // Reads the string value of "key" in a small JSON manifest, searching from position `from`.
    // When the value is an object instead of a string (some layers write disable_environment as
    // {"NAME": "1"}), the first key inside it is returned. Empty when the key is missing.
    static std::string json_string(const std::string& text, const char* key, size_t from = 0)
    {
        std::string quoted = std::string("\"") + key + "\"";
        size_t at = text.find(quoted, from);
        if (at == std::string::npos) return {};
        size_t colon = text.find(':', at + quoted.size());
        if (colon == std::string::npos) return {};
        size_t open = text.find_first_not_of(" \t\r\n", colon + 1);
        if (open == std::string::npos) return {};
        if (text[open] == '{') open = text.find('"', open);
        if (open == std::string::npos || text[open] != '"') return {};
        std::string out;
        for (size_t i = open + 1; i < text.size(); ++i)
        {
            char c = text[i];
            if (c == '"') break;
            if (c == '\\' && i + 1 < text.size())
            {
                char e = text[++i];
                out.push_back(e == '/' ? '/' : e == '\\' ? '\\' : e);
                continue;
            }
            out.push_back(c);
        }
        return out;
    }

    // Pulls the string value of "library_path" out of the runtime manifest (a small JSON file).
    static std::string manifest_library_path(const std::wstring& manifest)
    {
        return json_string(read_text_file(manifest), "library_path");
    }

    static std::wstring widen(const std::string& s)
    {
        if (s.empty()) return {};
        int len = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
        std::wstring w((size_t)len, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), w.data(), len);
        return w;
    }

    static std::string narrow(const std::wstring& w)
    {
        if (w.empty()) return {};
        int len = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
        std::string s((size_t)len, '\0');
        WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), s.data(), len, nullptr, nullptr);
        return s;
    }

    // A manifest's library_path made absolute: a relative path is relative to the manifest's folder.
    static std::wstring library_beside(const std::wstring& manifest, const std::string& lib)
    {
        std::wstring lib_path = widen(lib);
        for (auto& ch : lib_path)
        {
            if (ch == L'/') ch = L'\\';
        }
        bool absolute = lib_path.size() > 2 && (lib_path[1] == L':' || (lib_path[0] == L'\\' && lib_path[1] == L'\\'));
        if (!absolute)
        {
            std::wstring dir = manifest;
            size_t cut = dir.find_last_of(L"\\/");
            dir = cut == std::wstring::npos ? L"" : dir.substr(0, cut + 1);
            lib_path = dir + lib_path;
        }
        wchar_t full[1024]{};
        if (GetFullPathNameW(lib_path.c_str(), 1023, full, nullptr) > 0) lib_path = full;
        return lib_path;
    }

    // ------------------------------------------------------------------------ API layers --
    namespace
    {
        struct Layer
        {
            std::string name;
            PFN_xrGetInstanceProcAddr get_instance_proc_addr = nullptr;
            PFN_xrCreateApiLayerInstance create_api_layer_instance = nullptr;
        };

        PFN_xrGetInstanceProcAddr g_runtime_gipa = nullptr;
        PFN_xrCreateInstance g_runtime_create_instance = nullptr;
        std::vector<Layer> g_layers;              // loaded and negotiated, outermost first
        std::vector<std::string> g_active_layers; // in the chain of the instance that was created
        bool g_bundled_layers = true;             // load the layers in <mod folder>\xr_layers
        PFN_xrGetInstanceProcAddr g_top_gipa = nullptr;

        bool env_set(const std::string& name)
        {
            return !name.empty() && GetEnvironmentVariableA(name.c_str(), nullptr, 0) > 0;
        }

        bool listed(const std::string& comma_list, const std::string& name)
        {
            size_t start = 0;
            while (start <= comma_list.size())
            {
                size_t comma = comma_list.find(',', start);
                std::string item = comma_list.substr(start, comma == std::string::npos ? std::string::npos : comma - start);
                size_t a = item.find_first_not_of(" \t");
                size_t b = item.find_last_not_of(" \t");
                if (a != std::string::npos && _stricmp(item.substr(a, b - a + 1).c_str(), name.c_str()) == 0) return true;
                if (comma == std::string::npos) break;
                start = comma + 1;
            }
            return false;
        }

        // Manifest paths listed under SOFTWARE\Khronos\OpenXR\1\ApiLayers\<kind>, in the order the
        // standard loader reads them: the machine-wide list first, then the user's own. A DWORD of 0
        // means enabled.
        std::vector<std::wstring> registry_layer_manifests(const wchar_t* kind)
        {
            std::vector<std::wstring> out;
            std::wstring subkey = std::wstring(L"SOFTWARE\\Khronos\\OpenXR\\1\\ApiLayers\\") + kind;
            HKEY hives[2] = {HKEY_LOCAL_MACHINE, HKEY_CURRENT_USER};
            for (HKEY hive : hives)
            {
                HKEY key = nullptr;
                if (RegOpenKeyExW(hive, subkey.c_str(), 0, KEY_READ | KEY_WOW64_64KEY, &key) != ERROR_SUCCESS) continue;
                for (DWORD index = 0;; ++index)
                {
                    wchar_t name[2048];
                    DWORD name_len = 2047;
                    DWORD type = 0, value = 1, value_size = sizeof(value);
                    LSTATUS st = RegEnumValueW(key, index, name, &name_len, nullptr, &type, reinterpret_cast<LPBYTE>(&value), &value_size);
                    if (st == ERROR_NO_MORE_ITEMS) break;
                    if (st != ERROR_SUCCESS) continue;
                    name[name_len] = 0;
                    if (type != REG_DWORD)
                    {
                        HSVR_LOG("OpenXR: API layer entry %s is not a DWORD, skipped", narrow(name).c_str());
                        continue;
                    }
                    if (value != 0)
                    {
                        HSVR_LOG("OpenXR: API layer %s is switched off in the registry (%lu)", narrow(name).c_str(), (unsigned long)value);
                        continue;
                    }
                    out.push_back(name);
                }
                RegCloseKey(key);
            }
            return out;
        }

        // Explicit layer manifests: the .json files in the folders of XR_API_LAYER_PATH (';' between
        // folders) when it is set, else the registry's Explicit list (as the standard loader does).
        std::vector<std::wstring> explicit_layer_manifests()
        {
            wchar_t buf[8192];
            DWORD n = GetEnvironmentVariableW(L"XR_API_LAYER_PATH", buf, 8191);
            if (n == 0 || n >= 8191) return registry_layer_manifests(L"Explicit");
            std::vector<std::wstring> out;
            std::wstring all(buf, n);
            size_t start = 0;
            while (start <= all.size())
            {
                size_t semi = all.find(L';', start);
                std::wstring dir = all.substr(start, semi == std::wstring::npos ? std::wstring::npos : semi - start);
                if (!dir.empty())
                {
                    if (dir.back() != L'\\' && dir.back() != L'/') dir += L'\\';
                    WIN32_FIND_DATAW fd;
                    HANDLE h = FindFirstFileW((dir + L"*.json").c_str(), &fd);
                    if (h != INVALID_HANDLE_VALUE)
                    {
                        do out.push_back(dir + fd.cFileName);
                        while (FindNextFileW(h, &fd));
                        FindClose(h);
                    }
                }
                if (semi == std::wstring::npos) break;
                start = semi + 1;
            }
            return out;
        }

        struct LayerManifest
        {
            std::wstring path;
            std::string name, lib, negotiate_name, disable_env, enable_env;
        };

        bool read_layer_manifest(const std::wstring& path, LayerManifest& m)
        {
            std::string text = read_text_file(path);
            size_t block = text.find("\"api_layer\"");
            if (text.empty() || block == std::string::npos)
            {
                HSVR_LOG("OpenXR: could not read API layer manifest %s, skipped", narrow(path).c_str());
                return false;
            }
            m.path = path;
            m.name = json_string(text, "name", block);
            m.lib = json_string(text, "library_path", block);
            m.negotiate_name = json_string(text, "xrNegotiateLoaderApiLayerInterface", block);
            if (m.negotiate_name.empty()) m.negotiate_name = "xrNegotiateLoaderApiLayerInterface";
            m.disable_env = json_string(text, "disable_environment", block);
            m.enable_env = json_string(text, "enable_environment", block);
            if (m.name.empty() || m.lib.empty())
            {
                HSVR_LOG("OpenXR: API layer manifest %s has no name or library_path, skipped", narrow(path).c_str());
                return false;
            }
            return true;
        }

        bool layer_loaded(const std::string& name)
        {
            for (const Layer& l : g_layers)
                if (l.name == name) return true;
            return false;
        }

        // Names matching a FindFirstFile pattern, sorted with case ignored. Folders only, or files only.
        std::vector<std::wstring> sorted_names(const std::wstring& pattern, bool folders)
        {
            std::vector<std::wstring> out;
            WIN32_FIND_DATAW fd;
            HANDLE h = FindFirstFileW(pattern.c_str(), &fd);
            if (h == INVALID_HANDLE_VALUE) return out;
            do
            {
                bool is_dir = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
                if (is_dir != folders || fd.cFileName[0] == L'.') continue;
                out.push_back(fd.cFileName);
            } while (FindNextFileW(h, &fd));
            FindClose(h);
            std::sort(out.begin(), out.end(), [](const std::wstring& a, const std::wstring& b) { return _wcsicmp(a.c_str(), b.c_str()) < 0; });
            return out;
        }

        // A bundled layer folder may hold layer_env.txt: NAME=VALUE lines ('#' starts a comment) set in this process
        // before its layers load, with %LAYER_DIR% standing for the folder (ending in '\'). A variable already set
        // (by the player) is left alone. This is how a layer's own settings stay inside the mod folder.
        void apply_layer_env(const std::wstring& folder)
        {
            std::string text = read_text_file(folder + L"layer_env.txt");
            if (text.empty()) return;
            std::string dir = narrow(folder);
            size_t start = 0;
            while (start < text.size())
            {
                size_t eol = text.find('\n', start);
                std::string line = text.substr(start, eol == std::string::npos ? std::string::npos : eol - start);
                start = eol == std::string::npos ? text.size() : eol + 1;
                while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) line.pop_back();
                size_t a = line.find_first_not_of(" \t");
                if (a == std::string::npos || line[a] == '#') continue;
                line = line.substr(a);
                size_t eq = line.find('=');
                if (eq == std::string::npos || eq == 0) continue;
                std::string name = line.substr(0, eq), value = line.substr(eq + 1);
                for (size_t at; (at = value.find("%LAYER_DIR%")) != std::string::npos;) value.replace(at, 11, dir);
                if (env_set(name))
                {
                    HSVR_LOG("OpenXR: %s is already set, kept (layer_env.txt of %s)", name.c_str(), dir.c_str());
                    continue;
                }
                std::wstring wvalue(value.begin(), value.end());
                int wn = MultiByteToWideChar(CP_UTF8, 0, value.c_str(), (int)value.size(), nullptr, 0);
                if (wn > 0)
                {
                    wvalue.resize(wn);
                    MultiByteToWideChar(CP_UTF8, 0, value.c_str(), (int)value.size(), &wvalue[0], wn);
                }
                std::wstring wname(name.begin(), name.end());
                SetEnvironmentVariableW(wname.c_str(), wvalue.c_str());
                HSVR_LOG("OpenXR: set %s=%s for the layers in %s", name.c_str(), value.c_str(), dir.c_str());
            }
        }

        // Loads one layer's library, negotiates with it and adds it to the chain (innermost so far).
        void load_layer(const LayerManifest& m)
        {
            Layer layer;
            layer.name = m.name;
            std::wstring lib_path = library_beside(m.path, m.lib);
            HMODULE module = LoadLibraryExW(lib_path.c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
            if (!module)
            {
                HSVR_LOG("OpenXR: API layer %s: could not load %s (error %lu), skipped", m.name.c_str(), narrow(lib_path).c_str(),
                         GetLastError());
                return;
            }
            auto negotiate = reinterpret_cast<PFN_xrNegotiateLoaderApiLayerInterface>(
                    reinterpret_cast<void*>(GetProcAddress(module, m.negotiate_name.c_str())));
            if (!negotiate)
            {
                HSVR_LOG("OpenXR: API layer %s has no %s, skipped", m.name.c_str(), m.negotiate_name.c_str());
                return;
            }
            XrNegotiateLoaderInfo loader_info{};
            loader_info.structType = XR_LOADER_INTERFACE_STRUCT_LOADER_INFO;
            loader_info.structVersion = XR_LOADER_INFO_STRUCT_VERSION;
            loader_info.structSize = sizeof(XrNegotiateLoaderInfo);
            loader_info.minInterfaceVersion = 1;
            loader_info.maxInterfaceVersion = XR_CURRENT_LOADER_API_LAYER_VERSION;
            loader_info.minApiVersion = XR_MAKE_VERSION(1, 0, 0);
            loader_info.maxApiVersion = XR_MAKE_VERSION(1, 0x3ff, 0xfff);
            XrNegotiateApiLayerRequest request{};
            request.structType = XR_LOADER_INTERFACE_STRUCT_API_LAYER_REQUEST;
            request.structVersion = XR_API_LAYER_INFO_STRUCT_VERSION;
            request.structSize = sizeof(XrNegotiateApiLayerRequest);
            XrResult r = negotiate(&loader_info, m.name.c_str(), &request);
            if (XR_FAILED(r) || !request.getInstanceProcAddr || !request.createApiLayerInstance)
            {
                HSVR_LOG("OpenXR: API layer %s refused the loader (%d), skipped", m.name.c_str(), (int)r);
                return;
            }
            layer.get_instance_proc_addr = request.getInstanceProcAddr;
            layer.create_api_layer_instance = request.createApiLayerInstance;
            HSVR_LOG("OpenXR: API layer %s loaded from %s", m.name.c_str(), narrow(lib_path).c_str());
            g_layers.push_back(layer);
        }

        // The standard loader's order: implicit layers (registry order), then the explicit ones named in
        // XR_ENABLE_API_LAYERS (';' between names), in that order. The first is outermost.
        void load_layers(const std::string& skip_layers)
        {
            for (const std::wstring& path : registry_layer_manifests(L"Implicit"))
            {
                LayerManifest m;
                if (!read_layer_manifest(path, m) || layer_loaded(m.name)) continue;
                if (env_set(m.disable_env))
                {
                    HSVR_LOG("OpenXR: API layer %s is off (%s is set)", m.name.c_str(), m.disable_env.c_str());
                    continue;
                }
                if (!m.enable_env.empty() && !env_set(m.enable_env))
                {
                    HSVR_LOG("OpenXR: API layer %s is off (it runs only when %s is set)", m.name.c_str(), m.enable_env.c_str());
                    continue;
                }
                if (listed(skip_layers, m.name))
                {
                    HSVR_LOG("OpenXR: API layer %s skipped (xr_api_layers_skip)", m.name.c_str());
                    continue;
                }
                load_layer(m);
            }

            // Layers that come with the mod: <mod folder>\xr_layers\<one folder each>\*.json, each manifest beside
            // its library. Loaded always (no registry, nothing installed for other games); one of the same name
            // already loaded above (installed for every OpenXR game) wins.
            if (g_bundled_layers)
            {
                std::wstring root = mod_dir() + L"xr_layers\\";
                // Folders and manifests in name order (case ignored), so the chain order never depends on the
                // file system: within a folder the layer whose manifest name sorts first is the outer one.
                for (const std::wstring& name : sorted_names(root + L"*", true))
                {
                    std::wstring folder = root + name + L"\\";
                    apply_layer_env(folder);
                    for (const std::wstring& file : sorted_names(folder + L"*.json", false))
                    {
                        LayerManifest m;
                        if (!read_layer_manifest(folder + file, m)) continue;
                        if (layer_loaded(m.name))
                        {
                            HSVR_LOG("OpenXR: API layer %s that comes with the mod not loaded: the one installed on this PC is used", m.name.c_str());
                            continue;
                        }
                        if (env_set(m.disable_env))
                        {
                            HSVR_LOG("OpenXR: API layer %s is off (%s is set)", m.name.c_str(), m.disable_env.c_str());
                            continue;
                        }
                        if (listed(skip_layers, m.name))
                        {
                            HSVR_LOG("OpenXR: API layer %s skipped (xr_api_layers_skip)", m.name.c_str());
                            continue;
                        }
                        load_layer(m);
                    }
                }
            }

            char wanted[4096];
            DWORD n = GetEnvironmentVariableA("XR_ENABLE_API_LAYERS", wanted, sizeof(wanted) - 1);
            if (n == 0 || n >= sizeof(wanted) - 1) return;
            std::vector<LayerManifest> explicit_layers;
            for (const std::wstring& path : explicit_layer_manifests())
            {
                LayerManifest m;
                if (read_layer_manifest(path, m)) explicit_layers.push_back(m);
            }
            std::string names(wanted, n);
            size_t start = 0;
            while (start <= names.size())
            {
                size_t semi = names.find(';', start);
                std::string name = names.substr(start, semi == std::string::npos ? std::string::npos : semi - start);
                if (!name.empty() && !layer_loaded(name))
                {
                    const LayerManifest* found = nullptr;
                    for (const LayerManifest& m : explicit_layers)
                        if (m.name == name) found = &m;
                    if (!found)
                        HSVR_LOG("OpenXR: API layer %s (XR_ENABLE_API_LAYERS) not found", name.c_str());
                    else if (listed(skip_layers, name))
                        HSVR_LOG("OpenXR: API layer %s skipped (xr_api_layers_skip)", name.c_str());
                    else
                        load_layer(*found);
                }
                if (semi == std::string::npos) break;
                start = semi + 1;
            }
        }

        // The bottom of the chain: the last layer's "next" instance creation is the runtime's own.
        // The runtime instance the terminator made for the chain being built (null until then), so a
        // chain that fails after it can be cleaned up before trying again without layers.
        XrInstance g_terminator_instance = XR_NULL_HANDLE;

        XrResult XRAPI_PTR terminator_create_api_layer_instance(const XrInstanceCreateInfo* info,
                                                                 const XrApiLayerCreateInfo* /*layer_info*/,
                                                                 XrInstance* instance)
        {
            XrResult r = g_runtime_create_instance(info, instance);
            if (XR_SUCCEEDED(r)) g_terminator_instance = *instance;
            return r;
        }

        // What the last layer sees as "next": the runtime, except that a layer asking for
        // xrCreateApiLayerInstance gets the terminator above (as with the standard loader).
        XrResult XRAPI_PTR terminator_get_instance_proc_addr(XrInstance instance, const char* name, PFN_xrVoidFunction* function)
        {
            if (name && strcmp(name, "xrCreateApiLayerInstance") == 0)
            {
                *function = reinterpret_cast<PFN_xrVoidFunction>(terminator_create_api_layer_instance);
                return XR_SUCCESS;
            }
            return g_runtime_gipa(instance, name, function);
        }

        XrResult XRAPI_PTR chained_get_instance_proc_addr(XrInstance instance, const char* name, PFN_xrVoidFunction* function)
        {
            return (g_top_gipa ? g_top_gipa : g_runtime_gipa)(instance, name, function);
        }

        XrResult XRAPI_PTR chained_create_instance(const XrInstanceCreateInfo* info, XrInstance* instance)
        {
            g_active_layers.clear();
            g_top_gipa = g_runtime_gipa;
            if (g_layers.empty()) return g_runtime_create_instance(info, instance);

            std::vector<XrApiLayerNextInfo> next(g_layers.size());
            for (size_t i = 0; i < g_layers.size(); ++i)
            {
                XrApiLayerNextInfo& n = next[i];
                n.structType = XR_LOADER_INTERFACE_STRUCT_API_LAYER_NEXT_INFO;
                n.structVersion = XR_API_LAYER_NEXT_INFO_STRUCT_VERSION;
                n.structSize = sizeof(XrApiLayerNextInfo);
                strncpy(n.layerName, g_layers[i].name.c_str(), XR_MAX_API_LAYER_NAME_SIZE - 1);
                bool last = i + 1 == g_layers.size();
                n.nextGetInstanceProcAddr = last ? terminator_get_instance_proc_addr : g_layers[i + 1].get_instance_proc_addr;
                n.nextCreateApiLayerInstance = last ? terminator_create_api_layer_instance : g_layers[i + 1].create_api_layer_instance;
                n.next = last ? nullptr : &next[i + 1];
            }
            XrApiLayerCreateInfo create{};
            create.structType = XR_LOADER_INTERFACE_STRUCT_API_LAYER_CREATE_INFO;
            create.structVersion = XR_API_LAYER_CREATE_INFO_STRUCT_VERSION;
            create.structSize = sizeof(XrApiLayerCreateInfo);
            create.loaderInstance = nullptr; // not used (the standard loader passes null too)
            create.nextInfo = &next[0];
            g_terminator_instance = XR_NULL_HANDLE;
            XrResult r = g_layers[0].create_api_layer_instance(info, &create, instance);
            if (XR_SUCCEEDED(r))
            {
                g_top_gipa = g_layers[0].get_instance_proc_addr;
                for (const Layer& l : g_layers) g_active_layers.push_back(l.name);
                std::string names;
                for (const std::string& n : g_active_layers) names += (names.empty() ? "" : ", ") + n;
                HSVR_LOG("OpenXR: instance created through %zu API layer(s), outermost first: %s", g_active_layers.size(), names.c_str());
                return r;
            }
            // A broken layer must not cost the player VR: say so and start without any layer. If the
            // runtime's instance was made before a layer failed, the layer never handed it back: close it
            // first, as a runtime may allow only one instance per process.
            HSVR_LOG("OpenXR: creating the instance through the API layers failed (%d); starting without layers. "
                     "Put the faulty layer's name in xr_api_layers_skip to keep it out.", (int)r);
            if (g_terminator_instance != XR_NULL_HANDLE)
            {
                PFN_xrDestroyInstance destroy = nullptr;
                g_runtime_gipa(g_terminator_instance, "xrDestroyInstance", reinterpret_cast<PFN_xrVoidFunction*>(&destroy));
                XrResult d = destroy ? destroy(g_terminator_instance) : XR_ERROR_FUNCTION_UNSUPPORTED;
                HSVR_LOG("OpenXR: closed the runtime instance the failed layer chain left open (%d)", (int)d);
                g_terminator_instance = XR_NULL_HANDLE;
            }
            *instance = XR_NULL_HANDLE;
            return g_runtime_create_instance(info, instance);
        }
    } // namespace

    const std::vector<std::string>& xr_active_layers() { return g_active_layers; }

    void xr_set_bundled_layers(bool on) { g_bundled_layers = on; }

    bool xr_layer_loaded(const std::string& name) { return layer_loaded(name); }

    bool xr_load_runtime(XrApi& api, bool use_layers, const std::string& skip_layers)
    {
        // XR_RUNTIME_JSON names a runtime manifest instead of the registry's active runtime (as with the
        // standard loader); the loader self-test uses it.
        std::wstring manifest;
        {
            wchar_t env[2048];
            DWORD n = GetEnvironmentVariableW(L"XR_RUNTIME_JSON", env, 2047);
            if (n > 0 && n < 2047)
            {
                manifest.assign(env, n);
                HSVR_LOG("OpenXR: runtime manifest from XR_RUNTIME_JSON: %s", narrow(manifest).c_str());
            }
        }
        if (manifest.empty()) manifest = read_active_runtime_manifest();
        if (manifest.empty())
        {
            HSVR_LOG("OpenXR: no active runtime in the registry (is SteamVR set as the OpenXR runtime?)");
            return false;
        }
        std::string lib = manifest_library_path(manifest);
        if (lib.empty())
        {
            HSVR_LOG("OpenXR: could not read library_path from %s", narrow(manifest).c_str());
            return false;
        }
        std::wstring lib_path = library_beside(manifest, lib);
        HSVR_LOG("OpenXR: runtime library %s", narrow(lib_path).c_str());

        HMODULE module = LoadLibraryExW(lib_path.c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
        if (!module)
        {
            HSVR_LOG("OpenXR: failed to load the runtime library (error %lu)", GetLastError());
            return false;
        }
        auto negotiate = reinterpret_cast<PFN_xrNegotiateLoaderRuntimeInterface>(
                reinterpret_cast<void*>(GetProcAddress(module, "xrNegotiateLoaderRuntimeInterface")));
        if (!negotiate)
        {
            HSVR_LOG("OpenXR: runtime has no xrNegotiateLoaderRuntimeInterface");
            return false;
        }
        XrNegotiateLoaderInfo loader_info{};
        loader_info.structType = XR_LOADER_INTERFACE_STRUCT_LOADER_INFO;
        loader_info.structVersion = XR_LOADER_INFO_STRUCT_VERSION;
        loader_info.structSize = sizeof(XrNegotiateLoaderInfo);
        loader_info.minInterfaceVersion = 1;
        loader_info.maxInterfaceVersion = XR_CURRENT_LOADER_RUNTIME_VERSION;
        loader_info.minApiVersion = XR_MAKE_VERSION(1, 0, 0);
        loader_info.maxApiVersion = XR_MAKE_VERSION(1, 0x3ff, 0xfff);
        XrNegotiateRuntimeRequest request{};
        request.structType = XR_LOADER_INTERFACE_STRUCT_RUNTIME_REQUEST;
        request.structVersion = XR_RUNTIME_INFO_STRUCT_VERSION;
        request.structSize = sizeof(XrNegotiateRuntimeRequest);
        XrResult result = negotiate(&loader_info, &request);
        if (XR_FAILED(result) || !request.getInstanceProcAddr)
        {
            HSVR_LOG("OpenXR: runtime negotiation failed (%d)", (int)result);
            return false;
        }
        api.GetInstanceProcAddr = request.getInstanceProcAddr;
        api.GetInstanceProcAddr(XR_NULL_HANDLE, "xrCreateInstance", reinterpret_cast<PFN_xrVoidFunction*>(&api.CreateInstance));
        api.GetInstanceProcAddr(XR_NULL_HANDLE,
                                "xrEnumerateInstanceExtensionProperties",
                                reinterpret_cast<PFN_xrVoidFunction*>(&api.EnumerateInstanceExtensionProperties));
        if (!api.CreateInstance)
        {
            HSVR_LOG("OpenXR: runtime did not provide xrCreateInstance");
            return false;
        }
        g_runtime_gipa = api.GetInstanceProcAddr;
        g_runtime_create_instance = api.CreateInstance;
        g_layers.clear();
        if (use_layers)
        {
            load_layers(skip_layers);
            if (g_layers.empty()) HSVR_LOG("OpenXR: no API layers to load");
        }
        else
        {
            HSVR_LOG("OpenXR: API layers off (xr_api_layers=0)");
        }
        api.GetInstanceProcAddr = chained_get_instance_proc_addr;
        api.CreateInstance = chained_create_instance;
        return true;
    }

    bool xr_resolve_functions(XrApi& api, XrInstance instance)
    {
        bool ok = true;
#define HSVR_XR_RESOLVE(name)                                                                                              \
    if (XR_FAILED(api.GetInstanceProcAddr(instance, "xr" #name, reinterpret_cast<PFN_xrVoidFunction*>(&api.name))) || !api.name) \
    {                                                                                                                      \
        HSVR_LOG("OpenXR: missing function xr" #name);                                                                     \
        ok = false;                                                                                                        \
    }
        HSVR_XR_FUNCTIONS(HSVR_XR_RESOLVE)
#undef HSVR_XR_RESOLVE
        return ok;
    }
} // namespace hsvr
