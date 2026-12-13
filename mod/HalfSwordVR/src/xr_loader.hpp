// Minimal OpenXR loader: finds the active runtime (SteamVR) in the registry, loads it and
// resolves the functions we use. Replaces the Khronos loader library so the mod is one DLL.
// Implicit API layers (the ones a program registers for every OpenXR app, such as a frame
// generation layer) are loaded the way the standard loader loads them: listed in the registry,
// enabled unless their DWORD is non-zero or their disable_environment variable is set, outermost
// first; then any explicit layers named in XR_ENABLE_API_LAYERS (found through XR_API_LAYER_PATH
// or the registry's Explicit list).
#pragma once

#include <windows.h>
#include <d3d12.h>

#define XR_USE_GRAPHICS_API_D3D12
#define XR_USE_PLATFORM_WIN32
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>

#include <string>
#include <vector>

namespace hsvr
{
#define HSVR_XR_FUNCTIONS(X)              \
    X(DestroyInstance)                    \
    X(GetInstanceProperties)              \
    X(GetSystem)                          \
    X(GetSystemProperties)                \
    X(EnumerateViewConfigurationViews)    \
    X(GetD3D12GraphicsRequirementsKHR)    \
    X(CreateSession)                      \
    X(DestroySession)                     \
    X(CreateReferenceSpace)               \
    X(DestroySpace)                       \
    X(EnumerateSwapchainFormats)          \
    X(CreateSwapchain)                    \
    X(DestroySwapchain)                   \
    X(EnumerateSwapchainImages)           \
    X(AcquireSwapchainImage)              \
    X(WaitSwapchainImage)                 \
    X(ReleaseSwapchainImage)              \
    X(PollEvent)                          \
    X(BeginSession)                       \
    X(EndSession)                         \
    X(WaitFrame)                          \
    X(BeginFrame)                         \
    X(EndFrame)                           \
    X(LocateViews)                        \
    X(LocateSpace)                        \
    X(ResultToString)                     \
    X(StringToPath)                       \
    X(PathToString)                       \
    X(CreateActionSet)                    \
    X(CreateAction)                       \
    X(SuggestInteractionProfileBindings)  \
    X(AttachSessionActionSets)            \
    X(CreateActionSpace)                  \
    X(SyncActions)                        \
    X(GetActionStateBoolean)              \
    X(GetActionStateFloat)                \
    X(GetActionStateVector2f)             \
    X(GetActionStatePose)                 \
    X(ApplyHapticFeedback)                \
    X(GetCurrentInteractionProfile)

    struct XrApi
    {
        PFN_xrGetInstanceProcAddr GetInstanceProcAddr = nullptr;
        PFN_xrCreateInstance CreateInstance = nullptr;
        PFN_xrEnumerateInstanceExtensionProperties EnumerateInstanceExtensionProperties = nullptr;
#define HSVR_XR_DECLARE(name) PFN_xr##name name = nullptr;
        HSVR_XR_FUNCTIONS(HSVR_XR_DECLARE)
#undef HSVR_XR_DECLARE
    };

    // Loads the active runtime and, when use_layers is set, the API layers (minus any whose
    // name is in the comma list skip_layers). Fills GetInstanceProcAddr, CreateInstance and
    // EnumerateInstanceExtensionProperties; CreateInstance builds the layer chain, and after it
    // GetInstanceProcAddr is the outermost layer's. Returns false (and logs why) if there is no runtime.
    bool xr_load_runtime(XrApi& api, bool use_layers, const std::string& skip_layers);
    // Names of the API layers in the chain after CreateInstance, outermost first (empty when none).
    const std::vector<std::string>& xr_active_layers();
    // Load the API layers that come with the mod (<mod folder>\xr_layers); call before xr_load_runtime.
    void xr_set_bundled_layers(bool on);
    // A layer of this name was loaded into the chain about to be (or that was) used.
    bool xr_layer_loaded(const std::string& name);
    // Resolves the remaining functions once an instance exists.
    bool xr_resolve_functions(XrApi& api, XrInstance instance);
} // namespace hsvr
