#include "engine_rhi.hpp"

#include "engine_slot.hpp"
#include "engine_texture.hpp"
#include "log.hpp"

#include <windows.h>
#include <d3d12.h>

#include <atomic>
#include <cstring>
#include <mutex>

namespace hsvr
{
    namespace
    {
        // The engine's global RHI pointer is stored once, right after the RHI is created during start-up.
        // This byte run is that store (create the RHI, keep it in the global, then call its Init); the
        // global is the target of its `mov [rip+rel32], rax`. ?? = any byte.
        constexpr const char* kRhiStorePattern =
                "48 8B 03 BA 05 00 00 00 48 8B CB FF 50 50 48 89 05 ?? ?? ?? ?? 48 8B C8 48 8B 10 FF 52 08";
        constexpr size_t kRhiStoreOffset = 14; // where `48 89 05 rel32` starts in the pattern

        // Function table checks on the D3D12 RHI object (UE 5.4, shipping): slot 5 says which RHI it
        // is (D3D12 = 3), slot 6 hands back the object itself (no validation layer), and slot 176 makes
        // a 2D texture from a D3D12 resource the caller made.
        constexpr int kSlotInterfaceType = 5;
        constexpr int kSlotNonValidationRhi = 6;
        constexpr int kSlotCreateTexture2DFromResource = 176;
        const uint8_t kInterfaceTypeD3D12[] = {0xB8, 0x03, 0x00, 0x00, 0x00, 0xC3}; // mov eax,3 ; ret
        const uint8_t kReturnThis[] = {0x48, 0x8B, 0xC1, 0xC3};                    // mov rax,rcx ; ret

        std::once_flag g_find_once;
        void** g_rhi_global = nullptr;
        std::atomic<bool> g_checked{false};
        std::atomic<bool> g_ok{false};
        std::mutex g_check_mutex;

        bool parse_pattern(const char* text, uint8_t* bytes, bool* any, size_t& count)
        {
            count = 0;
            for (const char* p = text; *p;)
            {
                if (*p == ' ')
                {
                    ++p;
                    continue;
                }
                if (p[0] == '?' && p[1] == '?')
                {
                    any[count] = true;
                    bytes[count++] = 0;
                    p += 2;
                    continue;
                }
                char hex[3] = {p[0], p[1], 0};
                bytes[count] = (uint8_t)strtoul(hex, nullptr, 16);
                any[count++] = false;
                p += 2;
            }
            return count > 0;
        }

        // The executable's code section.
        bool text_section(const uint8_t*& begin, size_t& size)
        {
            auto* base = reinterpret_cast<const uint8_t*>(GetModuleHandleW(nullptr));
            auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
            auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
            const IMAGE_SECTION_HEADER* s = IMAGE_FIRST_SECTION(nt);
            for (unsigned i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++s)
            {
                if (memcmp(s->Name, ".text", 5) == 0)
                {
                    begin = base + s->VirtualAddress;
                    size = s->Misc.VirtualSize;
                    return true;
                }
            }
            return false;
        }

        void find_rhi_global()
        {
            uint8_t bytes[64];
            bool any[64];
            size_t n = 0;
            parse_pattern(kRhiStorePattern, bytes, any, n);
            const uint8_t* text = nullptr;
            size_t size = 0;
            if (!text_section(text, size))
            {
                HSVR_LOG("Engine RHI: no code section found");
                return;
            }
            const uint8_t* hit = nullptr;
            int hits = 0;
            for (size_t i = 0; i + n <= size; ++i)
            {
                if (text[i] != bytes[0]) continue;
                size_t k = 1;
                while (k < n && (any[k] || text[i + k] == bytes[k])) ++k;
                if (k == n)
                {
                    if (!hit) hit = text + i;
                    ++hits;
                }
            }
            if (hits != 1)
            {
                HSVR_LOG("Engine RHI: the RHI start-up store was found %d times (need exactly 1); depth hand-over stays off", hits);
                return;
            }
            const uint8_t* store = hit + kRhiStoreOffset;
            int32_t rel = 0;
            memcpy(&rel, store + 3, 4);
            g_rhi_global = reinterpret_cast<void**>(const_cast<uint8_t*>(store + 7 + rel));
            HSVR_LOG("Engine RHI: global found at exe+0x%llx",
                     (unsigned long long)(reinterpret_cast<const uint8_t*>(g_rhi_global) -
                                          reinterpret_cast<const uint8_t*>(GetModuleHandleW(nullptr))));
        }

        bool code_matches(void* fn, const uint8_t* expect, size_t n)
        {
            return fn && address_in_game_image(fn) && memory_readable(fn, n) && memcmp(fn, expect, n) == 0;
        }

        void** rhi_vtable(void*& rhi)
        {
            rhi = nullptr;
            if (!g_rhi_global || !memory_readable(g_rhi_global, sizeof(void*))) return nullptr;
            rhi = *g_rhi_global;
            if (!rhi || !memory_readable(rhi, sizeof(void*))) return nullptr;
            void** vt = *reinterpret_cast<void***>(rhi);
            if (!address_in_game_image(vt) || !memory_readable(vt, sizeof(void*) * (kSlotCreateTexture2DFromResource + 1))) return nullptr;
            return vt;
        }

        using CreateFromResource = void** (*)(void* self, void** out, uint8_t format, uint64_t flags, const void* clear, ID3D12Resource* resource);
    } // namespace

    bool engine_rhi_ready()
    {
        if (g_checked.load()) return g_ok.load();
        std::lock_guard<std::mutex> lock(g_check_mutex);
        if (g_checked.load()) return g_ok.load();
        std::call_once(g_find_once, find_rhi_global);
        void* rhi = nullptr;
        void** vt = rhi_vtable(rhi);
        if (!vt) return false; // not made yet: try again next time
        bool ok = code_matches(vt[kSlotInterfaceType], kInterfaceTypeD3D12, sizeof(kInterfaceTypeD3D12)) &&
                  code_matches(vt[kSlotNonValidationRhi], kReturnThis, sizeof(kReturnThis)) &&
                  address_in_game_image(vt[kSlotCreateTexture2DFromResource]);
        g_ok.store(ok);
        g_checked.store(true);
        HSVR_LOG(ok ? "Engine RHI: D3D12 RHI checks passed" : "Engine RHI: the RHI's function table is not the expected D3D12 one; depth hand-over stays off");
        return ok;
    }

    void engine_rhi_add_ref(void* rhi_resource)
    {
        // FRHIResource keeps its reference count in the low bits of the 32-bit word at +8; the
        // engine's own AddRef is an atomic increment of that word.
        InterlockedIncrement(reinterpret_cast<volatile LONG*>(reinterpret_cast<uint8_t*>(rhi_resource) + 8));
    }

    void* engine_wrap_texture(ID3D12Resource* resource, uint8_t pixel_format, uint64_t create_flags, bool clear_depth_far)
    {
        if (!resource || !engine_rhi_ready()) return nullptr;
        void* rhi = nullptr;
        void** vt = rhi_vtable(rhi);
        if (!vt) return nullptr;
        // FClearValueBinding (20 bytes): binding kind (2 = depth/stencil), then depth, stencil.
        struct
        {
            int32_t binding;
            float depth;
            uint32_t stencil;
            uint32_t pad[2];
        } clear{clear_depth_far ? 2 : 0, 0.0f, 0, {0, 0}};
        void* texture = nullptr;
        auto fn = reinterpret_cast<CreateFromResource>(vt[kSlotCreateTexture2DFromResource]);
        fn(rhi, &texture, pixel_format, create_flags, &clear, resource);
        if (!texture) return nullptr;
        // Same D3D12 resource behind it, read the way the presenter already reads engine textures.
        if (engine_texture_resource(texture) != resource)
        {
            HSVR_LOG("Engine RHI: the wrapped texture does not lead back to our resource; not used");
            return nullptr; // its one reference is left: never freeing it is safer than a bad release
        }
        return texture;
    }
} // namespace hsvr
