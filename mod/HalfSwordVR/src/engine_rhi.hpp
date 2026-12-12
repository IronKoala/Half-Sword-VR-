// Wraps a Direct3D 12 texture the mod made as one of the engine's own RHI textures, so the engine
// can draw into it (the eye depth handed back from the stereo target manager).
#pragma once

#include <cstdint>

struct ID3D12Resource;

namespace hsvr
{
    // Finds the engine's RHI object (GDynamicRHI) and checks it is the D3D12 one. Cheap after the
    // first call. False (and logged once) if it cannot be found safely in this build.
    bool engine_rhi_ready();

    // Engine texture-creation flags (ETextureCreateFlags, UE 5.4).
    // Values filled from the 5.4.4 headers; see engine_rhi.cpp.
    // Returns an engine FRHITexture* that wraps `resource` (the engine adds its own reference to the
    // D3D12 resource), holding one engine reference owned by the caller, or nullptr on failure.
    // `pixel_format` is the engine's EPixelFormat; `clear_depth_far` gives it the DepthFar clear value.
    void* engine_wrap_texture(ID3D12Resource* resource, uint8_t pixel_format, uint64_t create_flags, bool clear_depth_far);

    // One more engine reference on an engine RHI resource (what the engine's TRefCountPtr copy does).
    void engine_rhi_add_ref(void* rhi_resource);
} // namespace hsvr
