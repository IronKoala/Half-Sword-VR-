// Self-test for the mod's OpenXR loader (mod/HalfSwordVR/src/xr_loader.cpp): builds the API layer
// chain with stand-in layers and a stand-in runtime, and checks the order calls pass through it.
// Usage: xr_layer_test.exe <folder holding fake_runtime.dll, layer_a.dll, layer_b.dll, layer_c.dll> [--registry]
//        xr_layer_test.exe --real   (the installed runtime and API layers, as the mod would load them:
//        lists the layers and the runtime's extensions, makes an instance and closes it. Only runs while
//        SteamVR's vrserver.exe is already running, so it never starts SteamVR.)
// --registry also registers layer_c as an implicit layer under HKCU (only for a throwaway Windows
// or Wine prefix: it writes to the registry and removes the entry afterwards).
#include "xr_loader.hpp"

#include <cstdarg>
#include <cstdio>
#include <string>
#include <vector>
#include <cstring>

namespace hsvr
{
    void logf(const char* fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        printf("  log: ");
        vprintf(fmt, args);
        printf("\n");
        va_end(args);
    }

    // The mod's folder as the loader sees it: <dll folder>\mod\ once main() has set it (bundled layers
    // live in its xr_layers\ folder).
    std::wstring g_test_mod_dir = L"C:\\xrlt-no-such-folder\\";
    const std::wstring& mod_dir() { return g_test_mod_dir; }
} // namespace hsvr

static int g_failed = 0;

static void write_file(const std::string& path, const std::string& text)
{
    FILE* f = fopen(path.c_str(), "wb");
    fwrite(text.data(), 1, text.size(), f);
    fclose(f);
}

static std::string json_path(const std::string& p)
{
    std::string out;
    for (char c : p) out += c == '\\' ? std::string("\\\\") : std::string(1, c);
    return out;
}

static void layer_manifest(const std::string& path, const std::string& name, const std::string& dll, const std::string& extra = "")
{
    write_file(path, "{\n \"file_format_version\": \"1.0.0\",\n \"api_layer\": {\n  \"name\": \"" + name + "\",\n  \"library_path\": \"" +
                             json_path(dll) + "\",\n  \"api_version\": \"1.0\",\n  \"implementation_version\": \"1\",\n  \"description\": \"test\"" +
                             extra + "\n }\n}\n");
}

static std::string run(bool use_layers, const std::string& skip)
{
    SetEnvironmentVariableA("XRLT_TRACE", "");
    hsvr::XrApi api;
    if (!hsvr::xr_load_runtime(api, use_layers, skip)) return "load failed";
    XrInstanceCreateInfo ici{XR_TYPE_INSTANCE_CREATE_INFO};
    XrInstance instance = XR_NULL_HANDLE;
    if (XR_FAILED(api.CreateInstance(&ici, &instance))) return "create failed";
    PFN_xrEndFrame end_frame = nullptr;
    api.GetInstanceProcAddr(instance, "xrEndFrame", reinterpret_cast<PFN_xrVoidFunction*>(&end_frame));
    if (!end_frame) return "no xrEndFrame";
    end_frame(XR_NULL_HANDLE, nullptr);
    char buf[4096] = {};
    GetEnvironmentVariableA("XRLT_TRACE", buf, sizeof(buf));
    PFN_xrDestroyInstance destroy = nullptr;
    api.GetInstanceProcAddr(instance, "xrDestroyInstance", reinterpret_cast<PFN_xrVoidFunction*>(&destroy));
    if (destroy) destroy(instance);
    return buf;
}

static void expect(const char* what, const std::string& got, const std::string& want)
{
    bool ok = got == want;
    if (!ok) ++g_failed;
    printf("%s %s\n   got:  %s\n", ok ? "PASS" : "FAIL", what, got.c_str());
    if (!ok) printf("   want: %s\n", want.c_str());
}

#include <tlhelp32.h>

static bool process_running(const char* exe)
{
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;
    PROCESSENTRY32 pe{sizeof(pe)};
    bool found = false;
    for (BOOL ok = Process32First(snap, &pe); ok && !found; ok = Process32Next(snap, &pe)) found = _stricmp(pe.szExeFile, exe) == 0;
    CloseHandle(snap);
    return found;
}

static int real_runtime()
{
    if (!process_running("vrserver.exe"))
    {
        printf("SteamVR (vrserver.exe) is not running; --real does nothing so it never starts SteamVR.\n");
        return 3;
    }
    hsvr::XrApi api;
    if (!hsvr::xr_load_runtime(api, true, "")) return 1;
    uint32_t count = 0;
    api.EnumerateInstanceExtensionProperties(nullptr, 0, &count, nullptr);
    std::vector<XrExtensionProperties> exts(count, {XR_TYPE_EXTENSION_PROPERTIES});
    api.EnumerateInstanceExtensionProperties(nullptr, count, &count, exts.data());
    printf("runtime extensions (%u):\n", count);
    for (auto& e : exts) printf("  %s v%u\n", e.extensionName, e.extensionVersion);
    const char* wanted[] = {XR_KHR_D3D12_ENABLE_EXTENSION_NAME};
    XrInstanceCreateInfo ici{XR_TYPE_INSTANCE_CREATE_INFO};
    strncpy(ici.applicationInfo.applicationName, "Half Sword VR loader test", XR_MAX_APPLICATION_NAME_SIZE - 1);
    ici.applicationInfo.apiVersion = XR_MAKE_VERSION(1, 0, 0);
    ici.enabledExtensionCount = 1;
    ici.enabledExtensionNames = wanted;
    XrInstance instance = XR_NULL_HANDLE;
    XrResult r = api.CreateInstance(&ici, &instance);
    printf("xrCreateInstance: %d\n", (int)r);
    if (XR_FAILED(r)) return 1;
    std::string names;
    for (const std::string& n : hsvr::xr_active_layers()) names += " " + n;
    printf("API layers in the chain:%s\n", names.empty() ? " (none)" : names.c_str());
    PFN_xrGetInstanceProperties props_fn = nullptr;
    api.GetInstanceProcAddr(instance, "xrGetInstanceProperties", reinterpret_cast<PFN_xrVoidFunction*>(&props_fn));
    XrInstanceProperties ip{XR_TYPE_INSTANCE_PROPERTIES};
    if (props_fn && XR_SUCCEEDED(props_fn(instance, &ip))) printf("runtime: %s %u.%u.%u\n", ip.runtimeName,
        (unsigned)XR_VERSION_MAJOR(ip.runtimeVersion), (unsigned)XR_VERSION_MINOR(ip.runtimeVersion), (unsigned)XR_VERSION_PATCH(ip.runtimeVersion));
    PFN_xrDestroyInstance destroy = nullptr;
    api.GetInstanceProcAddr(instance, "xrDestroyInstance", reinterpret_cast<PFN_xrVoidFunction*>(&destroy));
    if (destroy) destroy(instance);
    return 0;
}

// Layers already installed on this PC are implicit and would join every chain; switch each one off
// for this process only through its own disable_environment variable (the registry is not touched).
static void disable_installed_implicit_layers()
{
    HKEY hives[2] = {HKEY_LOCAL_MACHINE, HKEY_CURRENT_USER};
    for (HKEY hive : hives)
    {
        HKEY key = nullptr;
        if (RegOpenKeyExA(hive, "SOFTWARE\\Khronos\\OpenXR\\1\\ApiLayers\\Implicit", 0, KEY_READ | KEY_WOW64_64KEY, &key) != ERROR_SUCCESS)
            continue;
        for (DWORD i = 0;; ++i)
        {
            char name[2048];
            DWORD len = sizeof(name) - 1;
            if (RegEnumValueA(key, i, name, &len, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) break;
            FILE* f = fopen(name, "rb");
            if (!f) continue;
            std::string text;
            char buf[4096];
            size_t n;
            while ((n = fread(buf, 1, sizeof(buf), f)) > 0) text.append(buf, n);
            fclose(f);
            size_t at = text.find("\"disable_environment\"");
            if (at == std::string::npos) continue;
            size_t a = text.find('"', text.find(':', at) + 1);
            size_t b = a == std::string::npos ? a : text.find('"', a + 1);
            if (b == std::string::npos) continue;
            std::string var = text.substr(a + 1, b - a - 1);
            SetEnvironmentVariableA(var.c_str(), "1");
            printf("installed implicit layer %s switched off for this test (%s=1)\n", name, var.c_str());
        }
        RegCloseKey(key);
    }
}

int main(int argc, char** argv)
{
    if (argc >= 2 && std::string(argv[1]) == "--real") return real_runtime();
    if (argc < 2)
    {
        printf("usage: xr_layer_test <dll folder> [--registry]\n");
        return 2;
    }
    char full[MAX_PATH]{};
    GetFullPathNameA(argv[1], MAX_PATH, full, nullptr); // manifests need an absolute library path
    std::string dir = full;
    if (dir.back() != '\\' && dir.back() != '/') dir += '\\';
    disable_installed_implicit_layers();
    bool registry = argc > 2 && std::string(argv[2]) == "--registry";

    write_file(dir + "runtime.json", "{\n \"file_format_version\": \"1.0.0\",\n \"runtime\": {\n  \"library_path\": \"fake_runtime.dll\"\n }\n}\n");
    CreateDirectoryA((dir + "explicit").c_str(), nullptr);
    layer_manifest(dir + "explicit\\a.json", "XR_APILAYER_test_a", dir + "layer_a.dll");
    layer_manifest(dir + "explicit\\b.json", "XR_APILAYER_test_b", dir + "layer_b.dll");
    layer_manifest(dir + "explicit\\f.json", "XR_APILAYER_test_f", dir + "layer_f.dll");
    layer_manifest(dir + "implicit_c.json", "XR_APILAYER_test_c", "layer_c.dll", ",\n  \"disable_environment\": \"XRLT_DISABLE_C\"");
    layer_manifest(dir + "implicit_d.json", "XR_APILAYER_test_d", "layer_d_missing.dll");
    SetEnvironmentVariableA("XR_RUNTIME_JSON", (dir + "runtime.json").c_str());
    SetEnvironmentVariableA("XR_API_LAYER_PATH", (dir + "explicit").c_str());

    SetEnvironmentVariableA("XR_ENABLE_API_LAYERS", nullptr);
    expect("no layers", run(true, ""), "runtime:create runtime:end");

    SetEnvironmentVariableA("XR_ENABLE_API_LAYERS", "XR_APILAYER_test_a;XR_APILAYER_test_b");
    expect("explicit a;b, a outermost", run(true, ""),
           "runtime:create XR_APILAYER_test_b:create XR_APILAYER_test_a:create XR_APILAYER_test_a:end XR_APILAYER_test_b:end runtime:end");
    SetEnvironmentVariableA("XR_ENABLE_API_LAYERS", "XR_APILAYER_test_b;XR_APILAYER_test_a");
    expect("explicit b;a, b outermost", run(true, ""),
           "runtime:create XR_APILAYER_test_a:create XR_APILAYER_test_b:create XR_APILAYER_test_b:end XR_APILAYER_test_a:end runtime:end");
    expect("skip list", run(true, " xr_apilayer_test_b , other"),
           "runtime:create XR_APILAYER_test_a:create XR_APILAYER_test_a:end runtime:end");
    expect("layers off", run(false, ""), "runtime:create runtime:end");
    SetEnvironmentVariableA("XR_ENABLE_API_LAYERS", "XR_APILAYER_test_f");
    expect("failing layer: its runtime instance closed, then started without layers", run(true, ""),
           "runtime:create XR_APILAYER_test_f:fail runtime:destroy runtime:create runtime:end");

    // Layers that come with the mod: <mod>\xr_layers\<folder>\*.json in name order with case ignored
    // (y.json before Z.json, so b is outermost), after the folder's layer_env.txt set its variables
    // (%LAYER_DIR% filled in; a variable already set is kept).
    SetEnvironmentVariableA("XR_ENABLE_API_LAYERS", nullptr);
    std::string mod = dir + "mod\\";
    CreateDirectoryA(mod.c_str(), nullptr);
    CreateDirectoryA((mod + "xr_layers").c_str(), nullptr);
    std::string bundle = mod + "xr_layers\\pair\\";
    CreateDirectoryA(bundle.c_str(), nullptr);
    layer_manifest(bundle + "Z.json", "XR_APILAYER_test_a", dir + "layer_a.dll");
    layer_manifest(bundle + "y.json", "XR_APILAYER_test_b", dir + "layer_b.dll");
    write_file(bundle + "layer_env.txt", "# comment\r\nXRLT_PROFILE=%LAYER_DIR%profile\r\n  XRLT_KEEP=from file\r\nnot a line\r\n");
    SetEnvironmentVariableA("XRLT_PROFILE", nullptr);
    SetEnvironmentVariableA("XRLT_KEEP", "already set");
    hsvr::g_test_mod_dir = std::wstring(mod.begin(), mod.end());
    expect("bundled layers in name order, case ignored (y before Z)", run(true, ""),
           "runtime:create XR_APILAYER_test_a:create XR_APILAYER_test_b:create XR_APILAYER_test_b:end XR_APILAYER_test_a:end runtime:end");
    char env[1024] = {};
    GetEnvironmentVariableA("XRLT_PROFILE", env, sizeof(env));
    expect("layer_env.txt sets a variable with %LAYER_DIR% filled in", env, bundle + "profile");
    env[0] = 0;
    GetEnvironmentVariableA("XRLT_KEEP", env, sizeof(env));
    expect("layer_env.txt keeps a variable already set", env, "already set");
    hsvr::xr_set_bundled_layers(false);
    expect("bundled layers off", run(true, ""), "runtime:create runtime:end");
    hsvr::xr_set_bundled_layers(true);
    hsvr::g_test_mod_dir = L"C:\\xrlt-no-such-folder\\";

    if (registry)
    {
        HKEY key = nullptr;
        RegCreateKeyExA(HKEY_CURRENT_USER, "SOFTWARE\\Khronos\\OpenXR\\1\\ApiLayers\\Implicit", 0, nullptr, 0, KEY_ALL_ACCESS, nullptr, &key, nullptr);
        DWORD on = 0, off = 1;
        std::string c = dir + "implicit_c.json", d = dir + "implicit_d.json";
        RegSetValueExA(key, c.c_str(), 0, REG_DWORD, reinterpret_cast<const BYTE*>(&on), sizeof(on));
        RegSetValueExA(key, d.c_str(), 0, REG_DWORD, reinterpret_cast<const BYTE*>(&off), sizeof(off));
        SetEnvironmentVariableA("XR_ENABLE_API_LAYERS", "XR_APILAYER_test_a");
        expect("implicit c before explicit a; d switched off", run(true, ""),
               "runtime:create XR_APILAYER_test_a:create XR_APILAYER_test_c:create XR_APILAYER_test_c:end XR_APILAYER_test_a:end runtime:end");
        SetEnvironmentVariableA("XRLT_DISABLE_C", "1");
        expect("implicit c off by its disable_environment", run(true, ""),
               "runtime:create XR_APILAYER_test_a:create XR_APILAYER_test_a:end runtime:end");
        SetEnvironmentVariableA("XRLT_DISABLE_C", nullptr);
        RegDeleteValueA(key, c.c_str());
        RegDeleteValueA(key, d.c_str());
        RegCloseKey(key);
    }

    printf(g_failed ? "%d FAILED\n" : "ALL PASSED\n", g_failed);
    return g_failed ? 1 : 0;
}
