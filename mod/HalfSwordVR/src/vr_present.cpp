#include "vr_present.hpp"

#include "controllers.hpp"
#include "wheel.hpp"
#include "ofxr_menu.hpp"
#include "tuner.hpp"

#include "config.hpp"
#include "engine_rhi.hpp"
#include "engine_slot.hpp"
#include "log.hpp"
#include "xr_loader.hpp"

#include <dxgi1_4.h>
#ifdef _MSC_VER
#include <intrin.h>
#define HSVR_RETURN_ADDRESS() _ReturnAddress()
#else
#define HSVR_RETURN_ADDRESS() __builtin_return_address(0)
#endif
#include <tlhelp32.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <deque>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

// XR_EXT_frame_synthesis (OpenXR extension 212), newer than the OpenXR headers in third_party.
#ifndef XR_EXT_frame_synthesis
#define XR_EXT_frame_synthesis 1
#define XR_EXT_FRAME_SYNTHESIS_EXTENSION_NAME "XR_EXT_frame_synthesis"
typedef XrFlags64 XrFrameSynthesisInfoFlagsEXT;
static const XrFrameSynthesisInfoFlagsEXT XR_FRAME_SYNTHESIS_INFO_USE_2D_MOTION_VECTOR_BIT_EXT = 0x00000001;
static const XrFrameSynthesisInfoFlagsEXT XR_FRAME_SYNTHESIS_INFO_REQUEST_RELAXED_FRAME_INTERVAL_BIT_EXT = 0x00000002;
static const XrStructureType XR_TYPE_FRAME_SYNTHESIS_INFO_EXT = (XrStructureType)1000211000;
static const XrStructureType XR_TYPE_FRAME_SYNTHESIS_CONFIG_VIEW_EXT = (XrStructureType)1000211001;
typedef struct XrFrameSynthesisInfoEXT
{
    XrStructureType type;
    const void* next;
    XrFrameSynthesisInfoFlagsEXT layerFlags;
    XrSwapchainSubImage motionVectorSubImage;
    XrVector4f motionVectorScale;
    XrVector4f motionVectorOffset;
    XrPosef appSpaceDeltaPose;
    XrSwapchainSubImage depthSubImage;
    float minDepth;
    float maxDepth;
    float nearZ;
    float farZ;
} XrFrameSynthesisInfoEXT;
typedef struct XrFrameSynthesisConfigViewEXT
{
    XrStructureType type;
    void* next;
    uint32_t recommendedMotionVectorImageRectWidth;
    uint32_t recommendedMotionVectorImageRectHeight;
} XrFrameSynthesisConfigViewEXT;
#endif

namespace hsvr
{
    // The head (between the eyes) in OpenXR LOCAL space, metres, and its heading about +Y (positive to the left).
    bool head_xr_pos_yaw(const FramePose& pose, float pos[3], float& xr_yaw);
    VrShared& shared()
    {
        static VrShared s;
        return s;
    }

    namespace
    {
        // Tiny COM smart pointer (avoids pulling in WRL so this file also builds with MinGW for checks).
        template <typename T>
        class Com
        {
          public:
            Com() = default;
            Com(const Com& o) : p(o.p)
            {
                if (p) p->AddRef();
            }
            Com(Com&& o) noexcept : p(o.p) { o.p = nullptr; }
            ~Com() { reset(); }
            Com& operator=(const Com& o)
            {
                if (this != &o)
                {
                    if (o.p) o.p->AddRef();
                    reset();
                    p = o.p;
                }
                return *this;
            }
            Com& operator=(Com&& o) noexcept
            {
                if (this != &o)
                {
                    reset();
                    p = o.p;
                    o.p = nullptr;
                }
                return *this;
            }
            void reset()
            {
                if (p)
                {
                    p->Release();
                    p = nullptr;
                }
            }
            void assign(T* raw)
            {
                if (raw) raw->AddRef();
                reset();
                p = raw;
            }
            T* get() const { return p; }
            T* operator->() const { return p; }
            T** put()
            {
                reset();
                return &p;
            }
            explicit operator bool() const { return p != nullptr; }

          private:
            T* p = nullptr;
        };

        // ---------------------------------------------------------------- frame pose pipeline --
        struct PresentItem
        {
            FramePose pose;
            int rect[2][4]{};
            bool rect_valid[2]{false, false};
            Com<ID3D12Resource> scene;
            // The engine's eye depth for this frame when it drew into the mod's depth texture (xr_depth), else null.
            Com<ID3D12Resource> depth;
        };

        struct Pipeline
        {
            std::mutex mutex;
            std::deque<FramePose> game_queue; // game thread -> presenting thread
            bool rects_started = false;       // render thread: a view rectangle of this frame was seen
            int rect[2][4]{};
            bool rect_valid[2]{false, false};
            std::deque<PresentItem> present_queue; // render thread -> presenting thread (picture and rectangles)
            FramePose last_latched;
            bool separate_mode = false;
            uint64_t sequence = 0;
            uint64_t dropped_game = 0;
            uint64_t dropped_present = 0;
            uint64_t reused_render = 0;
            uint64_t dropped_stale = 0;
            // Since the last statistics line: how many Presents had finished between a pose being
            // taken on the game thread and its picture being presented (last slot: 4 or more).
            uint64_t age_count[5]{};
            size_t depth_min = 99, depth_max = 0; // poses waiting when a Present looked
        };
        Pipeline g_pipe;

        // Presents of the game's window that have completely finished.
        std::atomic<uint64_t> g_presents_done{0};
        thread_local bool t_game_present = false;

        // Called with g_pipe.mutex held, once per Present: the pose the picture now being
        // presented was drawn with.
        //
        // Poses and pictures are matched by order, and order alone can stay one step out for good
        // (a pose whose frame was never drawn waits in the queue for ever, and every later picture
        // then goes out with the pose of the frame before it: the world swims when the head turns).
        // The engine gives a hard limit that catches this: the game thread may not start frame N
        // before the render thread finished frame N-2, which itself waits for the Present of frame
        // N-3. So between taking the pose of a frame and the start of its Present at most
        // `max_age` (2) other Presents can finish. A pose older than that belongs to an earlier
        // picture and is thrown away.
        bool take_pose_for_present(FramePose& out, size_t allowed, int max_age)
        {
            uint64_t done = g_presents_done.load();
            size_t depth = g_pipe.game_queue.size();
            g_pipe.depth_min = std::min(g_pipe.depth_min, depth);
            g_pipe.depth_max = std::max(g_pipe.depth_max, depth);
            while (g_pipe.game_queue.size() > allowed)
            {
                g_pipe.game_queue.pop_front();
                ++g_pipe.dropped_game;
            }
            if (max_age >= 0)
            {
                // Keep the newest even if it looks old (a long stall): something must be shown.
                while (g_pipe.game_queue.size() > 1 && g_pipe.game_queue.front().presents_done + (uint64_t)max_age < done)
                {
                    g_pipe.game_queue.pop_front();
                    ++g_pipe.dropped_stale;
                }
            }
            if (g_pipe.game_queue.empty())
            {
                ++g_pipe.reused_render;
                return false;
            }
            out = g_pipe.game_queue.front();
            g_pipe.game_queue.pop_front();
            uint64_t age = done >= out.presents_done ? done - out.presents_done : 0;
            ++g_pipe.age_count[age > 4 ? 4 : age];
            return true;
        }

        // ------------------------------------------------------------------------- OpenXR ----
        XrApi xr;
        XrInstance g_instance = XR_NULL_HANDLE;
        XrSystemId g_system = XR_NULL_SYSTEM_ID;
        std::atomic<XrSession> g_session{XR_NULL_HANDLE};
        std::atomic<XrSpace> g_local_space{XR_NULL_HANDLE};
        std::atomic<int64_t> g_frame_time{0};
        std::atomic<int64_t> g_frame_period{11111111};
        bool g_vr_available = false;
        bool g_vr_failed = false;
        bool g_fake_headset = false;

        // Pretend headset for tests without SteamVR: sits at the origin and looks slowly left and right.
        void fake_pose(FramePose& pose)
        {
            double t = now_seconds();
            Config cfg = config();
            // Held still at a chosen direction (for comparing pictures frame against frame), or
            // moving around that direction by the chosen amount.
            float amount = cfg.dev_fake_still ? 0.0f : (float)cfg.dev_fake_scale;
            const float to_radians = 3.14159265f / 180.0f;
            float yaw = (float)cfg.dev_fake_yaw * to_radians + (float)std::sin(t * 1.0) * 0.35f * amount;     // positive = left
            float pitch = (float)cfg.dev_fake_pitch * to_radians + (float)std::sin(t * 0.6) * 0.15f * amount; // positive = up
            // OpenXR orientation: yaw about +Y, then pitch about the head's +X.
            float cy = std::cos(yaw * 0.5f), sy = std::sin(yaw * 0.5f);
            float cp = std::cos(pitch * 0.5f), sp = std::sin(pitch * 0.5f);
            float qx = cy * sp, qy = sy * cp, qz = -sy * sp, qw = cy * cp;
            float sway = (float)std::sin(t * 0.4) * 0.10f * amount; // metres, side to side
            for (int e = 0; e < 2; ++e)
            {
                float side = e == 0 ? -0.032f : 0.032f;
                XrEyeRaw& eye = pose.eye[e];
                // Eye offset along the head's right axis (rotated by yaw only; good enough for a test).
                eye.px = sway + side * std::cos(yaw);
                eye.py = 0.0f;
                eye.pz = -side * std::sin(yaw);
                eye.qx = qx;
                eye.qy = qy;
                eye.qz = qz;
                eye.qw = qw;
                eye.angle_left = e == 0 ? -0.87f : -0.70f;
                eye.angle_right = e == 0 ? 0.70f : 0.87f;
                eye.angle_up = 0.79f;
                eye.angle_down = -0.79f;
            }
            pose.valid = true;
            pose.predicted_time = 0;
        }

        std::mutex g_recenter_mutex;
        Recenter g_recenter;
        float g_recenter_xr_pos[3]{0, 0, 0};
        float g_recenter_xr_yaw = 0.0f;
        int g_recenter_count = 0; // bumped by every recenter (Home): a panel that is up moves to the new spot


        const char* xr_result_name(XrResult r)
        {
            static thread_local char buffer[XR_MAX_RESULT_STRING_SIZE];
            if (xr.ResultToString && g_instance != XR_NULL_HANDLE && XR_SUCCEEDED(xr.ResultToString(g_instance, r, buffer))) return buffer;
            snprintf(buffer, sizeof(buffer), "XrResult %d", (int)r);
            return buffer;
        }

        bool process_running(const wchar_t* exe_name)
        {
            HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
            if (snap == INVALID_HANDLE_VALUE) return false;
            PROCESSENTRY32W entry{};
            entry.dwSize = sizeof(entry);
            bool found = false;
            if (Process32FirstW(snap, &entry))
            {
                do
                {
                    if (_wcsicmp(entry.szExeFile, exe_name) == 0)
                    {
                        found = true;
                        break;
                    }
                } while (Process32NextW(snap, &entry));
            }
            CloseHandle(snap);
            return found;
        }

        void copy_eye(XrEyeRaw& out, const XrView& view)
        {
            out.px = view.pose.position.x;
            out.py = view.pose.position.y;
            out.pz = view.pose.position.z;
            out.qx = view.pose.orientation.x;
            out.qy = view.pose.orientation.y;
            out.qz = view.pose.orientation.z;
            out.qw = view.pose.orientation.w;
            out.angle_left = view.fov.angleLeft;
            out.angle_right = view.fov.angleRight;
            out.angle_up = view.fov.angleUp;
            out.angle_down = view.fov.angleDown;
        }

        // Locates both eyes at `time`. Keeps the previous orientation/position where tracking is lost.
        bool locate_views(XrTime time, FramePose& io)
        {
            XrSession session = g_session.load();
            XrSpace space = g_local_space.load();
            if (session == XR_NULL_HANDLE || space == XR_NULL_HANDLE) return false;
            XrView views[2]{{XR_TYPE_VIEW}, {XR_TYPE_VIEW}};
            XrViewLocateInfo info{XR_TYPE_VIEW_LOCATE_INFO};
            info.viewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
            info.displayTime = time;
            info.space = space;
            XrViewState state{XR_TYPE_VIEW_STATE};
            uint32_t count = 0;
            XrResult r = xr.LocateViews(session, &info, &state, 2, &count, views);
            if (XR_FAILED(r) || count < 2)
            {
                HSVR_LOG_EVERY(5.0, "xrLocateViews failed: %s", xr_result_name(r));
                return false;
            }
            bool orientation_ok = (state.viewStateFlags & XR_VIEW_STATE_ORIENTATION_VALID_BIT) != 0;
            bool position_ok = (state.viewStateFlags & XR_VIEW_STATE_POSITION_VALID_BIT) != 0;
            for (int e = 0; e < 2; ++e)
            {
                XrEyeRaw fresh;
                copy_eye(fresh, views[e]);
                XrEyeRaw& dst = io.eye[e];
                if (!orientation_ok && io.valid)
                {
                    fresh.qx = dst.qx;
                    fresh.qy = dst.qy;
                    fresh.qz = dst.qz;
                    fresh.qw = dst.qw;
                }
                if (!position_ok && io.valid)
                {
                    fresh.px = dst.px;
                    fresh.py = dst.py;
                    fresh.pz = dst.pz;
                }
                dst = fresh;
            }
            if (!orientation_ok && !io.valid) return false;
            io.predicted_time = time;
            io.valid = true;
            return true;
        }

        // --------------------------------------------------------------------------- D3D12 ----
        struct XrSwap
        {
            XrSwapchain handle = XR_NULL_HANDLE;
            int width = 0, height = 0;
            std::vector<XrSwapchainImageD3D12KHR> images;
            Com<ID3D12DescriptorHeap> rtv_heap;
            Com<ID3D12DescriptorHeap> dsv_heap; // depth swapchains only
        };

        struct FrameResources
        {
            Com<ID3D12CommandAllocator> allocator;
            UINT64 fence_value = 0;
        };

        constexpr int kRing = 8;
        constexpr int kSrvPerFrame = 4; // 0 scene, 1 flat UI (the weapon wheel is cut from it), 2 the engine's eye depth, 3 the tuning editor

        struct Gfx
        {
            bool ready = false;
            IDXGISwapChain* game_swapchain = nullptr; // not owned; identity only
            Com<ID3D12Device> device;
            Com<ID3D12CommandQueue> queue;
            FrameResources ring[kRing];
            int ring_index = 0;
            Com<ID3D12GraphicsCommandList> cmd;
            Com<ID3D12Fence> fence;
            UINT64 fence_counter = 0;
            HANDLE fence_event = nullptr;
            Com<ID3D12RootSignature> root_signature;
            Com<ID3D12PipelineState> pipeline;
            // The same shader laying its source over what an eye already holds (the game's HUD over the view).
            Com<ID3D12PipelineState> blend_pipeline;
            // The same shader set up for drawing into the game window (monitor picture).
            Com<ID3DBlob> vs_blob, ps_blob;
            Com<ID3D12PipelineState> window_pipeline, window_blend_pipeline;
            DXGI_FORMAT window_format = DXGI_FORMAT_UNKNOWN;
            bool window_pipeline_failed = false;
            Com<ID3D12DescriptorHeap> window_rtv_heap; // slot 0: monitor picture, slot 1: clear, slot 2: clear of a stand-in
            Com<ID3D12DescriptorHeap> srv_heap;
            UINT srv_size = 0, rtv_size = 0;
            DXGI_FORMAT xr_format = DXGI_FORMAT_UNKNOWN;
            XrSwap eye[2];
            // The eyes' depth for SteamVR (xr_depth): one depth swapchain per eye, filled from the engine's depth.
            XrSwap eye_depth[2];
            bool depth_ok = false;
            DXGI_FORMAT depth_format = DXGI_FORMAT_UNKNOWN;
            UINT dsv_size = 0;
            Com<ID3D12PipelineState> depth_pipeline;
            // Frame synthesis (XR_EXT_frame_synthesis): per-eye motion vector images. No motion of its own is sent yet
            // (all zero: only head and depth), so moving things are not carried forward between the game's frames.
            XrSwap eye_motion[2];
            bool synthesis_ok = false;
            DXGI_FORMAT motion_format = DXGI_FORMAT_UNKNOWN;
            uint64_t synthesis_frames = 0;
            uint64_t depth_frames = 0, depth_missing = 0;
            bool depth_rect_logged = false;
            // One look at the engine's depth on the CPU, a while into VR, to check what it drew and where (log only).
            Com<ID3D12Resource> depth_probe;
            D3D12_PLACED_SUBRESOURCE_FOOTPRINT depth_probe_fp{};
            UINT64 depth_probe_fence = 0;
            int depth_probe_state = 0; // 0 not yet, 1 copy submitted, 2 done
            XrSwap ui;
            // The weapon wheel (wheel.hpp): the game's own wheel widget, cut out of the flat UI copy into this swapchain.
            XrSwap wheel;
            bool wheel_ok = false;
            // The live weapon tuning editor (tuner.hpp): its picture, drawn on the CPU, uploaded into tuner_tex when it changes.
            XrSwap tuner;
            bool tuner_ok = false;
            Com<ID3D12Resource> tuner_tex, tuner_upload;
            uint8_t* tuner_mapped = nullptr;
            D3D12_PLACED_SUBRESOURCE_FOOTPRINT tuner_fp{};
            D3D12_RESOURCE_STATES tuner_state = D3D12_RESOURCE_STATE_COPY_DEST;
            uint64_t tuner_generation = 0;
            bool tuner_has_picture = false;
            std::vector<uint32_t> tuner_pixels;
            // Copy of the window's back buffer (flat UI) that we can sample.
            Com<ID3D12Resource> ui_copy;
            DXGI_FORMAT ui_copy_format = DXGI_FORMAT_UNKNOWN;
            UINT ui_copy_width = 0, ui_copy_height = 0;
            D3D12_RESOURCE_STATES ui_copy_state = D3D12_RESOURCE_STATE_COPY_DEST;
            // Session state.
            bool session_running = false;
            XrSessionState session_state = XR_SESSION_STATE_UNKNOWN;
            bool session_lost = false;
            PresentItem last_item;
            bool have_last_item = false;
            // Checks on the wipe of the window buffer (see clear_next_window_buffer).
            ID3D12Resource* wiped_buffer = nullptr; // identity only, never used as a reference
            UINT wiped_index = 0;
            uint64_t wipes = 0, wipe_mismatches = 0, wipe_checks = 0;
            // Eye pictures with the game's HUD laid over them, and frames with the weapon wheel cut out of the HUD/panel.
            uint64_t hud_frames = 0, wheel_cut_frames = 0;
            int last_flat_place = -1; // where the flat picture went last frame: 0 nowhere, 1 the view, 2 the panel
            // Where the floating panel stands while it is up (OpenXR LOCAL space): set when it comes up, kept until it goes.
            bool panel_placed = false;
            float panel_pos[3]{0, 0, 0};
            float panel_yaw = 0.0f;
            int panel_recenter_count = -1;
            bool swapchain_logged = false;
            ID3D12Resource* logged_scene = nullptr;
            uint64_t presents = 0;
        };
        Gfx g;
        std::mutex g_present_mutex;

        // ---- frame pacing ---------------------------------------------------------------------------
        // Each game frame gets its own OpenXR frame, as in Unreal's own OpenXR plugin: the game thread calls
        // xrWaitFrame as the frame starts and so learns exactly when that frame will be on the display
        // (predictedDisplayTime). The eyes and the controllers are located for that moment, and the picture goes
        // out with that same time in xrEndFrame. Before this the frame was waited for on the presenting thread
        // and the game thread guessed how many frames ahead its picture would land (an averaged lead): the guess
        // was a frame off whenever the pipeline depth changed (Dec 8 log: lead wandered 0 to 28 ms, pose to
        // picture 0, 1 or 2 Presents within the same 10 s).
        //
        // OpenXR order: Wait, Begin, End per frame, Begin only after the previous frame's End, and never a second
        // Wait before the first was begun. The game thread waits; the frame is begun by whoever comes last: the
        // game thread right after its wait (previous frame already ended) or the presenting thread right after it
        // ends the previous frame. A frame record carries its display time from the wait to the End.
        struct PaceRecord
        {
            XrTime time = 0;
            int64_t period = 0;
            bool should_render = true;
        };
        struct Pacer
        {
            std::mutex m;
            std::condition_variable cv;
            bool waiting = false; // a thread is inside xrWaitFrame
            bool pending = false; // waited for, not begun yet
            PaceRecord pending_rec;
            bool begun = false; // begun, not ended yet
            PaceRecord begun_rec;
            XrTime last_time = 0; // display time of the newest wait
            // Statistics since the last Stats line.
            uint64_t game_waits = 0, game_skips = 0, present_waits = 0, pump_waits = 0;
            double game_wait_ms = 0.0, game_wait_max_ms = 0.0;     // inside xrWaitFrame on the game thread
            double game_hold_ms = 0.0, game_hold_max_ms = 0.0;     // waiting for the frame before to be begun
            uint64_t end_same = 0, end_early = 0, end_late = 0;    // picture's pose time vs its display time
            uint64_t end_unknown = 0, extra_ends = 0, begin_failed = 0;
            uint64_t held_late = 0; // new pictures not sent because their own frame was already ended (see end_frame)
            uint64_t hold_gave_up = 0;
            double late_offset_ms_sum = 0.0; // how far after its own display time a late picture's frame is
            uint64_t late_offset_count = 0;
            bool held_last = false;          // the last new picture was held back (not counted, kept across lines)
            int hold_cooldown = 0;           // pictures left before holding back is tried again
            double horizon_ms_sum = 0.0;                           // display time minus now, at the pose latch
            uint64_t horizon_count = 0;
            double end_margin_ms_sum = 0.0, end_margin_min_ms = 1e9; // display time minus now, at xrEndFrame
            uint64_t end_margin_count = 0;
        };
        Pacer g_pace;
        // The game thread waits for its frames while the headset shows the game (set by the presenting thread).
        std::atomic<bool> g_game_paces{false};
        // After a wait for the frame before to be begun timed out (no Presents), the game thread stops waiting until
        // a Present comes again, so a stall costs one wait and not one per frame.
        std::atomic<bool> g_pace_stalled{false};
        // Display time of the frame the game thread is on (from its wait, or the last one plus a period).
        std::atomic<int64_t> g_game_frame_time{0};
        std::atomic<bool> g_game_frame_waited{false};

        PFN_xrConvertWin32PerformanceCounterToTimeKHR g_xr_qpc_to_time = nullptr;
        // The runtime's clock now (0 if the runtime can't tell).
        XrTime xr_now()
        {
            if (!g_xr_qpc_to_time || g_instance == XR_NULL_HANDLE) return 0;
            LARGE_INTEGER qpc;
            QueryPerformanceCounter(&qpc);
            XrTime t = 0;
            return XR_SUCCEEDED(g_xr_qpc_to_time(g_instance, &qpc, &t)) ? t : 0;
        }

        // With g_pace.m held: begins the waited frame if the one before has been ended.
        void pace_try_begin_locked()
        {
            if (!g_pace.pending || g_pace.begun) return;
            g_pace.pending = false;
            XrResult r = xr.BeginFrame(g_session.load(), nullptr);
            if (XR_FAILED(r))
            {
                ++g_pace.begin_failed;
                HSVR_LOG_EVERY(5.0, "xrBeginFrame failed: %s", xr_result_name(r));
            }
            else
            {
                g_pace.begun = true;
                g_pace.begun_rec = g_pace.pending_rec;
            }
            g_pace.cv.notify_all();
        }

        // Waits for the next frame (xrWaitFrame) and begins it when it can. `hold_ms`: how long to wait for an
        // earlier waited frame to be begun first (OpenXR allows one waited frame not yet begun). False when no wait
        // was made (held too long, or the wait failed).
        bool pace_wait(int who, double hold_ms, PaceRecord* out)
        {
            XrSession session = g_session.load();
            if (session == XR_NULL_HANDLE) return false;
            std::unique_lock<std::mutex> lock(g_pace.m);
            auto held_from = std::chrono::steady_clock::now();
            bool free = g_pace.cv.wait_for(lock, std::chrono::duration<double, std::milli>(hold_ms), [] { return !g_pace.waiting && !g_pace.pending; });
            double held = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - held_from).count();
            if (who == 0)
            {
                g_pace.game_hold_ms += held;
                g_pace.game_hold_max_ms = std::max(g_pace.game_hold_max_ms, held);
            }
            if (!free) return false;
            g_pace.waiting = true;
            lock.unlock();
            XrFrameState fs{XR_TYPE_FRAME_STATE};
            auto wait_from = std::chrono::steady_clock::now();
            XrResult r = xr.WaitFrame(session, nullptr, &fs);
            double waited = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - wait_from).count();
            lock.lock();
            g_pace.waiting = false;
            if (XR_FAILED(r))
            {
                g_pace.cv.notify_all();
                lock.unlock();
                HSVR_LOG_EVERY(5.0, "xrWaitFrame failed: %s", xr_result_name(r));
                return false;
            }
            if (who == 0)
            {
                ++g_pace.game_waits;
                g_pace.game_wait_ms += waited;
                g_pace.game_wait_max_ms = std::max(g_pace.game_wait_max_ms, waited);
            }
            else if (who == 1) ++g_pace.present_waits;
            else ++g_pace.pump_waits;
            PaceRecord rec;
            rec.time = fs.predictedDisplayTime;
            rec.period = fs.predictedDisplayPeriod > 0 ? fs.predictedDisplayPeriod : g_frame_period.load();
            rec.should_render = fs.shouldRender == XR_TRUE;
            g_pace.pending = true;
            g_pace.pending_rec = rec;
            g_pace.last_time = rec.time;
            g_frame_time.store(rec.time);
            if (fs.predictedDisplayPeriod > 0) g_frame_period.store(fs.predictedDisplayPeriod);
            pace_try_begin_locked();
            g_pace.cv.notify_all();
            if (out) *out = rec;
            return true;
        }

        // Makes sure a frame is begun for the picture about to go out (presenting thread and helper thread).
        // The game thread normally has it waited for already; if it is inside its wait right now, its frame is
        // taken when it comes; with nothing waited at all (the game thread is not pacing, or skipped a wait) this
        // thread waits itself. False when no frame could be begun.
        bool pace_ensure_begun(int who)
        {
            {
                std::unique_lock<std::mutex> lock(g_pace.m);
                pace_try_begin_locked();
                if (g_pace.begun) return true;
                if (g_pace.waiting)
                {
                    g_pace.cv.wait_for(lock, std::chrono::milliseconds(100), [] { return g_pace.begun || !g_pace.waiting; });
                    pace_try_begin_locked();
                    if (g_pace.begun) return true;
                }
            }
            pace_wait(who, 100.0, nullptr);
            std::lock_guard<std::mutex> lock(g_pace.m);
            pace_try_begin_locked();
            return g_pace.begun;
        }

        // The begun frame (copy). False when none is begun.
        bool pace_begun(PaceRecord& out)
        {
            std::lock_guard<std::mutex> lock(g_pace.m);
            out = g_pace.begun_rec;
            return g_pace.begun;
        }

        // Ends the begun frame with `fei` (its displayTime is set here to the frame's own), then begins the next
        // waited frame if there is one. Returns the xrEndFrame result (XR_ERROR_CALL_ORDER_INVALID with no frame begun).
        XrResult pace_end(XrFrameEndInfo& fei)
        {
            std::lock_guard<std::mutex> lock(g_pace.m);
            if (!g_pace.begun) return XR_ERROR_CALL_ORDER_INVALID;
            fei.displayTime = g_pace.begun_rec.time;
            XrTime now = xr_now();
            if (now > 0)
            {
                double margin = (double)(fei.displayTime - now) / 1e6;
                g_pace.end_margin_ms_sum += margin;
                g_pace.end_margin_min_ms = std::min(g_pace.end_margin_min_ms, margin);
                ++g_pace.end_margin_count;
            }
            XrResult r = xr.EndFrame(g_session.load(), &fei);
            g_pace.begun = false;
            pace_try_begin_locked();
            g_pace.cv.notify_all();
            return r;
        }

        // Forget every frame in flight (session ended or lost). Waits briefly for a wait in progress to come back.
        void pace_reset()
        {
            g_game_paces.store(false);
            std::unique_lock<std::mutex> lock(g_pace.m);
            g_pace.cv.wait_for(lock, std::chrono::milliseconds(500), [] { return !g_pace.waiting; });
            g_pace.pending = false;
            g_pace.begun = false;
            g_pace.cv.notify_all();
        }

        // ---- the engine's eye depth in the mod's own texture (xr_depth) ----
        bool g_xr_depth_extension = false;                 // XR_KHR_composition_layer_depth enabled on the instance
        bool g_xr_synthesis_extension = false;             // XR_EXT_frame_synthesis enabled on the instance
        uint32_t g_mv_width = 0, g_mv_height = 0;          // the runtime's motion vector image size per eye
        std::atomic<ID3D12Device*> g_depth_device{nullptr}; // set once the depth swapchains exist (identity; the game's device)
        struct EyeDepthTexture
        {
            Com<ID3D12Resource> resource;
            void* engine = nullptr; // the engine's texture around it; the mod keeps one engine reference for ever
            uint32_t width = 0, height = 0;
        };
        std::mutex g_depth_mutex;
        EyeDepthTexture g_depth;                    // the one handed out now
        std::vector<EyeDepthTexture> g_depth_old;   // earlier sizes: kept, as the engine may still hold them
        bool g_depth_given = false;                 // handed out since the last finished frame
        bool g_depth_refused_logged = false;
        std::atomic<uint64_t> g_depth_handed{0}, g_depth_made{0};

        using PresentFn = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain*, UINT, UINT);
        using Present1Fn = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain1*, UINT, UINT, const DXGI_PRESENT_PARAMETERS*);
        PresentFn g_original_present = nullptr;
        Present1Fn g_original_present1 = nullptr;
        thread_local bool t_in_present = false;

        // A Direct3D 12 swap chain does not tell us which command queue it presents on, so we
        // watch the queues the game submits work to and pick the one that belongs to its device.
        using ExecuteFn = void(STDMETHODCALLTYPE*)(ID3D12CommandQueue*, UINT, ID3D12CommandList* const*);
        ExecuteFn g_original_execute = nullptr;
        std::atomic<bool> g_queue_search_over{false};
        std::mutex g_queue_mutex;
        std::vector<Com<ID3D12CommandQueue>> g_seen_queues;

        // ---- keeping the add-on's window copy and the mod's own work in order ----------------
        // An add-on (frame generation / Streamline) copies the game's finished stand-in picture
        // (its menus) into the real window buffer. The mod reads that same window buffer for the
        // menu panel and wipes window buffers and stand-ins after each Present. If the add-on
        // submits its copy on a queue other than the mod's, nothing orders the two on the GPU:
        // the panel can be read mid-copy (part old, part new, tile by tile) or a wipe can land on
        // a picture still being copied. So the command lists that copy into a window buffer are
        // noted (note_copy_into_window), and when one is executed on another queue that queue
        // first waits for the mod's last submitted work, then signals a fence that the mod's next
        // submit waits for.
        std::mutex g_wcopy_mutex;
        std::vector<ID3D12CommandList*> g_wcopy_lists; // recorded a copy into a window buffer, not executed yet (identity only)
        std::atomic<bool> g_wcopy_pending{false};
        std::atomic<ID3D12CommandQueue*> g_mod_queue{nullptr}; // identity only
        std::atomic<ID3D12Fence*> g_mod_fence{nullptr};        // the mod's own fence (owned by g)
        std::atomic<UINT64> g_mod_fence_submitted{0};          // last value the mod's queue was told to signal
        Com<ID3D12Fence> g_wcopy_fence;                        // signalled by the add-on's queue after its copy
        std::atomic<UINT64> g_wcopy_value{0};
        UINT64 g_wcopy_waited = 0; // present thread only
        std::atomic<uint64_t> g_wcopy_same_queue{0}, g_wcopy_other_queue{0};
        std::atomic<ID3D12CommandQueue*> g_wcopy_logged_queue{nullptr};

        void note_window_copy_list(ID3D12CommandList* list)
        {
            if (!list) return;
            std::lock_guard<std::mutex> lock(g_wcopy_mutex);
            for (ID3D12CommandList* l : g_wcopy_lists)
                if (l == list) return;
            if (g_wcopy_lists.size() >= 32) g_wcopy_lists.erase(g_wcopy_lists.begin()); // recorded and never executed
            g_wcopy_lists.push_back(list);
            g_wcopy_pending.store(true, std::memory_order_relaxed);
        }

        void STDMETHODCALLTYPE hooked_execute(ID3D12CommandQueue* self, UINT count, ID3D12CommandList* const* lists)
        {
            if (g_wcopy_pending.load(std::memory_order_relaxed) && self && lists)
            {
                ID3D12CommandQueue* mod_queue = g_mod_queue.load(std::memory_order_relaxed);
                bool copies = false;
                {
                    std::lock_guard<std::mutex> lock(g_wcopy_mutex);
                    for (UINT i = 0; i < count; ++i)
                    {
                        for (size_t k = 0; k < g_wcopy_lists.size(); ++k)
                        {
                            if (g_wcopy_lists[k] != lists[i]) continue;
                            g_wcopy_lists.erase(g_wcopy_lists.begin() + (std::ptrdiff_t)k);
                            copies = true;
                            break;
                        }
                    }
                    g_wcopy_pending.store(!g_wcopy_lists.empty(), std::memory_order_relaxed);
                }
                if (copies && mod_queue)
                {
                    if (self == mod_queue)
                    {
                        g_wcopy_same_queue.fetch_add(1, std::memory_order_relaxed);
                    }
                    else
                    {
                        g_wcopy_other_queue.fetch_add(1, std::memory_order_relaxed);
                        if (g_wcopy_logged_queue.exchange(self) != self)
                        {
                            HSVR_LOG("D3D: the menus are copied into the window on another queue (%p; the mod's is %p): the two are now kept in order with fences",
                                     (void*)self, (void*)mod_queue);
                        }
                        ID3D12Fence* mod_fence = g_mod_fence.load();
                        if (g_wcopy_fence && mod_fence)
                        {
                            // Not before the mod's last wipe of these pictures is done...
                            UINT64 ours = g_mod_fence_submitted.load();
                            if (ours) self->Wait(mod_fence, ours);
                            g_original_execute(self, count, lists);
                            // ...and the mod's next read of the window waits for this copy.
                            UINT64 v = g_wcopy_value.load() + 1;
                            if (SUCCEEDED(self->Signal(g_wcopy_fence.get(), v))) g_wcopy_value.store(v);
                            return;
                        }
                    }
                }
            }
            if (!g_queue_search_over.load(std::memory_order_relaxed) && self)
            {
                std::lock_guard<std::mutex> lock(g_queue_mutex);
                bool known = false;
                for (auto& q : g_seen_queues) known = known || q.get() == self;
                if (!known && g_seen_queues.size() < 16 && !g_queue_search_over.load())
                {
                    D3D12_COMMAND_QUEUE_DESC desc = self->GetDesc();
                    if (desc.Type == D3D12_COMMAND_LIST_TYPE_DIRECT)
                    {
                        Com<ID3D12CommandQueue> keep;
                        keep.assign(self);
                        g_seen_queues.push_back(std::move(keep));
                    }
                }
            }
            g_original_execute(self, count, lists);
        }

        bool same_object(IUnknown* a, IUnknown* b)
        {
            if (!a || !b) return false;
            Com<IUnknown> ia, ib;
            if (FAILED(a->QueryInterface(IID_PPV_ARGS(ia.put()))) || FAILED(b->QueryInterface(IID_PPV_ARGS(ib.put())))) return false;
            return ia.get() == ib.get();
        }

        // True if the swap chain object holds a pointer to this queue somewhere near its start.
        bool swapchain_refers_to(IDXGISwapChain* swapchain, ID3D12CommandQueue* queue)
        {
            const uint8_t* base = reinterpret_cast<const uint8_t*>(swapchain);
            for (size_t offset = 0; offset < 0x800; offset += sizeof(void*))
            {
                const uint8_t* p = base + offset;
                // Check each page once before reading from it.
                if ((offset == 0 || (reinterpret_cast<uintptr_t>(p) & 0xFFF) == 0) && !memory_readable(p, sizeof(void*))) return false;
                void* value = nullptr;
                memcpy(&value, p, sizeof(value));
                if (value == queue) return true;
            }
            return false;
        }

        // The game's graphics queue for this swap chain, or null if it has not submitted work yet.
        Com<ID3D12CommandQueue> find_game_queue(IDXGISwapChain* swapchain, ID3D12Device* device)
        {
            std::lock_guard<std::mutex> lock(g_queue_mutex);
            std::vector<ID3D12CommandQueue*> matches;
            for (auto& q : g_seen_queues)
            {
                Com<ID3D12Device> queue_device;
                if (SUCCEEDED(q->GetDevice(IID_PPV_ARGS(queue_device.put()))) && same_object(queue_device.get(), device)) matches.push_back(q.get());
            }
            Com<ID3D12CommandQueue> chosen;
            if (matches.empty()) return chosen;
            ID3D12CommandQueue* pick = matches[0];
            if (matches.size() > 1)
            {
                int referred = 0;
                for (ID3D12CommandQueue* q : matches)
                {
                    if (swapchain_refers_to(swapchain, q))
                    {
                        if (referred++ == 0) pick = q;
                    }
                }
                HSVR_LOG("D3D: the game uses %zu graphics queues; %d of them belong to the swap chain", matches.size(), referred);
            }
            chosen.assign(pick);
            g_queue_search_over.store(true);
            g_seen_queues.clear();
            return chosen;
        }

        const char* kShaderSource = R"(
cbuffer Constants : register(b0)
{
    float4 uvRect;   // xy = offset, zw = scale
    float4 params;   // x: decode sRGB, y: 1 = key black to transparent, 2 = same plus the source's alpha, z: alpha gain, w: minimum alpha (backdrop)
    float4 cursor;   // xy = uv (negative = none), z = aspect (w/h), w = radius (fraction of height)
    // Monitor picture as a camera of its own (view0.w > 0): rows of the turn from that camera
    // into the eye, the camera's half-width/height as tangents in .w, and the eye's tangent
    // extents (left, right, up, down) in eyeTan. uvRect is then the eye's rectangle.
    float4 view0;
    float4 view1;
    float4 view2;
    float4 eyeTan;
    float4 cursor2;  // a second pointer, drawn orange (the weapon wheel's right hand); xy = uv (negative = none), z = aspect, w = radius
    // hud.x > 0: the game window's HUD picture laid over one eye, fixed to the head: eyeTan = the eye's tangent extents
    // (left, right, up, down); view0..2.xyz = the rows of the turn from the eye's frame into the head's (both eyes share the
    // head's, so the picture sits at infinity); hud.y / hud.w = the tangents where the picture's left/right and top/bottom
    // edges sit; hud.z = 1: the picture's alpha is its coverage (8-bit window), 0: only its brightness is (2-bit window).
    float4 hud;
    // A rectangle of the source (xy = top left, zw = bottom right, in source uv) drawn as nothing:
    // the game's weapon wheel, which has a layer of its own. zw <= xy = none.
    float4 cut;
    // hud2.x: the game's blackout (BLACK alpha, 0..1); hud2.y: the most it darkens (hud_black_max); hud2.z / hud2.w: the
    // tangents (from straight ahead, in the head's frame) where it starts and where it is full (hud_black_clear/ramp_deg).
    float4 hud2;
};
Texture2D sourceTexture : register(t0);
SamplerState linearSampler : register(s0);
struct VSOut { float4 pos : SV_Position; float2 uv : TEXCOORD0; };
VSOut VSMain(uint id : SV_VertexID)
{
    VSOut o;
    float2 p = float2((id << 1) & 2, id & 2);
    o.uv = p;
    o.pos = float4(p * float2(2.0, -2.0) + float2(-1.0, 1.0), 0.0, 1.0);
    return o;
}
float3 SrgbToLinear(float3 c)
{
    float3 lo = c / 12.92;
    float3 hi = pow((c + 0.055) / 1.055, 2.4);
    return lerp(hi, lo, step(c, 0.04045));
}
float4 PSMain(VSOut i) : SV_Target
{
    float2 uv = uvRect.xy + i.uv * uvRect.zw;
    if (view0.w > 0.0)
    {
        float3 ds = float3((i.uv.x * 2.0 - 1.0) * view0.w, (1.0 - i.uv.y * 2.0) * view1.w, -1.0);
        float3 de = float3(dot(view0.xyz, ds), dot(view1.xyz, ds), dot(view2.xyz, ds));
        if (de.z > -1e-4) return float4(0.0, 0.0, 0.0, 1.0);
        float2 t = de.xy / -de.z;
        float2 e = float2((t.x - eyeTan.x) / (eyeTan.y - eyeTan.x), (eyeTan.z - t.y) / (eyeTan.z - eyeTan.w));
        if (any(e < 0.0) || any(e > 1.0)) return float4(0.0, 0.0, 0.0, 1.0);
        uv = uvRect.xy + e * uvRect.zw;
    }
    if (hud.x > 0.5)
    {
        // This eye pixel's direction, turned into the head's frame (x right, y up, -z ahead), as tangents.
        float3 ds = float3(lerp(eyeTan.x, eyeTan.y, i.uv.x), lerp(eyeTan.z, eyeTan.w, i.uv.y), -1.0);
        float3 dh = float3(dot(view0.xyz, ds), dot(view1.xyz, ds), dot(view2.xyz, ds));
        if (dh.z > -1e-4) return float4(0.0, 0.0, 0.0, 0.0);
        float2 t = dh.xy / -dh.z;
        // The flat picture across the head's view: its edges at hud.y / hud.w (beyond them its edge carries on).
        float2 p = saturate(float2(0.5 + 0.5 * t.x / hud.y, 0.5 - 0.5 * t.y / hud.w));
        float4 ui = float4(0.0, 0.0, 0.0, 0.0);
        if (!(cut.z > cut.x && cut.w > cut.y && all(p >= cut.xy) && all(p <= cut.zw)))
        {
            float4 s = sourceTexture.SampleLevel(linearSampler, p, 0);
            float3 c = saturate(s.rgb);
            // Drawn over transparent black, the picture is already colour x opacity; its alpha adds up the coverage.
            float a = max(max(c.r, max(c.g, c.b)), hud.z > 0.5 ? saturate(s.a) : 0.0);
            ui = float4(c, a);
        }
        // The game's blackout: as dark as the game makes it (at most hud2.y), nothing within hud2.z of straight ahead,
        // full from hud2.w out.
        float dark = min(saturate(hud2.x), hud2.y) * smoothstep(hud2.z, hud2.w, length(t));
        if (params.x > 0.5)
        {
            // Flat lays its HUD over a gamma-encoded picture; the eye's picture blends in linear light. The colour is
            // decoded, and each layer's opacity becomes the one that darkens what is under it as much as flat does.
            ui.rgb = SrgbToLinear(ui.rgb);
            ui.a = 1.0 - pow(1.0 - saturate(ui.a), 2.2);
            dark = 1.0 - pow(1.0 - dark, 2.2);
        }
        // The blackout over the HUD (both premultiplied).
        return float4(ui.rgb * (1.0 - dark), dark + ui.a * (1.0 - dark));
    }
    if (cut.z > cut.x && cut.w > cut.y && all(uv >= cut.xy) && all(uv <= cut.zw)) return float4(0.0, 0.0, 0.0, 0.0);
    float4 texel = sourceTexture.SampleLevel(linearSampler, uv, 0);
    float3 rgb = saturate(texel.rgb);
    float a = 1.0;
    if (params.y > 0.5)
    {
        // The source is flat UI drawn over black, so its colour is already "colour times
        // opacity". Brightness is the best guess at opacity; the output stays premultiplied,
        // so faint glows stay faint instead of turning into solid colour.
        a = max(saturate(max(rgb.r, max(rgb.g, rgb.b)) * params.z), params.w);
        // The engine's UI pass also adds up how much of each pixel it covered in the alpha
        // channel (the buffer starts at 0). Using it keeps dark but solid parts of a menu
        // from turning see-through.
        if (params.y > 1.5) a = max(a, saturate(texel.a));
    }
    if (cursor.x >= 0.0)
    {
        float2 d = (i.uv - cursor.xy) * float2(cursor.z, 1.0);
        float r = length(d);
        if (r < cursor.w)
        {
            rgb = r < cursor.w * 0.6 ? float3(1.0, 1.0, 1.0) : float3(0.0, 0.0, 0.0);
            a = 1.0;
        }
    }
    if (cursor2.x >= 0.0)
    {
        float2 d = (i.uv - cursor2.xy) * float2(cursor2.z, 1.0);
        float r = length(d);
        if (r < cursor2.w)
        {
            rgb = r < cursor2.w * 0.6 ? float3(1.0, 0.55, 0.1) : float3(0.0, 0.0, 0.0);
            a = 1.0;
        }
    }
    // No cursor: cursor.y dims the picture (0 as it is .. 1 black), for the test room being built.
    if (cursor.x < 0.0 && cursor.y > 0.0) rgb *= 1.0 - saturate(cursor.y);
    if (params.x > 0.5)
    {
        rgb = SrgbToLinear(rgb);
    }
    return float4(rgb, a);
}
)";

        struct BlitConstants
        {
            float uv_rect[4];
            float params[4];
            float cursor[4];
            float view[3][4]; // see the shader: zero = a plain copy of uv_rect
            float eye_tan[4];
            float cursor2[4]; // see the shader (zero radius = none)
            float hud[4];     // see the shader: x 1 = the flat HUD picture laid over an eye, y/w its edges' tangents, z 1 = its alpha is coverage
            float cut[4];     // see the shader: a source rectangle drawn as nothing (zero = none)
            float hud2[4];    // see the shader: x the game's blackout 0..1, y its most darkness, z/w the tangents where it starts / is full
        };

        DXGI_FORMAT sampling_format(DXGI_FORMAT f, bool& is_float)
        {
            is_float = false;
            switch (f)
            {
            case DXGI_FORMAT_R8G8B8A8_TYPELESS:
            case DXGI_FORMAT_R8G8B8A8_UNORM:
            case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
                return DXGI_FORMAT_R8G8B8A8_UNORM;
            case DXGI_FORMAT_B8G8R8A8_TYPELESS:
            case DXGI_FORMAT_B8G8R8A8_UNORM:
            case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
                return DXGI_FORMAT_B8G8R8A8_UNORM;
            case DXGI_FORMAT_B8G8R8X8_TYPELESS:
            case DXGI_FORMAT_B8G8R8X8_UNORM:
            case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
                return DXGI_FORMAT_B8G8R8X8_UNORM;
            case DXGI_FORMAT_R10G10B10A2_TYPELESS:
            case DXGI_FORMAT_R10G10B10A2_UNORM:
                return DXGI_FORMAT_R10G10B10A2_UNORM;
            case DXGI_FORMAT_R16G16B16A16_TYPELESS:
            case DXGI_FORMAT_R16G16B16A16_FLOAT:
                is_float = true;
                return DXGI_FORMAT_R16G16B16A16_FLOAT;
            case DXGI_FORMAT_R11G11B10_FLOAT:
                is_float = true;
                return f;
            default:
                return f;
            }
        }

        bool is_srgb_format(DXGI_FORMAT f)
        {
            return f == DXGI_FORMAT_R8G8B8A8_UNORM_SRGB || f == DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
        }

        template <typename Fn>
        Fn module_function(const wchar_t* module_name, const char* function_name)
        {
            HMODULE module = GetModuleHandleW(module_name);
            if (!module) module = LoadLibraryW(module_name);
            if (!module) return nullptr;
            return reinterpret_cast<Fn>(reinterpret_cast<void*>(GetProcAddress(module, function_name)));
        }

        using D3DCompileFn = HRESULT(WINAPI*)(LPCVOID, SIZE_T, LPCSTR, const void*, void*, LPCSTR, LPCSTR, UINT, UINT, ID3DBlob**, ID3DBlob**);
        using SerializeRootSignatureFn = HRESULT(WINAPI*)(const D3D12_ROOT_SIGNATURE_DESC*, D3D_ROOT_SIGNATURE_VERSION, ID3DBlob**, ID3DBlob**);

        // The blit shader bound to one output format; `blend` lays the source over what is there.
        Com<ID3D12PipelineState> make_pipeline(DXGI_FORMAT target_format, bool blend)
        {
            Com<ID3D12PipelineState> pipeline;
            D3D12_GRAPHICS_PIPELINE_STATE_DESC pd{};
            pd.pRootSignature = g.root_signature.get();
            pd.VS = {g.vs_blob->GetBufferPointer(), g.vs_blob->GetBufferSize()};
            pd.PS = {g.ps_blob->GetBufferPointer(), g.ps_blob->GetBufferSize()};
            D3D12_RENDER_TARGET_BLEND_DESC& rt = pd.BlendState.RenderTarget[0];
            rt.RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL;
            if (blend)
            {
                rt.BlendEnable = TRUE;
                rt.SrcBlend = D3D12_BLEND_ONE; // the shader's output is premultiplied
                rt.DestBlend = D3D12_BLEND_INV_SRC_ALPHA;
                rt.BlendOp = D3D12_BLEND_OP_ADD;
                rt.SrcBlendAlpha = D3D12_BLEND_ONE;
                rt.DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA;
                rt.BlendOpAlpha = D3D12_BLEND_OP_ADD;
            }
            pd.SampleMask = 0xFFFFFFFFu;
            pd.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
            pd.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
            pd.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
            pd.NumRenderTargets = 1;
            pd.RTVFormats[0] = target_format;
            pd.SampleDesc.Count = 1;
            HRESULT hr = g.device->CreateGraphicsPipelineState(&pd, IID_PPV_ARGS(pipeline.put()));
            if (FAILED(hr)) HSVR_LOG("D3D: CreateGraphicsPipelineState (format %d) failed 0x%08X", (int)target_format, (unsigned)hr);
            return pipeline;
        }

        bool create_blit_pipeline()
        {
            auto compile = module_function<D3DCompileFn>(L"d3dcompiler_47.dll", "D3DCompile");
            auto serialize = module_function<SerializeRootSignatureFn>(L"d3d12.dll", "D3D12SerializeRootSignature");
            if (!compile || !serialize)
            {
                HSVR_LOG("D3D: shader compiler or root signature serializer not available");
                return false;
            }
            Com<ID3DBlob> vs, ps, errors;
            HRESULT hr = compile(kShaderSource, strlen(kShaderSource), "hsvr_blit", nullptr, nullptr, "VSMain", "vs_5_0", 0, 0, vs.put(), errors.put());
            if (FAILED(hr))
            {
                HSVR_LOG("D3D: vertex shader failed to compile: %s", errors ? (const char*)errors->GetBufferPointer() : "?");
                return false;
            }
            hr = compile(kShaderSource, strlen(kShaderSource), "hsvr_blit", nullptr, nullptr, "PSMain", "ps_5_0", 0, 0, ps.put(), errors.put());
            if (FAILED(hr))
            {
                HSVR_LOG("D3D: pixel shader failed to compile: %s", errors ? (const char*)errors->GetBufferPointer() : "?");
                return false;
            }

            D3D12_DESCRIPTOR_RANGE range{};
            range.RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV;
            range.NumDescriptors = 1;
            range.BaseShaderRegister = 0;
            D3D12_ROOT_PARAMETER params[2]{};
            params[0].ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE;
            params[0].DescriptorTable.NumDescriptorRanges = 1;
            params[0].DescriptorTable.pDescriptorRanges = &range;
            params[0].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
            params[1].ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS;
            params[1].Constants.ShaderRegister = 0;
            params[1].Constants.Num32BitValues = sizeof(BlitConstants) / 4;
            params[1].ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
            D3D12_STATIC_SAMPLER_DESC sampler{};
            sampler.Filter = D3D12_FILTER_MIN_MAG_MIP_LINEAR;
            sampler.AddressU = sampler.AddressV = sampler.AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
            sampler.MaxLOD = D3D12_FLOAT32_MAX;
            sampler.ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;
            D3D12_ROOT_SIGNATURE_DESC rsd{};
            rsd.NumParameters = 2;
            rsd.pParameters = params;
            rsd.NumStaticSamplers = 1;
            rsd.pStaticSamplers = &sampler;
            Com<ID3DBlob> rs_blob;
            hr = serialize(&rsd, D3D_ROOT_SIGNATURE_VERSION_1, rs_blob.put(), errors.put());
            if (FAILED(hr))
            {
                HSVR_LOG("D3D: root signature serialize failed 0x%08X", (unsigned)hr);
                return false;
            }
            hr = g.device->CreateRootSignature(0, rs_blob->GetBufferPointer(), rs_blob->GetBufferSize(), IID_PPV_ARGS(g.root_signature.put()));
            if (FAILED(hr))
            {
                HSVR_LOG("D3D: CreateRootSignature failed 0x%08X", (unsigned)hr);
                return false;
            }

            g.vs_blob = vs;
            g.ps_blob = ps;
            g.pipeline = make_pipeline(g.xr_format, false);
            g.blend_pipeline = make_pipeline(g.xr_format, true);
            return (bool)g.pipeline;
        }

        // ---- the eyes' depth for SteamVR (xr_depth) -------------------------------------------
        // The engine draws its scene depth into the mod's own texture (vr_render_thread_depth_texture). At each
        // Present that texture is copied, eye by eye, into one OpenXR depth swapchain per eye by a full-screen
        // triangle that writes SV_Depth, and the depth goes with the eye pictures (XR_KHR_composition_layer_depth).
        // The engine's depth is at its render size (before upscaling to the eye size), so each eye reads its own
        // rectangle of it: the eye rectangle times the render share (resolution_fraction). Read only: after the
        // frame the engine leaves it readable by shaders (it keeps it as next frame's depth history), nothing writes it.
        constexpr const char* kDepthShaderSource = R"(
cbuffer Constants : register(b0) { float4 texelRect; };
Texture2D<float> depthTexture : register(t0);
struct VSOut { float4 pos : SV_Position; float2 uv : TEXCOORD0; };
float PSDepth(VSOut i) : SV_Depth
{
    float2 p = texelRect.xy + i.uv * texelRect.zw;
    int2 last = int2(texelRect.xy + texelRect.zw) - 1;
    int2 at = clamp(int2(p), int2(texelRect.xy), last);
    return depthTexture.Load(int3(at, 0));
}
)";

        bool create_depth_pipeline()
        {
            auto compile = module_function<D3DCompileFn>(L"d3dcompiler_47.dll", "D3DCompile");
            if (!compile || !g.vs_blob) return false;
            Com<ID3DBlob> ps, errors;
            HRESULT hr = compile(kDepthShaderSource, strlen(kDepthShaderSource), "hsvr_depth", nullptr, nullptr, "PSDepth", "ps_5_0", 0, 0, ps.put(), errors.put());
            if (FAILED(hr))
            {
                HSVR_LOG("D3D: depth shader failed to compile: %s", errors ? (const char*)errors->GetBufferPointer() : "?");
                return false;
            }
            D3D12_GRAPHICS_PIPELINE_STATE_DESC pd{};
            pd.pRootSignature = g.root_signature.get();
            pd.VS = {g.vs_blob->GetBufferPointer(), g.vs_blob->GetBufferSize()};
            pd.PS = {ps->GetBufferPointer(), ps->GetBufferSize()};
            pd.SampleMask = 0xFFFFFFFFu;
            pd.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID;
            pd.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;
            pd.RasterizerState.DepthClipEnable = FALSE;
            pd.DepthStencilState.DepthEnable = TRUE;
            pd.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
            pd.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_ALWAYS;
            pd.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;
            pd.NumRenderTargets = 0;
            pd.DSVFormat = g.depth_format;
            pd.SampleDesc.Count = 1;
            hr = g.device->CreateGraphicsPipelineState(&pd, IID_PPV_ARGS(g.depth_pipeline.put()));
            if (FAILED(hr))
            {
                HSVR_LOG("D3D: depth pipeline (format %d) failed 0x%08X", (int)g.depth_format, (unsigned)hr);
                return false;
            }
            return true;
        }

        bool create_xr_depth_swapchain(XrSwap& swap, int width, int height, const char* label)
        {
            XrSwapchainCreateInfo info{XR_TYPE_SWAPCHAIN_CREATE_INFO};
            info.usageFlags = XR_SWAPCHAIN_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;
            info.format = g.depth_format;
            info.sampleCount = 1;
            info.width = (uint32_t)width;
            info.height = (uint32_t)height;
            info.faceCount = 1;
            info.arraySize = 1;
            info.mipCount = 1;
            XrResult r = xr.CreateSwapchain(g_session.load(), &info, &swap.handle);
            if (XR_FAILED(r))
            {
                HSVR_LOG("OpenXR: xrCreateSwapchain(%s %dx%d depth format %d) failed: %s", label, width, height, (int)g.depth_format, xr_result_name(r));
                return false;
            }
            uint32_t count = 0;
            xr.EnumerateSwapchainImages(swap.handle, 0, &count, nullptr);
            swap.images.assign(count, {XR_TYPE_SWAPCHAIN_IMAGE_D3D12_KHR});
            r = xr.EnumerateSwapchainImages(swap.handle, count, &count, reinterpret_cast<XrSwapchainImageBaseHeader*>(swap.images.data()));
            if (XR_FAILED(r) || count == 0)
            {
                HSVR_LOG("OpenXR: xrEnumerateSwapchainImages(%s) failed: %s", label, xr_result_name(r));
                return false;
            }
            D3D12_DESCRIPTOR_HEAP_DESC hd{};
            hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
            hd.NumDescriptors = count;
            if (FAILED(g.device->CreateDescriptorHeap(&hd, IID_PPV_ARGS(swap.dsv_heap.put())))) return false;
            for (uint32_t i = 0; i < count; ++i)
            {
                D3D12_DEPTH_STENCIL_VIEW_DESC dsv{};
                dsv.Format = g.depth_format;
                dsv.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
                D3D12_CPU_DESCRIPTOR_HANDLE h = swap.dsv_heap->GetCPUDescriptorHandleForHeapStart();
                h.ptr += (SIZE_T)i * g.dsv_size;
                g.device->CreateDepthStencilView(swap.images[i].texture, &dsv, h);
            }
            swap.width = width;
            swap.height = height;
            HSVR_LOG("OpenXR: swapchain %s %dx%d depth format %d, %u images", label, width, height, (int)g.depth_format, count);
            return true;
        }

        // Picks a depth format SteamVR offers and makes the two depth swapchains and the copy pipeline.
        // False leaves VR as it was: pictures without depth.
        bool create_eye_depth(const std::vector<int64_t>& formats, int width, int height)
        {
            for (DXGI_FORMAT wanted : {DXGI_FORMAT_D32_FLOAT, DXGI_FORMAT_D24_UNORM_S8_UINT, DXGI_FORMAT_D32_FLOAT_S8X24_UINT, DXGI_FORMAT_D16_UNORM})
            {
                if (std::find(formats.begin(), formats.end(), (int64_t)wanted) != formats.end())
                {
                    g.depth_format = wanted;
                    break;
                }
            }
            if (g.depth_format == DXGI_FORMAT_UNKNOWN)
            {
                HSVR_LOG("OpenXR: the runtime offers no depth swapchain format; the headset gets pictures without depth");
                return false;
            }
            g.dsv_size = g.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_DSV);
            if (!create_depth_pipeline()) return false;
            if (!create_xr_depth_swapchain(g.eye_depth[0], width, height, "left eye depth")) return false;
            if (!create_xr_depth_swapchain(g.eye_depth[1], width, height, "right eye depth")) return false;
            return true;
        }

        // Motion vector images for frame synthesis: 16-bit float RGBA, cleared each frame (no motion sent yet).
        bool create_eye_motion(const std::vector<int64_t>& formats)
        {
            if (g_mv_width == 0 || g_mv_height == 0) return false;
            if (std::find(formats.begin(), formats.end(), (int64_t)DXGI_FORMAT_R16G16B16A16_FLOAT) == formats.end())
            {
                HSVR_LOG("OpenXR: no 16-bit float swapchain format for frame synthesis motion vectors");
                return false;
            }
            g.motion_format = DXGI_FORMAT_R16G16B16A16_FLOAT;
            for (int e = 0; e < 2; ++e)
            {
                XrSwap& swap = g.eye_motion[e];
                XrSwapchainCreateInfo info{XR_TYPE_SWAPCHAIN_CREATE_INFO};
                info.usageFlags = XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT;
                info.format = g.motion_format;
                info.sampleCount = 1;
                info.width = g_mv_width;
                info.height = g_mv_height;
                info.faceCount = 1;
                info.arraySize = 1;
                info.mipCount = 1;
                XrResult r = xr.CreateSwapchain(g_session.load(), &info, &swap.handle);
                if (XR_FAILED(r))
                {
                    HSVR_LOG("OpenXR: motion vector swapchain %ux%u failed: %s", g_mv_width, g_mv_height, xr_result_name(r));
                    return false;
                }
                uint32_t count = 0;
                xr.EnumerateSwapchainImages(swap.handle, 0, &count, nullptr);
                swap.images.assign(count, {XR_TYPE_SWAPCHAIN_IMAGE_D3D12_KHR});
                r = xr.EnumerateSwapchainImages(swap.handle, count, &count, reinterpret_cast<XrSwapchainImageBaseHeader*>(swap.images.data()));
                if (XR_FAILED(r) || count == 0) return false;
                D3D12_DESCRIPTOR_HEAP_DESC hd{};
                hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
                hd.NumDescriptors = count;
                if (FAILED(g.device->CreateDescriptorHeap(&hd, IID_PPV_ARGS(swap.rtv_heap.put())))) return false;
                for (uint32_t i = 0; i < count; ++i)
                {
                    D3D12_RENDER_TARGET_VIEW_DESC rtv{};
                    rtv.Format = g.motion_format;
                    rtv.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;
                    D3D12_CPU_DESCRIPTOR_HANDLE h = swap.rtv_heap->GetCPUDescriptorHandleForHeapStart();
                    h.ptr += (SIZE_T)i * g.rtv_size;
                    g.device->CreateRenderTargetView(swap.images[i].texture, &rtv, h);
                }
                swap.width = (int)g_mv_width;
                swap.height = (int)g_mv_height;
            }
            HSVR_LOG("OpenXR: frame synthesis on: motion vector swapchains %ux%u (no object motion sent yet)", g_mv_width, g_mv_height);
            return true;
        }

        // Acquires the next motion vector image and clears it to no motion.
        bool motion_to_swapchain(XrSwap& swap)
        {
            uint32_t index = 0;
            XrSwapchainImageAcquireInfo ai{XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO};
            if (XR_FAILED(xr.AcquireSwapchainImage(swap.handle, &ai, &index))) return false;
            XrSwapchainImageWaitInfo wi{XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO};
            wi.timeout = 100000000;
            if (xr.WaitSwapchainImage(swap.handle, &wi) != XR_SUCCESS)
            {
                XrSwapchainImageReleaseInfo ri{XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO};
                xr.ReleaseSwapchainImage(swap.handle, &ri);
                return false;
            }
            D3D12_CPU_DESCRIPTOR_HANDLE rtv = swap.rtv_heap->GetCPUDescriptorHandleForHeapStart();
            rtv.ptr += (SIZE_T)index * g.rtv_size;
            const float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            g.cmd->ClearRenderTargetView(rtv, zero, 0, nullptr);
            return true;
        }

        // Acquires the next image of a depth swapchain and fills it from `source` (the engine's depth),
        // reading the texel rectangle `texel_rect` (x, y, width, height).
        bool depth_to_swapchain(XrSwap& swap, D3D12_GPU_DESCRIPTOR_HANDLE source, const float texel_rect[4])
        {
            uint32_t index = 0;
            XrSwapchainImageAcquireInfo ai{XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO};
            XrResult r = xr.AcquireSwapchainImage(swap.handle, &ai, &index);
            if (XR_FAILED(r))
            {
                HSVR_LOG_EVERY(5.0, "xrAcquireSwapchainImage (depth) failed: %s", xr_result_name(r));
                return false;
            }
            XrSwapchainImageWaitInfo wi{XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO};
            wi.timeout = 100000000; // 100 ms
            r = xr.WaitSwapchainImage(swap.handle, &wi);
            if (r != XR_SUCCESS)
            {
                HSVR_LOG_EVERY(5.0, "xrWaitSwapchainImage (depth): %s", xr_result_name(r));
                XrSwapchainImageReleaseInfo ri{XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO};
                xr.ReleaseSwapchainImage(swap.handle, &ri);
                return false;
            }
            // OpenXR hands Direct3D 12 depth images over ready for depth writes and takes them back the same way.
            D3D12_CPU_DESCRIPTOR_HANDLE dsv = swap.dsv_heap->GetCPUDescriptorHandleForHeapStart();
            dsv.ptr += (SIZE_T)index * g.dsv_size;
            D3D12_VIEWPORT vp{0.0f, 0.0f, (float)swap.width, (float)swap.height, 0.0f, 1.0f};
            D3D12_RECT scissor{0, 0, swap.width, swap.height};
            g.cmd->OMSetRenderTargets(0, nullptr, FALSE, &dsv);
            g.cmd->RSSetViewports(1, &vp);
            g.cmd->RSSetScissorRects(1, &scissor);
            g.cmd->SetGraphicsRootDescriptorTable(0, source);
            g.cmd->SetGraphicsRoot32BitConstants(1, 4, texel_rect, 0);
            g.cmd->DrawInstanced(3, 1, 0, 0);
            return true;
        }

        bool create_xr_swapchain(XrSwap& swap, int width, int height, const char* label)
        {
            XrSession session = g_session.load();
            XrSwapchainCreateInfo info{XR_TYPE_SWAPCHAIN_CREATE_INFO};
            info.usageFlags = XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT | XR_SWAPCHAIN_USAGE_SAMPLED_BIT;
            info.format = g.xr_format;
            info.sampleCount = 1;
            info.width = (uint32_t)width;
            info.height = (uint32_t)height;
            info.faceCount = 1;
            info.arraySize = 1;
            info.mipCount = 1;
            XrResult r = xr.CreateSwapchain(session, &info, &swap.handle);
            if (XR_FAILED(r))
            {
                HSVR_LOG("OpenXR: xrCreateSwapchain(%s %dx%d) failed: %s", label, width, height, xr_result_name(r));
                return false;
            }
            uint32_t count = 0;
            xr.EnumerateSwapchainImages(swap.handle, 0, &count, nullptr);
            swap.images.assign(count, {XR_TYPE_SWAPCHAIN_IMAGE_D3D12_KHR});
            r = xr.EnumerateSwapchainImages(swap.handle, count, &count, reinterpret_cast<XrSwapchainImageBaseHeader*>(swap.images.data()));
            if (XR_FAILED(r) || count == 0)
            {
                HSVR_LOG("OpenXR: xrEnumerateSwapchainImages(%s) failed: %s", label, xr_result_name(r));
                return false;
            }
            D3D12_DESCRIPTOR_HEAP_DESC hd{};
            hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
            hd.NumDescriptors = count;
            if (FAILED(g.device->CreateDescriptorHeap(&hd, IID_PPV_ARGS(swap.rtv_heap.put())))) return false;
            for (uint32_t i = 0; i < count; ++i)
            {
                D3D12_RENDER_TARGET_VIEW_DESC rtv{};
                rtv.Format = g.xr_format;
                rtv.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;
                D3D12_CPU_DESCRIPTOR_HANDLE h = swap.rtv_heap->GetCPUDescriptorHandleForHeapStart();
                h.ptr += (SIZE_T)i * g.rtv_size;
                g.device->CreateRenderTargetView(swap.images[i].texture, &rtv, h);
            }
            swap.width = width;
            swap.height = height;
            HSVR_LOG("OpenXR: swapchain %s %dx%d, %u images", label, width, height, count);
            return true;
        }

        void idle_pump_thread();
        bool create_tuner_texture();

        // First Present from the game: find its D3D12 queue and create the OpenXR session on it.
        // ---- stand-in window pictures ----------------------------------------------------------
        // Half Sword has AMD's frame generation built in, and that add-on gives the game its own
        // "stand-in" pictures to draw on in place of the window's buffers; at each Present it
        // copies the finished stand-in into the real window buffer. The game's menu pass never
        // clears what it draws on, so wiping the real buffer (below) is not enough: old menus and
        // old mouse pointers stay on the stand-ins wherever nothing new covers them. The stand-ins
        // cannot be asked for, so they are recognised by that copy: any whole-picture copy into a
        // window buffer names its source as a stand-in. They are used in turn, so once the order
        // is known the one that comes next is wiped as well.
        struct StandIn
        {
            Com<ID3D12Resource> resource;
            uint64_t last_seen = 0;
        };
        std::mutex g_standin_mutex;
        std::vector<StandIn> g_standins;              // in the order first seen, which is the order of use
        bool g_standin_cycle_known = false;           // a source has come round again
        ID3D12Resource* g_standin_latest = nullptr;   // source of the newest copy (identity only)
        uint64_t g_standin_copies = 0, g_standin_wipes = 0, g_standin_restarts = 0;
        std::atomic<ID3D12Resource*> g_window_buffers[8]; // the real window buffers (identity only)
        std::atomic<bool> g_standin_watch{false};

        using CopyResourceFn = void(STDMETHODCALLTYPE*)(ID3D12GraphicsCommandList*, ID3D12Resource*, ID3D12Resource*);
        using CopyTextureRegionFn = void(STDMETHODCALLTYPE*)(ID3D12GraphicsCommandList*, const D3D12_TEXTURE_COPY_LOCATION*, UINT, UINT, UINT,
                                                              const D3D12_TEXTURE_COPY_LOCATION*, const D3D12_BOX*);
        CopyResourceFn g_original_copy_resource = nullptr;
        CopyTextureRegionFn g_original_copy_region = nullptr;

        // True when this is a copy from another picture into one of the window's buffers.
        bool note_copy_into_window(ID3D12Resource* dst, ID3D12Resource* src)
        {
            if (!dst || !src || dst == src || !g_standin_watch.load(std::memory_order_relaxed)) return false;
            bool into_window = false, from_window = false;
            for (auto& buffer : g_window_buffers)
            {
                ID3D12Resource* b = buffer.load(std::memory_order_relaxed);
                into_window = into_window || b == dst;
                from_window = from_window || b == src;
            }
            if (!into_window || from_window) return false;
            std::lock_guard<std::mutex> lock(g_standin_mutex);
            uint64_t now = g_presents_done.load();
            ++g_standin_copies;
            for (StandIn& one : g_standins)
            {
                if (one.resource.get() != src) continue;
                one.last_seen = now;
                g_standin_cycle_known = true;
                g_standin_latest = src;
                return true;
            }
            // A new source. Only a picture of the window's own size counts.
            D3D12_RESOURCE_DESC a = dst->GetDesc(), b = src->GetDesc();
            if (b.Dimension != D3D12_RESOURCE_DIMENSION_TEXTURE2D || a.Width != b.Width || a.Height != b.Height) return true;
            // One that turns up after the round was complete means the window was rebuilt: start again.
            if (g_standin_cycle_known || g_standins.size() >= 8)
            {
                g_standins.clear();
                g_standin_cycle_known = false;
                ++g_standin_restarts;
            }
            StandIn one;
            one.resource.assign(src);
            one.last_seen = now;
            g_standins.push_back(std::move(one));
            g_standin_latest = src;
            return true;
        }

        void STDMETHODCALLTYPE hooked_copy_resource(ID3D12GraphicsCommandList* self, ID3D12Resource* dst, ID3D12Resource* src)
        {
            if (note_copy_into_window(dst, src)) note_window_copy_list(self);
            g_original_copy_resource(self, dst, src);
        }

        void STDMETHODCALLTYPE hooked_copy_region(ID3D12GraphicsCommandList* self, const D3D12_TEXTURE_COPY_LOCATION* dst, UINT x, UINT y, UINT z,
                                                  const D3D12_TEXTURE_COPY_LOCATION* src, const D3D12_BOX* box)
        {
            if (dst && src && x == 0 && y == 0 && dst->Type == D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX && src->Type == D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX)
            {
                if (note_copy_into_window(dst->pResource, src->pResource)) note_window_copy_list(self);
            }
            g_original_copy_region(self, dst, x, y, z, src, box);
        }

        // The stand-in the game draws on next, if the round is known; also forgets stand-ins that
        // are no longer used (the window was rebuilt), so that they can be freed.
        Com<ID3D12Resource> next_standin()
        {
            Com<ID3D12Resource> next;
            std::lock_guard<std::mutex> lock(g_standin_mutex);
            uint64_t now = g_presents_done.load();
            for (size_t i = 0; i < g_standins.size();)
            {
                if (g_standins[i].last_seen + 64 < now)
                {
                    g_standins.erase(g_standins.begin() + (std::ptrdiff_t)i);
                    g_standin_cycle_known = false;
                }
                else ++i;
            }
            ID3D12Resource* latest = g_standin_latest;
            g_standin_latest = nullptr; // one wipe per copy
            if (!latest || !g_standin_cycle_known || g_standins.size() < 2) return next;
            for (size_t i = 0; i < g_standins.size(); ++i)
            {
                if (g_standins[i].resource.get() != latest) continue;
                next.assign(g_standins[(i + 1) % g_standins.size()].resource.get());
                break;
            }
            return next;
        }

        template <typename Fn>
        bool patch_vtable_slot(void** vtable, int index, void* replacement, Fn& original);

        bool init_graphics(IDXGISwapChain* swapchain)
        {
            Com<ID3D12Device> device;
            if (FAILED(swapchain->GetDevice(IID_PPV_ARGS(device.put()))) || !device)
            {
                HSVR_LOG_EVERY(10.0, "Present on a swap chain that is not Direct3D 12; ignoring it");
                return false;
            }
            if (!g_original_execute)
            {
                HSVR_LOG_EVERY(10.0, "D3D: cannot watch the game's command queues, so VR cannot start");
                return false;
            }
            Com<ID3D12CommandQueue> queue = find_game_queue(swapchain, device.get());
            if (!queue)
            {
                HSVR_LOG_EVERY(10.0, "D3D: waiting to see the game's graphics queue");
                return false;
            }
            g.device = device;
            g.queue = queue;
            g.game_swapchain = swapchain;
            DXGI_SWAP_CHAIN_DESC sd{};
            swapchain->GetDesc(&sd);
            HSVR_LOG("D3D: game swap chain %ux%u format %d, buffers %u, window %p",
                     sd.BufferDesc.Width, sd.BufferDesc.Height, (int)sd.BufferDesc.Format, sd.BufferCount, (void*)sd.OutputWindow);

            XrGraphicsRequirementsD3D12KHR reqs{XR_TYPE_GRAPHICS_REQUIREMENTS_D3D12_KHR};
            XrResult r = xr.GetD3D12GraphicsRequirementsKHR(g_instance, g_system, &reqs);
            if (XR_FAILED(r))
            {
                HSVR_LOG("OpenXR: xrGetD3D12GraphicsRequirementsKHR failed: %s", xr_result_name(r));
                return false;
            }
            LUID device_luid = g.device->GetAdapterLuid();
            if (memcmp(&device_luid, &reqs.adapterLuid, sizeof(LUID)) != 0)
            {
                HSVR_LOG("OpenXR: WARNING the game renders on a different GPU than the headset is attached to");
            }

            XrGraphicsBindingD3D12KHR binding{XR_TYPE_GRAPHICS_BINDING_D3D12_KHR};
            binding.device = g.device.get();
            binding.queue = g.queue.get();
            XrSessionCreateInfo sci{XR_TYPE_SESSION_CREATE_INFO};
            sci.next = &binding;
            sci.systemId = g_system;
            XrSession session = XR_NULL_HANDLE;
            r = xr.CreateSession(g_instance, &sci, &session);
            if (XR_FAILED(r))
            {
                HSVR_LOG("OpenXR: xrCreateSession failed: %s", xr_result_name(r));
                return false;
            }
            g_session.store(session);

            XrReferenceSpaceCreateInfo rsci{XR_TYPE_REFERENCE_SPACE_CREATE_INFO};
            rsci.poseInReferenceSpace.orientation.w = 1.0f;
            rsci.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_LOCAL;
            XrSpace local = XR_NULL_HANDLE;
            r = xr.CreateReferenceSpace(session, &rsci, &local);
            if (XR_FAILED(r))
            {
                HSVR_LOG("OpenXR: xrCreateReferenceSpace failed: %s", xr_result_name(r));
                return false;
            }
            g_local_space.store(local);
            controllers_attach(xr, session);

            uint32_t format_count = 0;
            xr.EnumerateSwapchainFormats(session, 0, &format_count, nullptr);
            std::vector<int64_t> formats(format_count);
            xr.EnumerateSwapchainFormats(session, format_count, &format_count, formats.data());
            for (DXGI_FORMAT wanted : {DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, DXGI_FORMAT_B8G8R8A8_UNORM_SRGB, DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_B8G8R8A8_UNORM})
            {
                if (std::find(formats.begin(), formats.end(), (int64_t)wanted) != formats.end())
                {
                    g.xr_format = wanted;
                    break;
                }
            }
            if (g.xr_format == DXGI_FORMAT_UNKNOWN)
            {
                HSVR_LOG("OpenXR: no usable 8-bit swapchain format");
                return false;
            }
            HSVR_LOG("OpenXR: session created, swapchain format %d", (int)g.xr_format);

            g.rtv_size = g.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
            g.srv_size = g.device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
            for (auto& fr : g.ring)
            {
                if (FAILED(g.device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(fr.allocator.put())))) return false;
            }
            if (FAILED(g.device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, g.ring[0].allocator.get(), nullptr, IID_PPV_ARGS(g.cmd.put())))) return false;
            g.cmd->Close();
            if (config().wipe_standins && !g_original_copy_resource)
            {
                // Watch picture copies, to recognise stand-in window pictures (see note_copy_into_window).
                void** list_vtable = *reinterpret_cast<void***>(g.cmd.get());
                HMODULE module = nullptr;
                wchar_t path[MAX_PATH] = L"?";
                if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)list_vtable[17], &module) && module)
                {
                    GetModuleFileNameW(module, path, MAX_PATH);
                }
                const wchar_t* name = wcsrchr(path, L'\\');
                name = name ? name + 1 : path;
                bool whole = patch_vtable_slot(list_vtable, 17, reinterpret_cast<void*>(&hooked_copy_resource), g_original_copy_resource);
                bool region = patch_vtable_slot(list_vtable, 16, reinterpret_cast<void*>(&hooked_copy_region), g_original_copy_region);
                g_standin_watch.store(whole || region);
                HSVR_LOG("Hook: picture copies %s (command list functions are in %ls)", whole && region ? "watched" : "could not be watched", name);
            }
            if (FAILED(g.device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(g.fence.put())))) return false;
            if (!g_wcopy_fence && FAILED(g.device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(g_wcopy_fence.put())))) return false;
            g_mod_fence.store(g.fence.get());
            g_mod_queue.store(g.queue.get());
            g.fence_event = CreateEventW(nullptr, FALSE, FALSE, nullptr);
            D3D12_DESCRIPTOR_HEAP_DESC hd{};
            hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
            hd.NumDescriptors = kRing * kSrvPerFrame;
            hd.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
            if (FAILED(g.device->CreateDescriptorHeap(&hd, IID_PPV_ARGS(g.srv_heap.put())))) return false;
            if (!create_blit_pipeline()) return false;

            int w = shared().eye_width.load(), h = shared().eye_height.load();
            if (!create_xr_swapchain(g.eye[0], w, h, "left eye")) return false;
            if (!create_xr_swapchain(g.eye[1], w, h, "right eye")) return false;
            if (config().xr_depth && g_xr_depth_extension)
            {
                g.depth_ok = create_eye_depth(formats, w, h); // without it VR goes on, pictures only
                if (g.depth_ok && g_xr_synthesis_extension) g.synthesis_ok = create_eye_motion(formats);
                g_depth_device.store(g.depth_ok ? g.device.get() : nullptr);
            }
            else if (config().xr_depth)
            {
                HSVR_LOG("OpenXR: the runtime does not take depth with the eye pictures (no XR_KHR_composition_layer_depth)");
            }
            if (!create_xr_swapchain(g.ui, 1920, 1080, "menu panel")) return false;
            {
                int ws = (std::max)(128, (std::min)(2048, config().wheel_pixels));
                g.wheel_ok = create_xr_swapchain(g.wheel, ws, ws, "weapon wheel"); // without it VR goes on, no wheel
            }
            g.tuner_ok = create_xr_swapchain(g.tuner, kTunerWidth, kTunerHeight, "tuning editor") && create_tuner_texture();
            g.ready = true;
            std::thread(idle_pump_thread).detach();
            return true;
        }

        // ---- keeping the session alive while the headset is not showing the game -------------
        // While the headset is asleep or showing something else, SteamVR may hand out frames very
        // slowly. Waiting for them inside the game's Present would drag the whole game down to that
        // pace, so in that state a helper thread runs the (empty) frame loop instead and the game
        // runs free. The presenting thread takes the loop back once the headset shows the game.
        std::atomic<bool> g_pump_allowed{false};
        std::atomic<bool> g_pump_in_frame{false};

        // First successful view query: remember the pose and let the engine side start.
        void probe_first_view(XrTime time)
        {
            if (shared().xr_ready.load()) return;
            FramePose probe;
            if (!locate_views(time, probe)) return;
            {
                std::lock_guard<std::mutex> lock(g_pipe.mutex);
                g_pipe.last_latched = probe;
            }
            HSVR_LOG("OpenXR: first view. FOV left eye %.1f/%.1f/%.1f/%.1f deg, right eye %.1f/%.1f/%.1f/%.1f deg (left/right/up/down), period %.2f ms",
                     probe.eye[0].angle_left * kRadToDeg, probe.eye[0].angle_right * kRadToDeg, probe.eye[0].angle_up * kRadToDeg, probe.eye[0].angle_down * kRadToDeg,
                     probe.eye[1].angle_left * kRadToDeg, probe.eye[1].angle_right * kRadToDeg, probe.eye[1].angle_up * kRadToDeg, probe.eye[1].angle_down * kRadToDeg,
                     (double)g_frame_period.load() / 1e6);
            shared().xr_ready.store(true);
        }

        void idle_pump_thread()
        {
            for (;;)
            {
                if (!g_pump_allowed.load())
                {
                    Sleep(5);
                    continue;
                }
                g_pump_in_frame.store(true);
                bool ok = false;
                if (g_pump_allowed.load() && pace_ensure_begun(2))
                {
                    PaceRecord rec;
                    if (pace_begun(rec)) probe_first_view(rec.time);
                    XrFrameEndInfo fei{XR_TYPE_FRAME_END_INFO};
                    fei.environmentBlendMode = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;
                    ok = XR_SUCCEEDED(pace_end(fei));
                }
                g_pump_in_frame.store(false);
                if (!ok && g_pump_allowed.load()) Sleep(50);
            }
        }

        void stop_idle_pump_and_wait()
        {
            g_pump_allowed.store(false);
            for (int i = 0; i < 200 && g_pump_in_frame.load(); ++i) Sleep(5);
        }

        void poll_events()
        {
            XrEventDataBuffer ev{XR_TYPE_EVENT_DATA_BUFFER};
            while (xr.PollEvent(g_instance, &ev) == XR_SUCCESS)
            {
                if (ev.type == XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED)
                {
                    auto* changed = reinterpret_cast<XrEventDataSessionStateChanged*>(&ev);
                    HSVR_LOG("OpenXR: session state -> %d", (int)changed->state);
                    g.session_state = changed->state;
                    if (changed->state == XR_SESSION_STATE_READY)
                    {
                        XrSessionBeginInfo bi{XR_TYPE_SESSION_BEGIN_INFO};
                        bi.primaryViewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
                        XrResult r = xr.BeginSession(g_session.load(), &bi);
                        if (XR_SUCCEEDED(r))
                        {
                            g.session_running = true;
                            shared().xr_running.store(true);
                            shared().recenter_requested.store(true);
                        }
                        else
                        {
                            HSVR_LOG("OpenXR: xrBeginSession failed: %s", xr_result_name(r));
                        }
                    }
                    else if (changed->state == XR_SESSION_STATE_STOPPING)
                    {
                        stop_idle_pump_and_wait();
                        pace_reset();
                        xr.EndSession(g_session.load());
                        g.session_running = false;
                        shared().xr_running.store(false);
                    }
                    else if (changed->state == XR_SESSION_STATE_EXITING || changed->state == XR_SESSION_STATE_LOSS_PENDING)
                    {
                        g.session_running = false;
                        g.session_lost = true;
                        pace_reset();
                        shared().xr_running.store(false);
                    }
                }
                else if (ev.type == XR_TYPE_EVENT_DATA_INTERACTION_PROFILE_CHANGED)
                {
                    controllers_profile_changed(xr, g_instance, g_session.load());
                }
                else if (ev.type == XR_TYPE_EVENT_DATA_INSTANCE_LOSS_PENDING)
                {
                    g.session_running = false;
                    g.session_lost = true;
                    shared().xr_running.store(false);
                }
                ev = {XR_TYPE_EVENT_DATA_BUFFER};
            }
        }

        void begin_commands()
        {
            g.ring_index = (g.ring_index + 1) % kRing;
            FrameResources& fr = g.ring[g.ring_index];
            if (g.fence->GetCompletedValue() < fr.fence_value)
            {
                g.fence->SetEventOnCompletion(fr.fence_value, g.fence_event);
                WaitForSingleObject(g.fence_event, 1000);
            }
            fr.allocator->Reset();
            g.cmd->Reset(fr.allocator.get(), nullptr);
        }

        void end_commands()
        {
            g.cmd->Close();
            // Read or wipe window pictures only after the add-on's last copy into them (see g_wcopy_fence).
            UINT64 copied = g_wcopy_value.load();
            if (g_wcopy_fence && copied > g_wcopy_waited)
            {
                g.queue->Wait(g_wcopy_fence.get(), copied);
                g_wcopy_waited = copied;
            }
            ID3D12CommandList* lists[] = {g.cmd.get()};
            g.queue->ExecuteCommandLists(1, lists);
            g.queue->Signal(g.fence.get(), ++g.fence_counter);
            g_mod_fence_submitted.store(g.fence_counter);
            g.ring[g.ring_index].fence_value = g.fence_counter;
        }

        void transition(ID3D12Resource* resource, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
        {
            if (before == after) return;
            D3D12_RESOURCE_BARRIER b{};
            b.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
            b.Transition.pResource = resource;
            b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
            b.Transition.StateBefore = before;
            b.Transition.StateAfter = after;
            g.cmd->ResourceBarrier(1, &b);
        }

        D3D12_GPU_DESCRIPTOR_HANDLE write_srv(int slot, ID3D12Resource* resource, DXGI_FORMAT format)
        {
            int index = g.ring_index * kSrvPerFrame + slot;
            D3D12_CPU_DESCRIPTOR_HANDLE cpu = g.srv_heap->GetCPUDescriptorHandleForHeapStart();
            cpu.ptr += (SIZE_T)index * g.srv_size;
            D3D12_SHADER_RESOURCE_VIEW_DESC desc{};
            desc.Format = format;
            desc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
            desc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
            desc.Texture2D.MipLevels = 1;
            g.device->CreateShaderResourceView(resource, &desc, cpu);
            D3D12_GPU_DESCRIPTOR_HANDLE gpu = g.srv_heap->GetGPUDescriptorHandleForHeapStart();
            gpu.ptr += (UINT64)index * g.srv_size;
            return gpu;
        }

        // Copies the engine's depth (its depth plane) into a CPU-readable buffer once, after `depth_frames` frames.
        void depth_probe_record(ID3D12Resource* depth)
        {
            if (g.depth_probe_state != 0 || g.depth_frames < 300) return;
            D3D12_RESOURCE_DESC desc = depth->GetDesc();
            UINT64 total = 0;
            g.device->GetCopyableFootprints(&desc, 0, 1, 0, &g.depth_probe_fp, nullptr, nullptr, &total);
            D3D12_HEAP_PROPERTIES heap{};
            heap.Type = D3D12_HEAP_TYPE_READBACK;
            D3D12_RESOURCE_DESC buf{};
            buf.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
            buf.Width = total;
            buf.Height = 1;
            buf.DepthOrArraySize = 1;
            buf.MipLevels = 1;
            buf.SampleDesc.Count = 1;
            buf.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
            g.depth_probe_state = 2; // one try only
            if (FAILED(g.device->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &buf, D3D12_RESOURCE_STATE_COPY_DEST, nullptr,
                                                         IID_PPV_ARGS(g.depth_probe.put()))))
                return;
            // The engine leaves its depth readable by shaders after the frame; copy, then put it back that way.
            const D3D12_RESOURCE_STATES readable = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
            transition(depth, readable, D3D12_RESOURCE_STATE_COPY_SOURCE);
            D3D12_TEXTURE_COPY_LOCATION dst{}, src{};
            dst.pResource = g.depth_probe.get();
            dst.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
            dst.PlacedFootprint = g.depth_probe_fp;
            src.pResource = depth;
            src.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            src.SubresourceIndex = 0;
            g.cmd->CopyTextureRegion(&dst, 0, 0, 0, &src, nullptr);
            transition(depth, D3D12_RESOURCE_STATE_COPY_SOURCE, readable);
            g.depth_probe_fence = g.fence_counter + 1; // the value end_commands signals for this list
            g.depth_probe_state = 1;
        }

        // Once the copy is done: where in the engine's depth something was drawn (runs of non-zero depth along
        // the middle row and down two columns) and the depth range, in the log.
        void depth_probe_read()
        {
            if (g.depth_probe_state != 1 || g.fence->GetCompletedValue() < g.depth_probe_fence) return;
            g.depth_probe_state = 2;
            const D3D12_SUBRESOURCE_FOOTPRINT& f = g.depth_probe_fp.Footprint;
            void* mapped = nullptr;
            D3D12_RANGE range{0, (SIZE_T)(g.depth_probe_fp.Offset + (UINT64)f.RowPitch * f.Height)};
            if (FAILED(g.depth_probe->Map(0, &range, &mapped)) || !mapped) return;
            const uint8_t* base = static_cast<const uint8_t*>(mapped) + g.depth_probe_fp.Offset;
            auto at = [&](UINT x, UINT y) {
                float v;
                memcpy(&v, base + (size_t)y * f.RowPitch + (size_t)x * 4, 4);
                return v;
            };
            auto runs = [&](bool along_row, UINT fixed, UINT count) {
                std::string out;
                int listed = 0;
                UINT start = 0;
                bool in = false;
                for (UINT i = 0; i <= count; ++i)
                {
                    bool drawn = i < count && (along_row ? at(i, fixed) : at(fixed, i)) > 0.0f;
                    if (drawn && !in) start = i;
                    if (!drawn && in && listed < 8)
                    {
                        char one[32];
                        snprintf(one, sizeof(one), " %u-%u", start, i);
                        out += one;
                        ++listed;
                    }
                    in = drawn;
                }
                return out.empty() ? std::string(" none") : out;
            };
            float lo = 1e30f, hi = -1e30f;
            uint64_t drawn = 0;
            for (UINT y = 0; y < f.Height; y += 4)
                for (UINT x = 0; x < f.Width; x += 4)
                {
                    float v = at(x, y);
                    if (v > 0.0f)
                    {
                        ++drawn;
                        lo = (std::min)(lo, v);
                        hi = (std::max)(hi, v);
                    }
                }
            std::string row = runs(true, f.Height / 2, f.Width);
            std::string col_l = runs(false, f.Width / 4, f.Height);
            std::string col_r = runs(false, f.Width * 3 / 4, f.Height);
            HSVR_LOG("Depth probe: engine depth %ux%u (format %d); drawn (non-far) in %.1f%% of it, depth %g..%g; middle row drawn at x%s; "
                     "column x=%u drawn at y%s; column x=%u drawn at y%s",
                     f.Width, f.Height, (int)f.Format, 100.0 * (double)drawn / (double)((f.Width / 4 + 1) * (f.Height / 4 + 1)), drawn ? lo : 0.0f, drawn ? hi : 0.0f,
                     row.c_str(), f.Width / 4, col_l.c_str(), f.Width * 3 / 4, col_r.c_str());
            D3D12_RANGE none{0, 0};
            g.depth_probe->Unmap(0, &none);
            g.depth_probe.reset();
        }

        // Acquires the next image of an OpenXR swapchain and draws `source` into it.
        bool blit_to_swapchain(XrSwap& swap, D3D12_GPU_DESCRIPTOR_HANDLE source, const BlitConstants& constants)
        {
            uint32_t index = 0;
            XrSwapchainImageAcquireInfo ai{XR_TYPE_SWAPCHAIN_IMAGE_ACQUIRE_INFO};
            XrResult r = xr.AcquireSwapchainImage(swap.handle, &ai, &index);
            if (XR_FAILED(r))
            {
                HSVR_LOG_EVERY(5.0, "xrAcquireSwapchainImage failed: %s", xr_result_name(r));
                return false;
            }
            XrSwapchainImageWaitInfo wi{XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO};
            wi.timeout = 100000000; // 100 ms
            r = xr.WaitSwapchainImage(swap.handle, &wi);
            if (r != XR_SUCCESS)
            {
                HSVR_LOG_EVERY(5.0, "xrWaitSwapchainImage: %s", xr_result_name(r));
                XrSwapchainImageReleaseInfo ri{XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO};
                xr.ReleaseSwapchainImage(swap.handle, &ri);
                return false;
            }
            D3D12_CPU_DESCRIPTOR_HANDLE rtv = swap.rtv_heap->GetCPUDescriptorHandleForHeapStart();
            rtv.ptr += (SIZE_T)index * g.rtv_size;
            D3D12_VIEWPORT vp{0.0f, 0.0f, (float)swap.width, (float)swap.height, 0.0f, 1.0f};
            D3D12_RECT scissor{0, 0, swap.width, swap.height};
            g.cmd->OMSetRenderTargets(1, &rtv, FALSE, nullptr);
            g.cmd->RSSetViewports(1, &vp);
            g.cmd->RSSetScissorRects(1, &scissor);
            g.cmd->SetGraphicsRootDescriptorTable(0, source);
            g.cmd->SetGraphicsRoot32BitConstants(1, sizeof(BlitConstants) / 4, &constants, 0);
            g.cmd->DrawInstanced(3, 1, 0, 0);
            return true;
        }

        void release_swapchain(XrSwap& swap)
        {
            XrSwapchainImageReleaseInfo ri{XR_TYPE_SWAPCHAIN_IMAGE_RELEASE_INFO};
            xr.ReleaseSwapchainImage(swap.handle, &ri);
        }

        bool current_back_buffer(IDXGISwapChain* swapchain, Com<ID3D12Resource>& back)
        {
            Com<IDXGISwapChain3> sc3;
            if (FAILED(swapchain->QueryInterface(IID_PPV_ARGS(sc3.put())))) return false;
            return SUCCEEDED(sc3->GetBuffer(sc3->GetCurrentBackBufferIndex(), IID_PPV_ARGS(back.put()))) && back;
        }

        // Makes sure we have a private texture matching the back buffer and copies the back buffer into it.
        bool copy_back_buffer(IDXGISwapChain* swapchain)
        {
            Com<ID3D12Resource> back;
            if (!current_back_buffer(swapchain, back)) return false;
            D3D12_RESOURCE_DESC desc = back->GetDesc();
            if (!g.ui_copy || g.ui_copy_width != desc.Width || g.ui_copy_height != desc.Height || g.ui_copy_format != desc.Format)
            {
                D3D12_HEAP_PROPERTIES heap{};
                heap.Type = D3D12_HEAP_TYPE_DEFAULT;
                D3D12_RESOURCE_DESC copy_desc = desc;
                copy_desc.Flags = D3D12_RESOURCE_FLAG_NONE;
                copy_desc.MipLevels = 1;
                copy_desc.Alignment = 0;
                g.ui_copy.reset();
                if (FAILED(g.device->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &copy_desc, D3D12_RESOURCE_STATE_COPY_DEST, nullptr, IID_PPV_ARGS(g.ui_copy.put()))))
                {
                    HSVR_LOG_EVERY(5.0, "D3D: could not create the back buffer copy texture");
                    return false;
                }
                g.ui_copy_width = (UINT)desc.Width;
                g.ui_copy_height = desc.Height;
                g.ui_copy_format = desc.Format;
                g.ui_copy_state = D3D12_RESOURCE_STATE_COPY_DEST;
                HSVR_LOG("D3D: back buffer copy %ux%u format %d", g.ui_copy_width, g.ui_copy_height, (int)desc.Format);
            }
            transition(g.ui_copy.get(), g.ui_copy_state, D3D12_RESOURCE_STATE_COPY_DEST);
            transition(back.get(), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_COPY_SOURCE);
            g.cmd->CopyResource(g.ui_copy.get(), back.get());
            transition(back.get(), D3D12_RESOURCE_STATE_COPY_SOURCE, D3D12_RESOURCE_STATE_PRESENT);
            transition(g.ui_copy.get(), D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
            g.ui_copy_state = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
            return true;
        }

        D3D12_CPU_DESCRIPTOR_HANDLE window_rtv(int slot, ID3D12Resource* back)
        {
            D3D12_CPU_DESCRIPTOR_HANDLE rtv{};
            if (!g.window_rtv_heap)
            {
                D3D12_DESCRIPTOR_HEAP_DESC hd{};
                hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
                hd.NumDescriptors = 3;
                if (FAILED(g.device->CreateDescriptorHeap(&hd, IID_PPV_ARGS(g.window_rtv_heap.put())))) return rtv;
            }
            rtv = g.window_rtv_heap->GetCPUDescriptorHandleForHeapStart();
            rtv.ptr += (SIZE_T)slot * g.rtv_size;
            g.device->CreateRenderTargetView(back, nullptr, rtv);
            return rtv;
        }

        // ---- the monitor picture's own camera --------------------------------------------------
        // mirror_view 1: the monitor shows a cut-out of the left eye shaped like the window (no black
        // bars), centred on where the eye looks, mirror_fov_deg wide at most. Its camera can follow
        // the head smoothed (mirror_smooth_s) and level (mirror_level): every output pixel is a ray
        // of that camera, turned into the eye and looked up in the eye's picture, so the cut-out moves
        // inside the eye picture to hide the head's small shakes. The camera is never let turn so far
        // that a corner of the cut-out leaves the eye picture.
        struct MQuat
        {
            double x = 0, y = 0, z = 0, w = 1;
        };

        MQuat mq_norm(MQuat q)
        {
            double n = std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
            if (n < 1e-12) return MQuat{};
            return {q.x / n, q.y / n, q.z / n, q.w / n};
        }

        // Rotation matrix (columns = the turned X, Y, Z axes).
        void mq_matrix(const MQuat& q, double m[3][3])
        {
            double x = q.x, y = q.y, z = q.z, w = q.w;
            m[0][0] = 1 - 2 * (y * y + z * z);
            m[0][1] = 2 * (x * y - z * w);
            m[0][2] = 2 * (x * z + y * w);
            m[1][0] = 2 * (x * y + z * w);
            m[1][1] = 1 - 2 * (x * x + z * z);
            m[1][2] = 2 * (y * z - x * w);
            m[2][0] = 2 * (x * z - y * w);
            m[2][1] = 2 * (y * z + x * w);
            m[2][2] = 1 - 2 * (x * x + y * y);
        }

        MQuat mq_from_matrix(const double m[3][3])
        {
            MQuat q;
            double tr = m[0][0] + m[1][1] + m[2][2];
            if (tr > 0)
            {
                double s = std::sqrt(tr + 1.0) * 2;
                q.w = 0.25 * s;
                q.x = (m[2][1] - m[1][2]) / s;
                q.y = (m[0][2] - m[2][0]) / s;
                q.z = (m[1][0] - m[0][1]) / s;
            }
            else if (m[0][0] > m[1][1] && m[0][0] > m[2][2])
            {
                double s = std::sqrt(1.0 + m[0][0] - m[1][1] - m[2][2]) * 2;
                q.w = (m[2][1] - m[1][2]) / s;
                q.x = 0.25 * s;
                q.y = (m[0][1] + m[1][0]) / s;
                q.z = (m[0][2] + m[2][0]) / s;
            }
            else if (m[1][1] > m[2][2])
            {
                double s = std::sqrt(1.0 + m[1][1] - m[0][0] - m[2][2]) * 2;
                q.w = (m[0][2] - m[2][0]) / s;
                q.x = (m[0][1] + m[1][0]) / s;
                q.y = 0.25 * s;
                q.z = (m[1][2] + m[2][1]) / s;
            }
            else
            {
                double s = std::sqrt(1.0 + m[2][2] - m[0][0] - m[1][1]) * 2;
                q.w = (m[1][0] - m[0][1]) / s;
                q.x = (m[0][2] + m[2][0]) / s;
                q.y = (m[1][2] + m[2][1]) / s;
                q.z = 0.25 * s;
            }
            return mq_norm(q);
        }

        MQuat mq_slerp(MQuat a, MQuat b, double t)
        {
            double d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
            if (d < 0)
            {
                b = {-b.x, -b.y, -b.z, -b.w};
                d = -d;
            }
            if (d > 0.9995)
                return mq_norm({a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t});
            double th = std::acos(std::min(1.0, d));
            double s = std::sin(th);
            double wa = std::sin((1 - t) * th) / s, wb = std::sin(t * th) / s;
            return mq_norm({a.x * wa + b.x * wb, a.y * wa + b.y * wb, a.z * wa + b.z * wb, a.w * wa + b.w * wb});
        }

        double mq_angle(const MQuat& a, const MQuat& b)
        {
            double d = std::fabs(a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w);
            return 2.0 * std::acos(std::min(1.0, d));
        }

        // The same view with its roll taken out (its right side level with the floor; OpenXR +Y is up).
        MQuat mq_level(const MQuat& q)
        {
            double m[3][3];
            mq_matrix(q, m);
            double f[3] = {-m[0][2], -m[1][2], -m[2][2]}; // looking along -Z
            double r[3] = {-f[2], 0.0, f[0]};             // forward x up(0,1,0)
            double rl = std::sqrt(r[0] * r[0] + r[2] * r[2]);
            if (rl < 1e-3) return q; // looking straight up or down: leave it
            r[0] /= rl;
            r[2] /= rl;
            double u[3] = {r[1] * f[2] - r[2] * f[1], r[2] * f[0] - r[0] * f[2], r[0] * f[1] - r[1] * f[0]};
            double out[3][3] = {{r[0], u[0], -f[0]}, {r[1], u[1], -f[1]}, {r[2], u[2], -f[2]}};
            return mq_from_matrix(out);
        }

        // The HUD picture's constants for one eye (see the shader's hud/hud2): the turn from this eye's frame into the head's
        // (the head = halfway between the two eyes' orientations, so both eyes put the picture at infinity), where the picture's
        // edges sit, and the game's blackout (vr_state hud_black). Logged once a second per eye while the blackout shows.
        void hud_constants(BlitConstants& h, const FramePose& pose, const Config& cfg, int e, bool alpha_is_coverage)
        {
            const XrEyeRaw& eye = pose.eye[e];
            MQuat q0{pose.eye[0].qx, pose.eye[0].qy, pose.eye[0].qz, pose.eye[0].qw};
            MQuat q1{pose.eye[1].qx, pose.eye[1].qy, pose.eye[1].qz, pose.eye[1].qw};
            if (q0.w * q1.w + q0.x * q1.x + q0.y * q1.y + q0.z * q1.z < 0.0) q1 = {-q1.x, -q1.y, -q1.z, -q1.w};
            MQuat head = mq_norm({q0.x + q1.x, q0.y + q1.y, q0.z + q1.z, q0.w + q1.w});
            double mh[3][3], me[3][3];
            mq_matrix(head, mh);
            mq_matrix(e == 0 ? q0 : q1, me);
            // eye -> head = Rh^T * Re (rows of the result go to view0..2)
            for (int r = 0; r < 3; ++r)
                for (int c = 0; c < 3; ++c)
                {
                    double v = 0.0;
                    for (int k = 0; k < 3; ++k) v += mh[k][r] * me[k][c];
                    h.view[r][c] = (float)v;
                }
            h.view[0][3] = h.view[1][3] = h.view[2][3] = 0.0f; // view0.w 0: not the monitor camera
            h.eye_tan[0] = std::tan(eye.angle_left);
            h.eye_tan[1] = std::tan(eye.angle_right);
            h.eye_tan[2] = std::tan(eye.angle_up);
            h.eye_tan[3] = std::tan(eye.angle_down);
            const double k = 3.14159265358979 / 180.0;
            h.hud[0] = 1.0f;
            h.hud[1] = (float)std::tan(std::clamp(cfg.hud_picture_deg, 5.0, 85.0) * k);
            h.hud[2] = alpha_is_coverage ? 1.0f : 0.0f;
            h.hud[3] = (float)std::tan(std::clamp(cfg.hud_picture_deg_v, 5.0, 85.0) * k);
            float ko = shared().knockout.load();
            BlackoutShape shape = blackout_shape(cfg, shared().hud_black.load(), ko);
            float black = (float)shape.black;
            double clear = shape.clear_deg, full = shape.full_deg;
            h.hud2[0] = black;
            h.hud2[1] = (float)shape.max;
            h.hud2[2] = (float)std::tan(clear * k);
            h.hud2[3] = (float)std::tan(full * k);
            static double last[2] = {-10.0, -10.0};
            double now = now_seconds();
            if (now - last[e & 1] >= 1.0 && (black > 0.0f || last[e & 1] < 0.0))
            {
                last[e & 1] = now;
                double yaw = std::atan2(-(double)h.view[0][2], (double)h.view[2][2]) / k;
                HSVR_LOG("Vignette: %s eye: the game's HUD picture over the view out to %.0f / %.0f deg (alpha %s), eye turned %.1f deg from the head; "
                         "blackout %.2f, at most %.2f, from %.0f deg, full at %.0f deg%s",
                         e == 0 ? "left" : "right", cfg.hud_picture_deg, cfg.hud_picture_deg_v, alpha_is_coverage ? "= its coverage" : "= its brightness (2-bit window alpha)",
                         yaw, black, h.hud2[1], clear, full, ko > 0.0f ? " (knocked out)" : "");
            }
        }

        struct MirrorCamera
        {
            bool have = false;
            MQuat smoothed;
            std::chrono::steady_clock::time_point last{};
            bool logged = false;
        };
        MirrorCamera g_mirror_cam;

        // The turn from the monitor camera into the eye: rows of eye^-1 * camera.
        void mirror_turn(const MQuat& eye, const MQuat& cam, double out[3][3])
        {
            double e[3][3], c[3][3];
            mq_matrix(eye, e);
            mq_matrix(cam, c);
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j) out[i][j] = e[0][i] * c[0][j] + e[1][i] * c[1][j] + e[2][i] * c[2][j];
        }

        // Do all four corners of the cut-out land inside the eye picture?
        bool mirror_fits(const double t[3][3], double tx, double ty, const double tan[4])
        {
            for (int k = 0; k < 4; ++k)
            {
                double ds[3] = {(k & 1) ? tx : -tx, (k & 2) ? ty : -ty, -1.0};
                double de[3];
                for (int i = 0; i < 3; ++i) de[i] = t[i][0] * ds[0] + t[i][1] * ds[1] + t[i][2] * ds[2];
                if (de[2] > -1e-4) return false;
                double ex = de[0] / -de[2], ey = de[1] / -de[2];
                if (ex < tan[0] || ex > tan[1] || ey > tan[2] || ey < tan[3]) return false;
            }
            return true;
        }

        // Fills `c` (uv_rect must already be the eye's rectangle) for the window-shaped cut-out.
        // Returns false when there is no usable eye pose (then the caller fits the whole eye).
        bool mirror_camera(const Config& cfg, const XrEyeRaw& eye, bool pose_valid, double out_w, double out_h, BlitConstants& c)
        {
            if (!pose_valid || out_w < 1 || out_h < 1) return false;
            double tan[4] = {std::tan((double)eye.angle_left), std::tan((double)eye.angle_right), std::tan((double)eye.angle_up),
                             std::tan((double)eye.angle_down)};
            if (!(tan[0] < -0.05 && tan[1] > 0.05 && tan[2] > 0.05 && tan[3] < -0.05)) return false;
            // The largest window-shaped cut-out around straight ahead, no wider than mirror_fov_deg.
            double fov = std::clamp(cfg.mirror_fov_deg, 20.0, 170.0) * 3.14159265358979 / 360.0;
            double aspect = out_w / out_h;
            double tx = std::tan(fov);
            tx = std::min(tx, std::min(-tan[0], tan[1]));
            double ty = tx / aspect;
            double ty_max = std::min(tan[2], -tan[3]);
            if (ty > ty_max)
            {
                ty = ty_max;
                tx = ty * aspect;
            }
            MQuat actual = mq_norm({eye.qx, eye.qy, eye.qz, eye.qw});
            MQuat cam = actual;
            auto now = std::chrono::steady_clock::now();
            MirrorCamera& mc = g_mirror_cam;
            bool smooth = cfg.mirror_smooth_s > 0.0 || cfg.mirror_level;
            if (smooth)
            {
                double dt = mc.have ? std::chrono::duration<double>(now - mc.last).count() : 1.0;
                // A long gap (loading, paused headset) or a big jump (recenter): start over at the head.
                if (!mc.have || dt > 0.5 || mq_angle(mc.smoothed, actual) > 0.8) cam = actual;
                else if (cfg.mirror_smooth_s > 0.0) cam = mq_slerp(mc.smoothed, actual, 1.0 - std::exp(-dt / cfg.mirror_smooth_s));
                else cam = actual;
                if (cfg.mirror_level) cam = mq_level(cam);
                double turn[3][3];
                mirror_turn(actual, cam, turn);
                if (!mirror_fits(turn, tx, ty, tan))
                {
                    // Move the camera back toward the head just far enough for the cut-out to fit.
                    double lo = 0.0, hi = 1.0; // share of the way from the head to the wanted camera
                    for (int it = 0; it < 12; ++it)
                    {
                        double mid = (lo + hi) * 0.5;
                        mirror_turn(actual, mq_slerp(actual, cam, mid), turn);
                        if (mirror_fits(turn, tx, ty, tan)) lo = mid;
                        else hi = mid;
                    }
                    cam = mq_slerp(actual, cam, lo);
                }
                mc.smoothed = cam;
                mc.have = true;
                mc.last = now;
            }
            else
            {
                mc.have = false;
            }
            double turn[3][3];
            mirror_turn(actual, cam, turn);
            for (int i = 0; i < 3; ++i)
                for (int j = 0; j < 3; ++j) c.view[i][j] = (float)turn[i][j];
            c.view[0][3] = (float)tx;
            c.view[1][3] = (float)ty;
            for (int i = 0; i < 4; ++i) c.eye_tan[i] = (float)tan[i];
            if (!mc.logged)
            {
                mc.logged = true;
                HSVR_LOG("Monitor: window-shaped cut-out of the left eye, %.0fx%.0f deg (eye spans %.0f..%.0f x %.0f..%.0f deg), smoothing %.2f s, level %d",
                         std::atan(tx) * 360.0 / 3.14159265358979, std::atan(ty) * 360.0 / 3.14159265358979, eye.angle_left * 57.29578,
                         eye.angle_right * 57.29578, eye.angle_down * 57.29578, eye.angle_up * 57.29578, cfg.mirror_smooth_s, (int)cfg.mirror_level);
            }
            return true;
        }

        // While the eyes have their own target, nothing but the flat menus and HUD is drawn into
        // the game window. This puts the left eye's picture behind them so the monitor still shows
        // the game. `scene_srv`/`ui_srv` are the already prepared source textures (ptr 0 = none).
        void draw_monitor_picture(const Config& cfg, IDXGISwapChain* swapchain, const PresentItem* item, ID3D12Resource* scene,
                                  D3D12_GPU_DESCRIPTOR_HANDLE scene_srv, D3D12_GPU_DESCRIPTOR_HANDLE ui_srv)
        {
            if (g.window_pipeline_failed) return;
            Com<ID3D12Resource> back;
            if (!current_back_buffer(swapchain, back)) return;
            D3D12_RESOURCE_DESC bd = back->GetDesc();
            if (!g.window_pipeline || g.window_format != bd.Format)
            {
                g.window_pipeline = make_pipeline(bd.Format, false);
                g.window_blend_pipeline = make_pipeline(bd.Format, true);
                g.window_format = bd.Format;
                if (!g.window_pipeline || !g.window_blend_pipeline)
                {
                    g.window_pipeline_failed = true;
                    return;
                }
            }
            D3D12_CPU_DESCRIPTOR_HANDLE rtv = window_rtv(0, back.get());
            if (!rtv.ptr) return;
            transition(back.get(), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
            g.cmd->OMSetRenderTargets(1, &rtv, FALSE, nullptr);
            const float black[4] = {0.0f, 0.0f, 0.0f, 1.0f};
            g.cmd->ClearRenderTargetView(rtv, black, 0, nullptr);
            D3D12_RECT scissor{0, 0, (LONG)bd.Width, (LONG)bd.Height};
            g.cmd->RSSetScissorRects(1, &scissor);
            if (scene && scene_srv.ptr && item)
            {
                D3D12_RESOURCE_DESC sd = scene->GetDesc();
                double x0 = 0, y0 = 0, x1 = (double)sd.Width / 2.0, y1 = (double)sd.Height;
                if (item->rect_valid[0])
                {
                    x0 = item->rect[0][0];
                    y0 = item->rect[0][1];
                    x1 = item->rect[0][2];
                    y1 = item->rect[0][3];
                }
                BlitConstants c{};
                c.uv_rect[0] = (float)(x0 / (double)sd.Width);
                c.uv_rect[1] = (float)(y0 / (double)sd.Height);
                c.uv_rect[2] = (float)((x1 - x0) / (double)sd.Width);
                c.uv_rect[3] = (float)((y1 - y0) / (double)sd.Height);
                c.cursor[0] = -1.0f;
                // mirror_view 1: a cut-out of the eye shaped mirror_aspect (16:9 by default, the YouTube
                // player; 0 = the window's own shape), as big as fits in the window, centred, never
                // stretched. 0 (or no head pose): the whole eye fitted inside the window.
                double pic_w = (double)bd.Width, pic_h = (double)bd.Height;
                if (cfg.mirror_aspect > 0.1)
                {
                    pic_w = std::min(pic_w, pic_h * cfg.mirror_aspect);
                    pic_h = std::min(pic_h, pic_w / cfg.mirror_aspect);
                }
                D3D12_VIEWPORT vp{(float)(((double)bd.Width - pic_w) * 0.5), (float)(((double)bd.Height - pic_h) * 0.5), (float)pic_w, (float)pic_h, 0.0f, 1.0f};
                if (cfg.mirror_view != 1 || !mirror_camera(cfg, item->pose.eye[0], item->pose.valid, pic_w, pic_h, c))
                {
                    double eye_aspect = (x1 - x0) / std::max(1.0, y1 - y0);
                    double out_h = (double)bd.Height, out_w = out_h * eye_aspect;
                    if (out_w > (double)bd.Width)
                    {
                        out_w = (double)bd.Width;
                        out_h = out_w / eye_aspect;
                    }
                    vp = {(float)(((double)bd.Width - out_w) * 0.5), (float)(((double)bd.Height - out_h) * 0.5), (float)out_w, (float)out_h, 0.0f, 1.0f};
                    std::memset(c.view, 0, sizeof(c.view));
                }
                g.cmd->SetPipelineState(g.window_pipeline.get());
                g.cmd->RSSetViewports(1, &vp);
                g.cmd->SetGraphicsRootDescriptorTable(0, scene_srv);
                g.cmd->SetGraphicsRoot32BitConstants(1, sizeof(BlitConstants) / 4, &c, 0);
                g.cmd->DrawInstanced(3, 1, 0, 0);
            }
            if (ui_srv.ptr)
            {
                D3D12_VIEWPORT vp{0.0f, 0.0f, (float)bd.Width, (float)bd.Height, 0.0f, 1.0f};
                BlitConstants c{};
                c.uv_rect[2] = 1.0f;
                c.uv_rect[3] = 1.0f;
                c.params[1] = 1.0f;
                c.params[2] = 2.0f;
                c.cursor[0] = -1.0f;
                g.cmd->SetPipelineState(g.window_blend_pipeline.get());
                g.cmd->RSSetViewports(1, &vp);
                g.cmd->SetGraphicsRootDescriptorTable(0, ui_srv);
                g.cmd->SetGraphicsRoot32BitConstants(1, sizeof(BlitConstants) / 4, &c, 0);
                g.cmd->DrawInstanced(3, 1, 0, 0);
            }
            transition(back.get(), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
        }

        // What the engine handed over for the frame being presented right now.
        struct FetchedFrame
        {
            bool separate = false;
            bool have_item = false;
            bool fresh = false;
            PresentItem item;
        };

        // Called exactly once for every Present of the game's window, whether or not the headset
        // is taking frames, so that poses stay matched to pictures by simple counting.
        FetchedFrame fetch_frame(const Config& cfg)
        {
            FetchedFrame f;
            FramePose pose;
            bool have_pose = false;
            {
                std::lock_guard<std::mutex> lock(g_pipe.mutex);
                bool stereo = shared().stereo_installed.load();
                f.separate = g_pipe.separate_mode && stereo;
                // In both modes the pose is taken here, at the Present, in the same way.
                if (stereo) have_pose = take_pose_for_present(pose, 3, cfg.pose_max_age);
                if (f.separate)
                {
                    // Picture and rectangles come from the render thread, which is at most one
                    // frame ahead of the presenting thread.
                    while (g_pipe.present_queue.size() > 2)
                    {
                        g_pipe.present_queue.pop_front();
                        ++g_pipe.dropped_present;
                    }
                    if (!g_pipe.present_queue.empty())
                    {
                        f.item = std::move(g_pipe.present_queue.front());
                        g_pipe.present_queue.pop_front();
                        f.have_item = true;
                    }
                }
                else if (stereo)
                {
                    // The engine draws both eyes side by side into the window itself.
                    f.have_item = have_pose && pose.valid;
                }
            }
            if (f.have_item)
            {
                // No new pose with a new picture (a frame without the 3D world, such as a loading
                // screen): the picture keeps the pose it was last shown with.
                if (have_pose) f.item.pose = pose;
                else if (g.have_last_item) f.item.pose = g.last_item.pose;
                f.fresh = have_pose;
                g.last_item = f.item;
                g.have_last_item = true;
            }
            else if (g.have_last_item)
            {
                f.item = g.last_item; // nothing new from the engine: show the last image again
                f.have_item = true;
            }
            return f;
        }

        // ---- pictures for troubleshooting ----------------------------------------------------------
        // Every `capture_seconds` (settings file; 0 = off) the menu layer (exactly what the floating
        // panel is made from) and the finished monitor picture are saved as half-size .bmp files in
        // Mods\HalfSwordVR\captures. The GPU copies them into buffers we can read; a helper thread
        // writes the files, so the game does not wait for the disk.
        constexpr int kCaptureKinds = 4; // 0: menu layer, 1: monitor picture, 2: next window buffer just after it was wiped, 3: menu layer one Present later
        constexpr int kCaptureFiles = 48;
        struct CaptureBuffer
        {
            Com<ID3D12Resource> buffer;
            UINT64 bytes = 0;
            D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint{};
            bool filled = false;
        };
        struct CaptureState
        {
            CaptureBuffer kind[kCaptureKinds];
            bool recorded = false; // copy commands are in the command list being built
            bool pending = false;  // submitted, waiting for the GPU
            // Menus-only pictures come as a set of three, to show where old content in the window
            // buffer comes from: the menu layer, the next buffer right after the wipe, and the
            // menu layer of the following Present (the same buffer after the game drew into it).
            bool want_cleared = false;
            bool want_next = false;
            void* shot_buffer = nullptr; // window buffer of the Present the set started with
            UINT64 fence_value = 0;
            std::atomic<bool> writing{false};
            double last_time = -1000.0;
            int index = 0;
        };
        CaptureState g_capture;

        bool capture_format_supported(DXGI_FORMAT format)
        {
            switch (format)
            {
            case DXGI_FORMAT_R10G10B10A2_UNORM:
            case DXGI_FORMAT_R8G8B8A8_UNORM:
            case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
            case DXGI_FORMAT_B8G8R8A8_UNORM:
            case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
                return true;
            default:
                return false;
            }
        }

        // Adds "copy this texture into a readable buffer" to the open command list.
        void record_capture(int which, ID3D12Resource* source, D3D12_RESOURCE_STATES state)
        {
            CaptureBuffer& cb = g_capture.kind[which];
            D3D12_RESOURCE_DESC desc = source->GetDesc();
            if (desc.SampleDesc.Count != 1 || !capture_format_supported(desc.Format))
            {
                HSVR_LOG_EVERY(60.0, "Capture: picture format %d is not supported", (int)desc.Format);
                return;
            }
            D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint{};
            UINT64 total = 0;
            g.device->GetCopyableFootprints(&desc, 0, 1, 0, &footprint, nullptr, nullptr, &total);
            if (total == 0) return;
            if (!cb.buffer || cb.bytes < total)
            {
                D3D12_HEAP_PROPERTIES heap{};
                heap.Type = D3D12_HEAP_TYPE_READBACK;
                D3D12_RESOURCE_DESC bd{};
                bd.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
                bd.Width = total;
                bd.Height = 1;
                bd.DepthOrArraySize = 1;
                bd.MipLevels = 1;
                bd.SampleDesc.Count = 1;
                bd.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
                cb.buffer.reset();
                cb.bytes = 0;
                if (FAILED(g.device->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &bd, D3D12_RESOURCE_STATE_COPY_DEST, nullptr, IID_PPV_ARGS(cb.buffer.put()))))
                {
                    HSVR_LOG_EVERY(60.0, "Capture: could not create a read-back buffer");
                    return;
                }
                cb.bytes = total;
            }
            cb.footprint = footprint;
            D3D12_TEXTURE_COPY_LOCATION dst{};
            dst.pResource = cb.buffer.get();
            dst.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
            dst.PlacedFootprint = footprint;
            D3D12_TEXTURE_COPY_LOCATION src{};
            src.pResource = source;
            src.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
            src.SubresourceIndex = 0;
            transition(source, state, D3D12_RESOURCE_STATE_COPY_SOURCE);
            g.cmd->CopyTextureRegion(&dst, 0, 0, 0, &src, nullptr);
            transition(source, D3D12_RESOURCE_STATE_COPY_SOURCE, state);
            cb.filled = true;
            g_capture.recorded = true;
        }

        bool capture_due(const Config& cfg)
        {
            if (cfg.capture_seconds <= 0.0) return false;
            if (g_capture.pending || g_capture.writing.load()) return false;
            return now_seconds() - g_capture.last_time >= cfg.capture_seconds;
        }

        // Writes one read-back buffer as a 24-bit .bmp at half size. Runs on the helper thread.
        bool write_capture_file(const std::wstring& path, ID3D12Resource* buffer, const D3D12_PLACED_SUBRESOURCE_FOOTPRINT& fp, UINT64 bytes)
        {
            void* mapped = nullptr;
            D3D12_RANGE read{0, (SIZE_T)bytes};
            if (FAILED(buffer->Map(0, &read, &mapped)) || !mapped) return false;
            const uint8_t* base = static_cast<const uint8_t*>(mapped) + fp.Offset;
            const int step = 2;
            const int width = (int)fp.Footprint.Width / step, height = (int)fp.Footprint.Height / step;
            const int row_bytes = (width * 3 + 3) & ~3;
            std::vector<uint8_t> out((size_t)row_bytes * (size_t)std::max(0, height));
            const DXGI_FORMAT format = fp.Footprint.Format;
            for (int y = 0; y < height; ++y)
            {
                const uint8_t* row = base + (size_t)(y * step) * fp.Footprint.RowPitch;
                uint8_t* dst = out.data() + (size_t)(height - 1 - y) * row_bytes; // .bmp rows run bottom to top
                for (int x = 0; x < width; ++x)
                {
                    const uint8_t* px = row + (size_t)(x * step) * 4;
                    uint8_t r, gr, b;
                    if (format == DXGI_FORMAT_R10G10B10A2_UNORM)
                    {
                        uint32_t v;
                        memcpy(&v, px, 4);
                        r = (uint8_t)((v & 0x3FF) >> 2);
                        gr = (uint8_t)(((v >> 10) & 0x3FF) >> 2);
                        b = (uint8_t)(((v >> 20) & 0x3FF) >> 2);
                    }
                    else if (format == DXGI_FORMAT_B8G8R8A8_UNORM || format == DXGI_FORMAT_B8G8R8A8_UNORM_SRGB)
                    {
                        b = px[0];
                        gr = px[1];
                        r = px[2];
                    }
                    else
                    {
                        r = px[0];
                        gr = px[1];
                        b = px[2];
                    }
                    dst[x * 3 + 0] = b;
                    dst[x * 3 + 1] = gr;
                    dst[x * 3 + 2] = r;
                }
            }
            D3D12_RANGE none{0, 0};
            buffer->Unmap(0, &none);
            if (width <= 0 || height <= 0) return false;

            BITMAPFILEHEADER file{};
            BITMAPINFOHEADER info{};
            file.bfType = 0x4D42;
            file.bfOffBits = sizeof(file) + sizeof(info);
            file.bfSize = (DWORD)(file.bfOffBits + out.size());
            info.biSize = sizeof(info);
            info.biWidth = width;
            info.biHeight = height;
            info.biPlanes = 1;
            info.biBitCount = 24;
            info.biSizeImage = (DWORD)out.size();
            FILE* f = _wfopen(path.c_str(), L"wb");
            if (!f) return false;
            bool ok = fwrite(&file, sizeof(file), 1, f) == 1 && fwrite(&info, sizeof(info), 1, f) == 1 && fwrite(out.data(), 1, out.size(), f) == out.size();
            fclose(f);
            return ok;
        }

        // Called once per Present, before new commands are built.
        void service_capture()
        {
            if (!g_capture.pending || g_capture.want_next || g.fence->GetCompletedValue() < g_capture.fence_value) return;
            g_capture.pending = false;
            g_capture.want_cleared = false;
            struct Job
            {
                ID3D12Resource* buffer;
                D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint;
                UINT64 bytes;
            };
            Job jobs[kCaptureKinds]{};
            for (int i = 0; i < kCaptureKinds; ++i)
            {
                CaptureBuffer& cb = g_capture.kind[i];
                if (cb.filled) jobs[i] = {cb.buffer.get(), cb.footprint, cb.bytes};
                cb.filled = false;
            }
            int index = g_capture.index;
            g_capture.index = (g_capture.index + 1) % kCaptureFiles;
            g_capture.writing.store(true);
            // The buffers are left alone until `writing` is false again (see capture_due).
            std::thread([jobs, index]() {
                std::wstring folder = mod_dir() + L"captures";
                CreateDirectoryW(folder.c_str(), nullptr);
                static const wchar_t* const names[kCaptureKinds] = {L"menu", L"monitor", L"cleared", L"next"};
                int saved = 0;
                for (int i = 0; i < kCaptureKinds; ++i)
                {
                    if (!jobs[i].buffer) continue;
                    wchar_t name[64];
                    swprintf(name, 64, L"\\capture_%02d_%ls.bmp", index, names[i]);
                    if (write_capture_file(folder + name, jobs[i].buffer, jobs[i].footprint, jobs[i].bytes)) ++saved;
                }
                HSVR_LOG("Capture %02d saved (%d picture(s))", index, saved);
                g_capture.writing.store(false);
            }).detach();
        }

        // Runs right after the game's Present while the eyes have their own target: wipes the
        // window buffer the game will draw its menus and HUD into next, so that what we copy from
        // it next frame is only that frame's menus on black.
        void clear_next_window_buffer(IDXGISwapChain* swapchain)
        {
            std::lock_guard<std::mutex> lock(g_present_mutex);
            if (!g.ready || swapchain != g.game_swapchain) return;
            {
                std::lock_guard<std::mutex> pipe_lock(g_pipe.mutex);
                if (!g_pipe.separate_mode || !shared().stereo_installed.load()) return;
            }
            Com<IDXGISwapChain3> sc3;
            if (FAILED(swapchain->QueryInterface(IID_PPV_ARGS(sc3.put())))) return;
            UINT index = sc3->GetCurrentBackBufferIndex();
            Com<ID3D12Resource> back;
            if (FAILED(sc3->GetBuffer(index, IID_PPV_ARGS(back.put()))) || !back) return;
            if (!g.swapchain_logged)
            {
                g.swapchain_logged = true;
                DXGI_SWAP_CHAIN_DESC d{};
                if (SUCCEEDED(swapchain->GetDesc(&d)))
                {
                    HSVR_LOG("Window: swap chain has %u buffers, %ux%u, format %d, swap effect %d, flags 0x%X, windowed %d", d.BufferCount, d.BufferDesc.Width,
                             d.BufferDesc.Height, (int)d.BufferDesc.Format, (int)d.SwapEffect, d.Flags, (int)d.Windowed);
                }
            }
            // Which pictures are the window's own, for recognising copies into them.
            {
                DXGI_SWAP_CHAIN_DESC d{};
                UINT count = SUCCEEDED(swapchain->GetDesc(&d)) ? d.BufferCount : 0;
                for (UINT i = 0; i < 8; ++i)
                {
                    Com<ID3D12Resource> one;
                    if (i < count) sc3->GetBuffer(i, IID_PPV_ARGS(one.put()));
                    g_window_buffers[i].store(one.get(), std::memory_order_relaxed);
                }
            }
            Com<ID3D12Resource> standin = next_standin();
            begin_commands();
            if (standin)
            {
                D3D12_CPU_DESCRIPTOR_HANDLE standin_rtv = window_rtv(2, standin.get());
                if (standin_rtv.ptr)
                {
                    transition(standin.get(), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
                    const float clear[4] = {0.0f, 0.0f, 0.0f, 0.0f};
                    g.cmd->ClearRenderTargetView(standin_rtv, clear, 0, nullptr);
                    transition(standin.get(), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
                    std::lock_guard<std::mutex> standin_lock(g_standin_mutex);
                    if (g_standin_wipes++ == 0)
                    {
                        HSVR_LOG("Window: the game draws its menus on %zu stand-in pictures that an add-on copies into the window; the next one is now wiped each frame as well",
                                 g_standins.size());
                    }
                }
            }
            D3D12_CPU_DESCRIPTOR_HANDLE rtv = window_rtv(1, back.get());
            bool shot = false;
            if (rtv.ptr)
            {
                transition(back.get(), D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);
                const float clear[4] = {0.0f, 0.0f, 0.0f, 0.0f};
                g.cmd->ClearRenderTargetView(rtv, clear, 0, nullptr);
                transition(back.get(), D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
                g.wiped_buffer = back.get();
                g.wiped_index = index;
                ++g.wipes;
                if (g_capture.pending && g_capture.want_cleared)
                {
                    g_capture.want_cleared = false;
                    record_capture(2, back.get(), D3D12_RESOURCE_STATE_PRESENT);
                    g_capture.recorded = false;
                    shot = true;
                    HSVR_LOG("Window: picture set %02d: Present drew into buffer %p, wiped next buffer %p (index %u)", g_capture.index, g_capture.shot_buffer,
                             (void*)back.get(), index);
                }
            }
            end_commands();
            if (shot) g_capture.fence_value = g.fence_counter;
        }

        // The tuning editor's picture: a texture the blit samples and an upload buffer the CPU picture is copied through.
        bool create_tuner_texture()
        {
            D3D12_HEAP_PROPERTIES heap{};
            heap.Type = D3D12_HEAP_TYPE_DEFAULT;
            D3D12_RESOURCE_DESC rd{};
            rd.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
            rd.Width = kTunerWidth;
            rd.Height = kTunerHeight;
            rd.DepthOrArraySize = 1;
            rd.MipLevels = 1;
            rd.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            rd.SampleDesc.Count = 1;
            rd.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
            if (FAILED(g.device->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &rd, D3D12_RESOURCE_STATE_COPY_DEST, nullptr,
                                                         IID_PPV_ARGS(g.tuner_tex.put()))))
            {
                HSVR_LOG("Tuner: could not make its texture");
                return false;
            }
            g.tuner_state = D3D12_RESOURCE_STATE_COPY_DEST;
            UINT64 total = 0;
            g.device->GetCopyableFootprints(&rd, 0, 1, 0, &g.tuner_fp, nullptr, nullptr, &total);
            D3D12_HEAP_PROPERTIES up{};
            up.Type = D3D12_HEAP_TYPE_UPLOAD;
            D3D12_RESOURCE_DESC bd{};
            bd.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
            bd.Width = total;
            bd.Height = 1;
            bd.DepthOrArraySize = 1;
            bd.MipLevels = 1;
            bd.Format = DXGI_FORMAT_UNKNOWN;
            bd.SampleDesc.Count = 1;
            bd.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
            if (FAILED(g.device->CreateCommittedResource(&up, D3D12_HEAP_FLAG_NONE, &bd, D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
                                                         IID_PPV_ARGS(g.tuner_upload.put()))))
            {
                HSVR_LOG("Tuner: could not make its upload buffer");
                return false;
            }
            D3D12_RANGE none{0, 0};
            void* mapped = nullptr;
            if (FAILED(g.tuner_upload->Map(0, &none, &mapped)) || !mapped) return false;
            g.tuner_mapped = static_cast<uint8_t*>(mapped);
            return true;
        }

        // The tuning editor's layer: a new picture (if the game thread drew one) copied up, then blitted into its swapchain.
        // Inside end_frame's command list. True when an image was acquired (released after the list is submitted).
        bool draw_tuner(XrCompositionLayerQuad& quad)
        {
            TunerFrame tf;
            tuner_take_frame(tf, g.tuner_generation, g.tuner_pixels);
            if (!tf.open) return false;
            if (tf.generation != g.tuner_generation && g.tuner_pixels.size() == (size_t)kTunerWidth * kTunerHeight)
            {
                const UINT pitch = g.tuner_fp.Footprint.RowPitch;
                for (int y = 0; y < kTunerHeight; ++y)
                    memcpy(g.tuner_mapped + g.tuner_fp.Offset + (size_t)y * pitch, g.tuner_pixels.data() + (size_t)y * kTunerWidth, (size_t)kTunerWidth * 4);
                transition(g.tuner_tex.get(), g.tuner_state, D3D12_RESOURCE_STATE_COPY_DEST);
                D3D12_TEXTURE_COPY_LOCATION dst{};
                dst.pResource = g.tuner_tex.get();
                dst.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
                dst.SubresourceIndex = 0;
                D3D12_TEXTURE_COPY_LOCATION src{};
                src.pResource = g.tuner_upload.get();
                src.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT;
                src.PlacedFootprint = g.tuner_fp;
                g.cmd->CopyTextureRegion(&dst, 0, 0, 0, &src, nullptr);
                transition(g.tuner_tex.get(), D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
                g.tuner_state = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
                g.tuner_generation = tf.generation;
                g.tuner_has_picture = true;
            }
            if (!g.tuner_has_picture) return false;
            transition(g.tuner_tex.get(), g.tuner_state, D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
            g.tuner_state = D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
            D3D12_GPU_DESCRIPTOR_HANDLE srv = write_srv(3, g.tuner_tex.get(), DXGI_FORMAT_R8G8B8A8_UNORM);
            g.cmd->SetPipelineState(g.pipeline.get());
            BlitConstants c{};
            c.uv_rect[0] = 0.0f, c.uv_rect[1] = 0.0f, c.uv_rect[2] = 1.0f, c.uv_rect[3] = 1.0f;
            c.params[0] = is_srgb_format(g.xr_format) ? 1.0f : 0.0f; // the picture is sRGB-coded colour
            c.cursor[0] = -1.0f;
            c.cursor2[0] = -1.0f;
            if (!blit_to_swapchain(g.tuner, srv, c)) return false;
            quad.layerFlags = 0; // opaque
            quad.space = g_local_space.load();
            quad.eyeVisibility = XR_EYE_VISIBILITY_BOTH;
            quad.subImage.swapchain = g.tuner.handle;
            quad.subImage.imageRect = {{0, 0}, {g.tuner.width, g.tuner.height}};
            quad.pose.orientation = {tf.pose.qx, tf.pose.qy, tf.pose.qz, tf.pose.qw};
            quad.pose.position = {tf.pose.px, tf.pose.py, tf.pose.pz};
            quad.size = {tf.width_m, tf.width_m * (float)kTunerHeight / (float)kTunerWidth};
            return true;
        }

        // The weapon wheel: the square of the flat UI copy where the game draws its own wheel (UI_WeaponSelection, opened by the
        // game thread) into its swapchain, and its quad layer. Inside end_frame's command list. True when an image was acquired
        // (released after the list is submitted).
        bool draw_wheel(const WheelFrame& wf, D3D12_GPU_DESCRIPTOR_HANDLE ui_srv, bool ui_is_float, const Config& cfg, XrCompositionLayerQuad& quad)
        {
            if (!ui_srv.ptr || wf.crop[2] <= wf.crop[0] || wf.crop[3] <= wf.crop[1]) return false;
            g.cmd->SetPipelineState(g.pipeline.get());
            BlitConstants c{};
            c.uv_rect[0] = wf.crop[0];
            c.uv_rect[1] = wf.crop[1];
            c.uv_rect[2] = wf.crop[2] - wf.crop[0];
            c.uv_rect[3] = wf.crop[3] - wf.crop[1];
            c.params[0] = (is_srgb_format(g.xr_format) && !ui_is_float) ? 1.0f : 0.0f;
            c.params[1] = cfg.ui_use_alpha ? 2.0f : 1.0f; // as the menu panel shows the same layer
            c.params[2] = (float)cfg.ui_opacity_gain;
            c.params[3] = 0.0f;
            c.cursor[0] = wf.cursor[0][0] >= 0.0f ? wf.cursor[0][0] : -1.0f;
            c.cursor[1] = wf.cursor[0][0] >= 0.0f ? wf.cursor[0][1] : 0.0f;
            c.cursor[2] = 1.0f;
            c.cursor[3] = 0.015f;
            c.cursor2[0] = wf.cursor[1][0] >= 0.0f ? wf.cursor[1][0] : -1.0f;
            c.cursor2[1] = wf.cursor[1][1];
            c.cursor2[2] = 1.0f;
            c.cursor2[3] = 0.015f;
            if (!blit_to_swapchain(g.wheel, ui_srv, c)) return false;
            quad.layerFlags = XR_COMPOSITION_LAYER_BLEND_TEXTURE_SOURCE_ALPHA_BIT; // premultiplied
            quad.space = g_local_space.load();
            quad.eyeVisibility = XR_EYE_VISIBILITY_BOTH;
            quad.subImage.swapchain = g.wheel.handle;
            quad.subImage.imageRect = {{0, 0}, {g.wheel.width, g.wheel.height}};
            quad.pose.orientation = {wf.pose.qx, wf.pose.qy, wf.pose.qz, wf.pose.qw};
            quad.pose.position = {wf.pose.px, wf.pose.py, wf.pose.pz};
            quad.size = {wf.size_m, wf.size_m};
            return true;
        }

        // Finishes the OpenXR frame that is open: copies the engine's eyes (and the flat UI) and submits.
        // With `submit` false nothing goes to the headset (the helper thread owns the frame loop
        // then); only the monitor picture is put together.
        void end_frame(IDXGISwapChain* swapchain, const Config& cfg, FetchedFrame& fetched, bool submit)
        {
            bool separate = fetched.separate;
            service_capture();
            if (!submit && !separate) return;
            PaceRecord frame;
            if (submit && !pace_begun(frame)) submit = false;
            bool have_item = fetched.have_item;
            PresentItem& item = fetched.item;
            // A new picture whose own frame was already ended. A frame record ended without its own picture (after a
            // long hitch in a fight, Dec 13 and Dec 14 sessions) left every later picture going out on the frame after
            // its own, shown later than it was drawn for, until a level load happened to line them up again (Dec 14:
            // 230 to 973 s, 0 of 360 pictures on their own frame every 10 s). This picture is not sent; the open frame
            // stays for the next picture, which is its own, and the headset shows the last frame once more.
            // If the next picture is late as well, holding back did not line them up (something other than one used-up
            // frame): stop holding back for a while rather than drop more pictures.
            if (submit && fetched.fresh && item.pose.paced && item.pose.predicted_time != 0 &&
                item.pose.predicted_time < frame.time - std::max<int64_t>(frame.period, 1000000) / 2)
            {
                std::lock_guard<std::mutex> lock(g_pace.m);
                g_pace.late_offset_ms_sum += (double)(frame.time - item.pose.predicted_time) / 1e6;
                ++g_pace.late_offset_count;
                if (!cfg.xr_pace_hold_late) g_pace.held_last = false; // off: measured only
                else if (g_pace.hold_cooldown > 0) --g_pace.hold_cooldown;
                else if (g_pace.held_last)
                {
                    g_pace.held_last = false;
                    g_pace.hold_cooldown = 600;
                    ++g_pace.hold_gave_up;
                }
                else
                {
                    submit = false;
                    g_pace.held_last = true;
                    ++g_pace.held_late;
                }
            }
            else if (submit && fetched.fresh)
            {
                std::lock_guard<std::mutex> lock(g_pace.m);
                g_pace.held_last = false;
            }
            const bool render = submit && frame.should_render;

            XrCompositionLayerProjectionView views[2]{{XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW}, {XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW}};
            XrCompositionLayerDepthInfoKHR depth_info[2]{{XR_TYPE_COMPOSITION_LAYER_DEPTH_INFO_KHR}, {XR_TYPE_COMPOSITION_LAYER_DEPTH_INFO_KHR}};
            bool depth_acquired[2]{false, false};
            XrFrameSynthesisInfoEXT synthesis[2]{};
            bool motion_acquired[2]{false, false};
            XrCompositionLayerProjection projection{XR_TYPE_COMPOSITION_LAYER_PROJECTION};
            XrCompositionLayerQuad quad{XR_TYPE_COMPOSITION_LAYER_QUAD};
            XrCompositionLayerQuad wheel_quad{XR_TYPE_COMPOSITION_LAYER_QUAD};
            XrCompositionLayerQuad tuner_quad{XR_TYPE_COMPOSITION_LAYER_QUAD};
            const XrCompositionLayerBaseHeader* layers[4]{};
            bool wheel_acquired = false, tuner_acquired = false;
            uint32_t layer_count = 0;
            bool eyes_acquired[2]{false, false};
            bool ui_acquired = false;

            {
                begin_commands();
                ID3D12DescriptorHeap* heaps[] = {g.srv_heap.get()};
                g.cmd->SetDescriptorHeaps(1, heaps);
                g.cmd->SetGraphicsRootSignature(g.root_signature.get());
                g.cmd->SetPipelineState(g.pipeline.get());
                g.cmd->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

                // With the eyes in their own target the game window holds only the flat menus and
                // HUD: copy it for the floating panel, then put the monitor picture together.
                // Is a menu up? The game says so (paused, no character, wants a pointer, after-fight screen).
                // Windows' own pointer is read for the log only (see menu_showing). (The mod draws no pointer of its own: the game's
                // own pointer is visible in the headset.)
                bool pointer_showing = false;
                bool game_pointer = shared().game_wants_pointer.load();
                if (separate)
                {
                    DXGI_SWAP_CHAIN_DESC scd{};
                    swapchain->GetDesc(&scd);
                    shared().window_width.store((int)scd.BufferDesc.Width);
                    shared().window_height.store((int)scd.BufferDesc.Height);
                    CURSORINFO ci{};
                    ci.cbSize = sizeof(ci);
                    RECT client{};
                    if (scd.OutputWindow && GetCursorInfo(&ci) && (ci.flags & CURSOR_SHOWING) && GetClientRect(scd.OutputWindow, &client) &&
                        client.right > 0 && client.bottom > 0)
                    {
                        POINT p = ci.ptScreenPos;
                        ScreenToClient(scd.OutputWindow, &p);
                        pointer_showing = p.x >= 0 && p.y >= 0 && p.x < client.right && p.y < client.bottom;
                    }
                }
                // The game window holds two kinds of thing. Menus are read and clicked: they go on the
                // floating panel. During play it holds only the game's HUD, which is made of
                // full-screen edge pictures (UI_HUD: pain, blood, heat, cold, waking up, the win/defeat
                // words) drawn to tint the player's whole view: on a panel they were a flat coloured
                // frame hanging in front of him. During play the panel stays away (Matthew: only a
                // menu button brings it) and the HUD picture itself is laid over both eyes, fixed to
                // the head, as flat shows it on the monitor (hud_vignette).
                // The game's weapon wheel shows the mouse pointer too (UI-only input while it is open);
                // it is shown on its own layer and cut out of everything else.
                WheelFrame wf;
                wheel_take_frame(wf);
                if (wf.open) pointer_showing = game_pointer = false;
                // The game's after-fight and death screens (the win picture, the next-fight menu) are pictures to look at, not
                // HUD: over the eyes the win picture rode on his view for the ~3 s before the next-fight menu asked for a
                // pointer (Dec 10 5:50 AM playtest, "the U1 thing popped up in my face and it followed my view").
                bool screen_widget = shared().screen_widget_up.load();
                // Windows' pointer is logged but never brings or keeps the panel: Unreal hides it only when the mouse next moves,
                // so after the next-fight menu it stayed on screen into the new fight while the game no longer wanted a pointer,
                // and the panel with its dark sheet stayed in front of him (Dec 12 8:33 AM playtest, rec 44:39, log 2714-2719:
                // "pointer showing: yes, game wants a pointer: no"). Every menu already shows by the game's own word: paused or no
                // character (menu_up), bShowMouseCursor (game_pointer), or an after-fight/death screen; in that session no panel
                // ever came up on the Windows pointer alone.
                bool menu_showing = shared().menu_up.load() || game_pointer || screen_widget;
                bool toggled = shared().ui_toggled.load();
                // The End key puts the whole flat picture on the panel during play too; a menu always brings the panel up.
                bool panel_on = menu_showing || toggled;
                bool want_ui = separate && cfg.ui_panel && panel_on;
                bool want_hud = separate && render && cfg.hud_vignette && !want_ui;
                // The panel stands where he looks when it comes up (ui_panel_at_view), and stays there (world-fixed) until
                // it goes. It used to stand at the last recenter's spot (Home, or the start of the session), wherever he
                // had turned since. Home while it is up puts it at the new recenter spot.
                {
                    std::lock_guard<std::mutex> lock(g_recenter_mutex);
                    if (!want_ui)
                        g.panel_placed = false;
                    else if (!g.panel_placed || g.panel_recenter_count != g_recenter_count)
                    {
                        float head[3];
                        float yaw = 0.0f;
                        bool at_view = g.panel_placed == false && cfg.ui_panel_at_view && have_item && head_xr_pos_yaw(item.pose, head, yaw);
                        if (at_view)
                        {
                            memcpy(g.panel_pos, head, sizeof(head));
                            g.panel_yaw = yaw;
                        }
                        else
                        {
                            memcpy(g.panel_pos, g_recenter_xr_pos, sizeof(g.panel_pos));
                            g.panel_yaw = g_recenter_xr_yaw;
                        }
                        HSVR_LOG("Panel: placed %s, heading %.0f deg (last recenter heading %.0f deg)", at_view ? "where he looks" : "at the recenter spot",
                                 g.panel_yaw * 57.29578f, g_recenter_xr_yaw * 57.29578f);
                        g.panel_placed = true;
                        g.panel_recenter_count = g_recenter_count;
                    }
                }
                float wheel_cut[4] = {0.0f, 0.0f, 0.0f, 0.0f};
                if (wf.open && (want_ui || want_hud))
                {
                    memcpy(wheel_cut, wf.crop, sizeof(wheel_cut));
                    ++g.wheel_cut_frames;
                }
                if (separate && render)
                {
                    int place = want_ui ? 2 : (want_hud ? 1 : 0);
                    if (place != g.last_flat_place)
                    {
                        g.last_flat_place = place;
                        HSVR_LOG("Panel: the game window's flat picture now goes %s (menu up %d, game pointer %d, Windows pointer %d, End key %d, wheel open %d, "
                                 "after-fight/death screen %d)",
                                 place == 2 ? "on the floating panel" : (place == 1 ? "over the eyes as the game's HUD picture" : "nowhere"), shared().menu_up.load() ? 1 : 0,
                                 game_pointer ? 1 : 0, pointer_showing ? 1 : 0, toggled ? 1 : 0, wf.open ? 1 : 0, screen_widget ? 1 : 0);
                    }
                }
                bool want_monitor = separate && cfg.mirror_window;
                bool want_wheel = separate && render && g.wheel_ok && wf.open;
                bool need_back_buffer = separate ? (want_ui || want_hud || want_monitor || want_wheel) : (render && have_item);
                bool have_back_buffer = need_back_buffer && copy_back_buffer(swapchain);

                ID3D12Resource* scene = separate ? item.scene.get() : (have_back_buffer ? g.ui_copy.get() : nullptr);
                if (!have_item) scene = nullptr;
                D3D12_GPU_DESCRIPTOR_HANDLE scene_srv{}, ui_srv{};
                bool scene_is_float = false, ui_is_float = false;
                if (scene)
                {
                    D3D12_RESOURCE_DESC sd = scene->GetDesc();
                    DXGI_FORMAT srv_format = sampling_format(sd.Format, scene_is_float);
                    if (scene != g.logged_scene)
                    {
                        g.logged_scene = scene;
                        HSVR_LOG("D3D: engine eye texture %p %llux%u format %d flags 0x%X (sampling as %d)",
                                 (void*)scene, (unsigned long long)sd.Width, sd.Height, (int)sd.Format, (unsigned)sd.Flags, (int)srv_format);
                    }
                    scene_srv = write_srv(0, scene, srv_format);
                }
                if (separate && have_back_buffer)
                {
                    ui_srv = write_srv(1, g.ui_copy.get(), sampling_format(g.ui_copy_format, ui_is_float));
                }

                // ---- eyes ----
                if (render && have_item && item.pose.valid && scene)
                {
                    D3D12_RESOURCE_DESC sd = scene->GetDesc();
                    D3D12_GPU_DESCRIPTOR_HANDLE srv = scene_srv;
                    bool is_float = scene_is_float;
                    bool decode = cfg.gamma_mode == 1 || (cfg.gamma_mode == 0 && !is_float);
                    if (!is_srgb_format(g.xr_format)) decode = false;
                    // The engine's depth of this frame (xr_depth), read as plain depth values (its stencil left out).
                    ID3D12Resource* depth = g.depth_ok && g.depth_pipeline ? item.depth.get() : nullptr;
                    D3D12_GPU_DESCRIPTOR_HANDLE depth_srv{};
                    D3D12_RESOURCE_DESC dd{};
                    float fraction = shared().resolution_fraction.load();
                    if (!(fraction > 0.05f && fraction <= 4.0f)) fraction = 1.0f;
                    if (depth)
                    {
                        dd = depth->GetDesc();
                        depth_srv = write_srv(2, depth, DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS);
                        ++g.depth_frames;
                        depth_probe_read();
                        depth_probe_record(depth);
                    }
                    else if (g.depth_ok)
                    {
                        ++g.depth_missing;
                    }
                    for (int e = 0; e < 2; ++e)
                    {
                        double x0, y0, x1, y1;
                        if (item.rect_valid[e])
                        {
                            x0 = item.rect[e][0];
                            y0 = item.rect[e][1];
                            x1 = item.rect[e][2];
                            y1 = item.rect[e][3];
                        }
                        else
                        {
                            double half = (double)sd.Width / 2.0;
                            x0 = half * e;
                            y0 = 0;
                            x1 = half * (e + 1);
                            y1 = (double)sd.Height;
                        }
                        BlitConstants c{};
                        c.uv_rect[0] = (float)(x0 / (double)sd.Width);
                        c.uv_rect[1] = (float)(y0 / (double)sd.Height);
                        c.uv_rect[2] = (float)((x1 - x0) / (double)sd.Width);
                        c.uv_rect[3] = (float)((y1 - y0) / (double)sd.Height);
                        c.params[0] = decode ? 1.0f : 0.0f;
                        c.cursor[0] = -1.0f;
                        c.cursor[1] = (std::min)(1.0f, (std::max)(0.0f, shared().blackout.load())); // the test room hides its building
                        eyes_acquired[e] = blit_to_swapchain(g.eye[e], srv, c);
                        const XrEyeRaw& eye = item.pose.eye[e];
                        if (eyes_acquired[e] && want_hud && have_back_buffer && ui_srv.ptr && g.blend_pipeline)
                        {
                            // The game's HUD picture over this eye, fixed to the head, with the game's
                            // blackout as a capped vignette (see want_hud and the shader).
                            BlitConstants h{};
                            h.params[0] = (is_srgb_format(g.xr_format) && !ui_is_float) ? 1.0f : 0.0f;
                            h.cursor[0] = -1.0f;
                            h.cursor2[0] = -1.0f;
                            // While the game's weapon wheel is open the window holds the wheel's whole screen (its
                            // backdrop too), which is the wheel's own layer, not HUD: the picture is left out then and
                            // only the blackout is drawn. Cutting just the wheel's square left the rest of that backdrop
                            // over the view with a bright hole where the wheel is (Dec 10 5:50 AM "tall rectangle").
                            if (wf.open)
                            {
                                const float all[4] = {0.0f, 0.0f, 1.0f, 1.0f};
                                memcpy(h.cut, all, sizeof(h.cut));
                            }
                            else
                                memcpy(h.cut, wheel_cut, sizeof(h.cut));
                            hud_constants(h, item.pose, cfg, e, g.ui_copy_format != DXGI_FORMAT_R10G10B10A2_UNORM);
                            g.cmd->SetPipelineState(g.blend_pipeline.get());
                            g.cmd->SetGraphicsRootDescriptorTable(0, ui_srv);
                            g.cmd->SetGraphicsRoot32BitConstants(1, sizeof(BlitConstants) / 4, &h, 0);
                            g.cmd->DrawInstanced(3, 1, 0, 0);
                            g.cmd->SetPipelineState(g.pipeline.get());
                            ++g.hud_frames;
                        }
                        if (eyes_acquired[e] && depth)
                        {
                            // This eye's rectangle of the engine's depth: the eye rectangle at the render share.
                            float r[4] = {(float)std::floor(x0 * fraction), (float)std::floor(y0 * fraction), 0.0f, 0.0f};
                            r[2] = (float)std::floor((x1 - x0) * fraction + 0.5);
                            r[3] = (float)std::floor((y1 - y0) * fraction + 0.5);
                            r[2] = (std::max)(1.0f, (std::min)(r[2], (float)dd.Width - r[0]));
                            r[3] = (std::max)(1.0f, (std::min)(r[3], (float)dd.Height - r[1]));
                            if (!g.depth_rect_logged && e == 1)
                            {
                                g.depth_rect_logged = true;
                                HSVR_LOG("Depth: engine depth %llux%u, eye rects (%g,%g %gx%g) at render share %.3f -> right eye depth rect (%g,%g %gx%g)",
                                         (unsigned long long)dd.Width, dd.Height, x0, y0, x1 - x0, y1 - y0, (double)fraction, r[0], r[1], r[2], r[3]);
                            }
                            g.cmd->SetPipelineState(g.depth_pipeline.get());
                            depth_acquired[e] = depth_to_swapchain(g.eye_depth[e], depth_srv, r);
                            g.cmd->SetPipelineState(g.pipeline.get());
                            depth_info[e].subImage.swapchain = g.eye_depth[e].handle;
                            depth_info[e].subImage.imageRect = {{0, 0}, {g.eye_depth[e].width, g.eye_depth[e].height}};
                            // Reversed, infinite depth, as the eyes' projection makes it: 0 = infinitely far, 1 = the near plane.
                            depth_info[e].minDepth = 0.0f;
                            depth_info[e].maxDepth = 1.0f;
                            depth_info[e].nearZ = FLT_MAX;
                            depth_info[e].farZ = (float)shared().depth_near_m.load();
                            if (depth_acquired[e] && g.synthesis_ok) motion_acquired[e] = motion_to_swapchain(g.eye_motion[e]);
                        }
                        views[e].pose.position = {eye.px, eye.py, eye.pz};
                        views[e].pose.orientation = {eye.qx, eye.qy, eye.qz, eye.qw};
                        views[e].fov = {eye.angle_left, eye.angle_right, eye.angle_up, eye.angle_down};
                        views[e].subImage.swapchain = g.eye[e].handle;
                        views[e].subImage.imageRect = {{0, 0}, {g.eye[e].width, g.eye[e].height}};
                    }
                    if (depth_acquired[0] && depth_acquired[1] && depth_info[0].farZ > 0.0f)
                    {
                        views[0].next = &depth_info[0];
                        views[1].next = &depth_info[1];
                        if (motion_acquired[0] && motion_acquired[1])
                        {
                            for (int e = 0; e < 2; ++e)
                            {
                                XrFrameSynthesisInfoEXT& f = synthesis[e];
                                f.type = XR_TYPE_FRAME_SYNTHESIS_INFO_EXT;
                                f.next = &depth_info[e];
                                f.layerFlags = cfg.xr_frame_synthesis_relaxed ? XR_FRAME_SYNTHESIS_INFO_REQUEST_RELAXED_FRAME_INTERVAL_BIT_EXT : 0;
                                f.motionVectorSubImage.swapchain = g.eye_motion[e].handle;
                                f.motionVectorSubImage.imageRect = {{0, 0}, {g.eye_motion[e].width, g.eye_motion[e].height}};
                                f.motionVectorScale = {1.0f, 1.0f, 1.0f, 1.0f};
                                f.motionVectorOffset = {0.0f, 0.0f, 0.0f, 0.0f};
                                f.appSpaceDeltaPose.orientation.w = 1.0f; // the game's own movement of the view is not sent yet
                                f.depthSubImage = depth_info[e].subImage;
                                f.minDepth = depth_info[e].minDepth;
                                f.maxDepth = depth_info[e].maxDepth;
                                f.nearZ = depth_info[e].nearZ;
                                f.farZ = depth_info[e].farZ;
                                views[e].next = &f;
                            }
                            ++g.synthesis_frames;
                        }
                    }
                    if (eyes_acquired[0] && eyes_acquired[1])
                    {
                        projection.space = g_local_space.load();
                        projection.viewCount = 2;
                        projection.views = views;
                        layers[layer_count++] = reinterpret_cast<const XrCompositionLayerBaseHeader*>(&projection);
                    }
                }
                else if (render)
                {
                    shared().frames_without_image.fetch_add(1);
                }

                // ---- pointing at the panel with a controller ----
                // While a menu is up, the controller's pointing ray (its aim pose) is met with the
                // panel; where it lands moves the Windows mouse pointer to that spot in the game
                // window, and the trigger is the left mouse button there (held = drag, for sliders).
                // The game's menus take only the mouse (menus_and_prompts.md), so this is how they
                // are used from VR. The right hand points unless only the left one is on the panel.
                float pointer_uv[2] = {-1.0f, -1.0f};
                {
                    static bool pressed = false;
                    static int pressed_hand = -1;
                    DXGI_SWAP_CHAIN_DESC scd{};
                    swapchain->GetDesc(&scd);
                    HWND game_window = scd.OutputWindow;
                    bool active = cfg.ui_pointer && want_ui && menu_showing && game_window && g.ui_copy_width > 0 && !ofxr_menu_busy();
                    int hit_hand = -1;
                    float hit_u = 0, hit_v = 0;
                    ControllerState cs = controllers_state();
                    if (active && cs.focused)
                    {
                        float pos0[3];
                        memcpy(pos0, g.panel_pos, sizeof(pos0));
                        float yaw = g.panel_yaw;
                        float d = (float)cfg.ui_distance_m;
                        float P[3] = {pos0[0] - d * std::sin(yaw), pos0[1] + (float)cfg.ui_height_offset_m, pos0[2] - d * std::cos(yaw)};
                        float aspect = (float)g.ui_copy_height / (float)std::max<UINT>(1, g.ui_copy_width);
                        float W = (float)cfg.ui_width_m, H = W * aspect;
                        // The quad turned by yaw about +Y: its right, up and facing (+Z) directions.
                        float right[3] = {std::cos(yaw), 0.0f, -std::sin(yaw)};
                        float up[3] = {0.0f, 1.0f, 0.0f};
                        float n[3] = {std::sin(yaw), 0.0f, std::cos(yaw)};
                        int order[2] = {1, 0};
                        for (int k = 0; k < 2 && hit_hand < 0; ++k)
                        {
                            int h = pressed ? pressed_hand : order[k]; // a held click stays with its hand
                            if (pressed && k > 0) break;
                            const HandState& hs = cs.hand[h];
                            if (!hs.aim_valid) continue;
                            const XrPoseRaw& a = hs.aim;
                            // Forward of the aim pose is its -Z.
                            float qx = a.qx, qy = a.qy, qz = a.qz, qw = a.qw;
                            float dir[3] = {-(2.0f * (qx * qz + qw * qy)), -(2.0f * (qy * qz - qw * qx)), -(1.0f - 2.0f * (qx * qx + qy * qy))};
                            float denom = dir[0] * n[0] + dir[1] * n[1] + dir[2] * n[2];
                            if (std::fabs(denom) < 1e-4f) continue;
                            float t = ((P[0] - a.px) * n[0] + (P[1] - a.py) * n[1] + (P[2] - a.pz) * n[2]) / denom;
                            if (t <= 0.0f) continue;
                            float hp[3] = {a.px + dir[0] * t - P[0], a.py + dir[1] * t - P[1], a.pz + dir[2] * t - P[2]};
                            float u = (hp[0] * right[0] + hp[1] * right[1] + hp[2] * right[2]) / W + 0.5f;
                            float v = 0.5f - (hp[0] * up[0] + hp[1] * up[1] + hp[2] * up[2]) / H;
                            if (u < 0.0f || u > 1.0f || v < 0.0f || v > 1.0f) continue;
                            hit_hand = h;
                            hit_u = u;
                            hit_v = v;
                        }
                    }
                    RECT client{};
                    if (hit_hand >= 0 && GetClientRect(game_window, &client) && client.right > 0 && client.bottom > 0)
                    {
                        POINT p{(LONG)(hit_u * client.right), (LONG)(hit_v * client.bottom)};
                        LPARAM at = MAKELPARAM(p.x, p.y);
                        POINT screen = p;
                        ClientToScreen(game_window, &screen);
                        SetCursorPos(screen.x, screen.y);
                        PostMessageW(game_window, WM_MOUSEMOVE, pressed ? MK_LBUTTON : 0, at);
                        pointer_uv[0] = hit_u;
                        pointer_uv[1] = hit_v;
                        float trig = cs.hand[hit_hand].trigger;
                        if (!pressed && trig > 0.7f)
                        {
                            pressed = true;
                            pressed_hand = hit_hand;
                            PostMessageW(game_window, WM_LBUTTONDOWN, MK_LBUTTON, at);
                            controllers_buzz(hit_hand, 0.3f);
                            HSVR_LOG("Pointer: %s hand clicks the panel at (%ld, %ld) of %ld x %ld", hit_hand == 0 ? "left" : "right", (long)p.x, (long)p.y,
                                     (long)client.right, (long)client.bottom);
                        }
                        else if (pressed && trig < 0.3f)
                        {
                            pressed = false;
                            PostMessageW(game_window, WM_LBUTTONUP, 0, at);
                        }
                    }
                    else if (pressed)
                    {
                        // Off the panel or the menu closed while held: let the button go.
                        pressed = false;
                        if (game_window) PostMessageW(game_window, WM_LBUTTONUP, 0, 0);
                    }
                }

                // ---- flat UI panel ----
                if (render && want_ui && ui_srv.ptr)
                {
                    bool is_float = ui_is_float;
                    D3D12_GPU_DESCRIPTOR_HANDLE srv = ui_srv;
                    BlitConstants c{};
                    c.uv_rect[2] = 1.0f;
                    c.uv_rect[3] = 1.0f;
                    c.params[0] = (is_srgb_format(g.xr_format) && !is_float) ? 1.0f : 0.0f;
                    c.params[1] = cfg.ui_use_alpha ? 2.0f : 1.0f;
                    c.params[2] = (float)cfg.ui_opacity_gain;
                    c.cursor[0] = -1.0f;
                    if (pointer_uv[0] >= 0.0f)
                    {
                        // Where the controller points, drawn on the panel (the game's own pointer
                        // follows, but may be hidden in some menus).
                        c.cursor[0] = pointer_uv[0];
                        c.cursor[1] = pointer_uv[1];
                        c.cursor[2] = (float)g.ui_copy_width / (float)std::max<UINT>(1, g.ui_copy_height);
                        c.cursor[3] = 0.012f;
                    }
                    // A menu (the game is paused or wants a mouse pointer): put a dark sheet behind
                    // the panel so every button can be read whatever is behind it.
                    // Not under the game's after-fight / death screens: they bring their own sheet (UI_NextFIght's Bck, black at
                    // 50%, the frozen arena showing through in flat). With the mod's 0.92 sheet as well, the next-fight menu was
                    // a solid black square in front of him (Dec 10 5:50 AM playtest: "the next fight screen is just solid black").
                    if ((game_pointer || shared().game_paused.load()) && !screen_widget) c.params[3] = (float)cfg.ui_menu_backdrop;
                    memcpy(c.cut, wheel_cut, sizeof(c.cut)); // the wheel has its own layer: never a second copy on the panel
                    ui_acquired = blit_to_swapchain(g.ui, srv, c);
                    if (ui_acquired)
                    {
                        float pos0[3];
                        memcpy(pos0, g.panel_pos, sizeof(pos0));
                        float yaw = g.panel_yaw;
                        float d = (float)cfg.ui_distance_m;
                        quad.layerFlags = XR_COMPOSITION_LAYER_BLEND_TEXTURE_SOURCE_ALPHA_BIT; // premultiplied
                        quad.space = g_local_space.load();
                        quad.eyeVisibility = XR_EYE_VISIBILITY_BOTH;
                        quad.subImage.swapchain = g.ui.handle;
                        quad.subImage.imageRect = {{0, 0}, {g.ui.width, g.ui.height}};
                        quad.pose.orientation = {0.0f, std::sin(yaw * 0.5f), 0.0f, std::cos(yaw * 0.5f)};
                        quad.pose.position = {pos0[0] - d * std::sin(yaw), pos0[1] + (float)cfg.ui_height_offset_m, pos0[2] - d * std::cos(yaw)};
                        float aspect = (float)g.ui_copy_height / (float)std::max<UINT>(1, g.ui_copy_width);
                        quad.size = {(float)cfg.ui_width_m, (float)cfg.ui_width_m * aspect};
                        layers[layer_count++] = reinterpret_cast<const XrCompositionLayerBaseHeader*>(&quad);
                    }
                }

                // ---- weapon wheel: its own layer, after the eyes and the panel, so it is over everything (a helmet too) ----
                if (want_wheel && have_back_buffer)
                {
                    wheel_acquired = draw_wheel(wf, ui_srv, ui_is_float, cfg, wheel_quad);
                    if (wheel_acquired) layers[layer_count++] = reinterpret_cast<const XrCompositionLayerBaseHeader*>(&wheel_quad);
                }
                // ---- the tuning editor: its own layer, on top ----
                if (render && g.tuner_ok)
                {
                    tuner_acquired = draw_tuner(tuner_quad);
                    if (tuner_acquired) layers[layer_count++] = reinterpret_cast<const XrCompositionLayerBaseHeader*>(&tuner_quad);
                }

                if (want_monitor && have_back_buffer) draw_monitor_picture(cfg, swapchain, have_item ? &item : nullptr, scene, scene_srv, ui_srv);

                if (separate && have_back_buffer)
                {
                    // Is the buffer the game drew into the one that was wiped after the last Present?
                    Com<ID3D12Resource> now_back;
                    if (g.wiped_buffer && current_back_buffer(swapchain, now_back))
                    {
                        ++g.wipe_checks;
                        if (now_back.get() != g.wiped_buffer) ++g.wipe_mismatches;
                    }
                    if (g_capture.pending && g_capture.want_next)
                    {
                        // Third picture of a set: the buffer that was wiped, after the game drew its menus into it.
                        g_capture.want_next = false;
                        record_capture(3, g.ui_copy.get(), g.ui_copy_state);
                        HSVR_LOG("Window: picture set %02d: the following Present drew into buffer %p (wiped was %p)", g_capture.index, (void*)now_back.get(),
                                 (void*)g.wiped_buffer);
                    }
                }
                else
                {
                    g_capture.want_next = false;
                }
                if (separate && have_back_buffer && capture_due(cfg) && (!cfg.capture_menus_only || game_pointer))
                {
                    g_capture.last_time = now_seconds();
                    record_capture(0, g.ui_copy.get(), g.ui_copy_state);
                    Com<ID3D12Resource> back;
                    bool have_back = current_back_buffer(swapchain, back);
                    if (!cfg.capture_menus_only && want_monitor && have_back)
                    {
                        record_capture(1, back.get(), D3D12_RESOURCE_STATE_PRESENT);
                    }
                    if (cfg.capture_menus_only)
                    {
                        g_capture.want_cleared = true;
                        g_capture.want_next = true;
                        g_capture.shot_buffer = have_back ? (void*)back.get() : nullptr;
                    }
                }

                end_commands();
                if (g_capture.recorded)
                {
                    g_capture.recorded = false;
                    g_capture.pending = true;
                    g_capture.fence_value = g.fence_counter;
                }
                for (int e = 0; e < 2; ++e)
                {
                    if (eyes_acquired[e]) release_swapchain(g.eye[e]);
                    if (depth_acquired[e]) release_swapchain(g.eye_depth[e]);
                    if (motion_acquired[e]) release_swapchain(g.eye_motion[e]);
                }
                if (ui_acquired) release_swapchain(g.ui);
                if (wheel_acquired) release_swapchain(g.wheel);
                if (tuner_acquired) release_swapchain(g.tuner);
            }

            if (!submit) return;
            XrFrameEndInfo fei{XR_TYPE_FRAME_END_INFO};
            fei.environmentBlendMode = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;
            fei.layerCount = layer_count;
            fei.layers = layer_count ? layers : nullptr;
            // The picture's own frame: its pose was located for the display time its game frame waited for.
            const int64_t pose_time = layer_count && fetched.fresh && item.pose.paced ? item.pose.predicted_time : 0;
            XrResult r = pace_end(fei);
            if (XR_FAILED(r)) HSVR_LOG_EVERY(5.0, "xrEndFrame failed: %s", xr_result_name(r));
            if (XR_FAILED(r) && layer_count && views[0].next)
            {
                // The runtime refused a frame that carried depth or frame synthesis: stop sending that (pictures
                // keep going) rather than lose every frame.
                if (views[0].next == &synthesis[0])
                {
                    g.synthesis_ok = false;
                    HSVR_LOG("OpenXR: the runtime refused a frame with frame synthesis (%s); frame synthesis off for this session", xr_result_name(r));
                }
                else
                {
                    g.depth_ok = false;
                    HSVR_LOG("OpenXR: the runtime refused a frame with depth (%s); depth off for this session", xr_result_name(r));
                }
            }
            if (layer_count) shared().frames_submitted.fetch_add(1);
            if (XR_FAILED(r)) return;
            {
                const int64_t half = std::max<int64_t>(frame.period, 1000000) / 2;
                std::lock_guard<std::mutex> lock(g_pace.m);
                if (pose_time == 0) ++g_pace.end_unknown;
                else if (pose_time > frame.time + half) ++g_pace.end_early; // shown before the moment it was drawn for
                else if (pose_time < frame.time - half) ++g_pace.end_late;  // shown after it
                else ++g_pace.end_same;
            }
            // A game frame that waited but whose picture never came (the engine skipped drawing it) leaves its frame
            // record in front of this picture's own: every later picture would then go out one frame early. The
            // frames up to and including this picture's own are ended here with this same picture (the layers name
            // the swapchains; the runtime shows the images released last, these), so the next picture meets its own.
            for (int extra = 0; pose_time != 0 && extra < 3; ++extra)
            {
                PaceRecord next;
                if (!pace_begun(next) || next.time > pose_time + std::max<int64_t>(next.period, 1000000) / 2) break;
                if (XR_FAILED(pace_end(fei))) break;
                std::lock_guard<std::mutex> lock(g_pace.m);
                ++g_pace.extra_ends;
            }
        }

        void log_statistics()
        {
            uint64_t dropped_game, dropped_present, reused, stale, age[5];
            size_t game_depth, present_depth, depth_min, depth_max;
            {
                std::lock_guard<std::mutex> lock(g_pipe.mutex);
                dropped_game = g_pipe.dropped_game;
                dropped_present = g_pipe.dropped_present;
                reused = g_pipe.reused_render;
                stale = g_pipe.dropped_stale;
                game_depth = g_pipe.game_queue.size();
                present_depth = g_pipe.present_queue.size();
                depth_min = g_pipe.depth_min;
                depth_max = g_pipe.depth_max;
                for (int i = 0; i < 5; ++i)
                {
                    age[i] = g_pipe.age_count[i];
                    g_pipe.age_count[i] = 0;
                }
                g_pipe.depth_min = 99;
                g_pipe.depth_max = 0;
            }
            if (depth_min > depth_max) depth_min = depth_max;
            HSVR_LOG("Stats: state %d, presents %llu, submitted %llu, without image %llu, pose queue %zu/%zu, dropped %llu/%llu, reused %llu",
                     (int)g.session_state, (unsigned long long)g.presents, (unsigned long long)shared().frames_submitted.load(),
                     (unsigned long long)shared().frames_without_image.load(), game_depth, present_depth,
                     (unsigned long long)dropped_game, (unsigned long long)dropped_present, (unsigned long long)reused);
            {
                std::lock_guard<std::mutex> lock(g_pace.m);
                Pacer& p = g_pace;
                uint64_t ends = p.end_same + p.end_early + p.end_late + p.end_unknown;
                HSVR_LOG("Pacing: game thread waited %llu frame(s) (in xrWaitFrame avg %.2f / max %.2f ms, for the frame before to begin avg %.2f / max %.2f ms), "
                         "skipped %llu; presenting thread waited %llu, helper %llu; begin failed %llu",
                         (unsigned long long)p.game_waits, p.game_waits ? p.game_wait_ms / p.game_waits : 0.0, p.game_wait_max_ms,
                         p.game_waits ? p.game_hold_ms / p.game_waits : 0.0, p.game_hold_max_ms, (unsigned long long)p.game_skips,
                         (unsigned long long)p.present_waits, (unsigned long long)p.pump_waits, (unsigned long long)p.begin_failed);
                HSVR_LOG("Pacing: %llu picture(s) out; drawn for their own display time %llu, for a later one %llu, an earlier one %llu, unknown %llu; "
                         "extra ends to catch up %llu, late pictures held back to catch up %llu (gave up %llu, late by avg %.1f ms); eyes located %.1f ms ahead of display (avg); display time minus now at xrEndFrame avg %.1f / min %.1f ms",
                         (unsigned long long)ends, (unsigned long long)p.end_same, (unsigned long long)p.end_early, (unsigned long long)p.end_late,
                         (unsigned long long)p.end_unknown, (unsigned long long)p.extra_ends, (unsigned long long)p.held_late,
                         (unsigned long long)p.hold_gave_up, p.late_offset_count ? p.late_offset_ms_sum / p.late_offset_count : 0.0, p.horizon_count ? p.horizon_ms_sum / p.horizon_count : 0.0,
                         p.end_margin_count ? p.end_margin_ms_sum / p.end_margin_count : 0.0, p.end_margin_count ? p.end_margin_min_ms : 0.0);
                p.game_waits = p.game_skips = p.present_waits = p.pump_waits = p.begin_failed = 0;
                p.game_wait_ms = p.game_wait_max_ms = p.game_hold_ms = p.game_hold_max_ms = 0.0;
                p.end_same = p.end_early = p.end_late = p.end_unknown = p.extra_ends = p.held_late = p.hold_gave_up = 0;
                p.late_offset_ms_sum = 0.0;
                p.late_offset_count = 0;
                p.horizon_ms_sum = 0.0;
                p.horizon_count = 0;
                p.end_margin_ms_sum = 0.0;
                p.end_margin_min_ms = 1e9;
                p.end_margin_count = 0;
            }
            HSVR_LOG("Panel: the game's HUD picture drawn over %llu eye picture(s), weapon wheel cut out of the HUD/panel on %llu frame(s)",
                     (unsigned long long)g.hud_frames, (unsigned long long)g.wheel_cut_frames);
            HSVR_LOG("Window: wiped %llu, checked %llu, the game drew into a different buffer than the wiped one %llu time(s)", (unsigned long long)g.wipes,
                     (unsigned long long)g.wipe_checks, (unsigned long long)g.wipe_mismatches);
            {
                std::lock_guard<std::mutex> standin_lock(g_standin_mutex);
                HSVR_LOG("Window: stand-in pictures %zu (order %s), copies into the window seen %llu, stand-ins wiped %llu, started over %llu time(s)", g_standins.size(),
                         g_standin_cycle_known ? "known" : "not known yet", (unsigned long long)g_standin_copies, (unsigned long long)g_standin_wipes,
                         (unsigned long long)g_standin_restarts);
            }
            HSVR_LOG("Window: copies into the window executed on the mod's queue %llu, on another queue %llu (kept in order with fences)",
                     (unsigned long long)g_wcopy_same_queue.load(), (unsigned long long)g_wcopy_other_queue.load());
            HSVR_LOG("Pairing: poses waiting at a Present %zu to %zu, too old and dropped %llu (all session), Presents between pose and picture 0:%llu 1:%llu 2:%llu 3:%llu 4+:%llu",
                     depth_min, depth_max, (unsigned long long)stale, (unsigned long long)age[0], (unsigned long long)age[1],
                     (unsigned long long)age[2], (unsigned long long)age[3], (unsigned long long)age[4]);
        }

        // Runs inside the game's Present call, on whichever thread presents. Returns true while VR is driving frame timing.
        bool on_present(IDXGISwapChain* swapchain)
        {
            if (!g_vr_available || g_vr_failed) return false;
            std::lock_guard<std::mutex> lock(g_present_mutex);
            if (!g.ready)
            {
                if (g.session_lost) return false;
                if (g.game_swapchain) return false; // init was tried and failed part-way
                if (!init_graphics(swapchain))
                {
                    if (g.game_swapchain)
                    {
                        HSVR_LOG("VR start-up failed; the game continues flat");
                        g_vr_failed = true;
                    }
                    return false;
                }
            }
            if (swapchain != g.game_swapchain) return false;
            ++g.presents;
            t_game_present = true;
            Config cfg = config();
            FetchedFrame fetched = fetch_frame(cfg);
            if (!g.session_lost) poll_events();
            if (log_throttle("stats", 10.0)) log_statistics();
            bool showing = g.session_running && !g.session_lost &&
                           (!cfg.idle_helper || g.session_state == XR_SESSION_STATE_VISIBLE || g.session_state == XR_SESSION_STATE_FOCUSED);
            if (!showing)
            {
                // The headset is not showing the game: finish any frame we had open, then let
                // the helper thread keep the session alive while the game runs at its own pace.
                g_game_paces.store(false);
                end_frame(swapchain, cfg, fetched, !g_pump_allowed.load() && g.session_running && !g.session_lost);
                g_pump_allowed.store(g.session_running && !g.session_lost);
                return false;
            }
            g_pump_allowed.store(false);
            if (g_pump_in_frame.load())
            {
                // The helper thread is finishing its last frame; take over on the next Present.
                end_frame(swapchain, cfg, fetched, false);
                return false;
            }
            // From here the game thread waits for each frame as it starts (vr_game_frame_start); this picture goes out
            // on the frame begun for it.
            g_game_paces.store(true);
            g_pace_stalled.store(false);
            bool begun = pace_ensure_begun(1);
            PaceRecord frame;
            if (begun && pace_begun(frame)) probe_first_view(frame.time);
            end_frame(swapchain, cfg, fetched, begun);
            return true;
        }

        // While the headset is not pacing the game (asleep, or SteamVR gone) and the engine is
        // drawing two eyes with its own frame cap off, hold the game to about the headset's rate.
        double g_next_unpaced_present = 0.0;
        void limit_unpaced_frame_rate(IDXGISwapChain* swapchain)
        {
            if (swapchain != g.game_swapchain || !shared().stereo_installed.load()) return;
            double period = (double)g_frame_period.load() / 1e9;
            if (period < 0.004 || period > 0.05) period = 1.0 / 72.0;
            double now = now_seconds();
            if (g_next_unpaced_present < now - period || g_next_unpaced_present > now + period) g_next_unpaced_present = now;
            double wait = g_next_unpaced_present - now;
            if (wait > 0.0015) Sleep((DWORD)(wait * 1000.0));
            g_next_unpaced_present += period;
        }

        // Who presents the game window: the game itself, or an add-on that sits between the game
        // and the window (the frame generation parts of FSR and DLSS replace the window's
        // pictures with their own and copy them over at the Present). Written when it changes.
        void log_present_caller(void* return_address, IDXGISwapChain* swapchain)
        {
            static HMODULE last_module = nullptr;
            static int lines_left = 6;
            HMODULE module = nullptr;
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)return_address, &module);
            if (lines_left <= 0 || (module == last_module && lines_left < 6)) return;
            last_module = module;
            --lines_left;
            wchar_t path[MAX_PATH] = L"?";
            if (module) GetModuleFileNameW(module, path, MAX_PATH);
            const wchar_t* name = wcsrchr(path, L'\\');
            name = name ? name + 1 : path;
            static const wchar_t* const add_ons[] = {L"amd_fidelityfx_framegeneration_dx12.dll", L"amd_fidelityfx_dx12.dll", L"sl.interposer.dll", L"sl.dlss_g.dll", L"sl.common.dll",
                                                     L"nvngx_dlssg.dll"};
            std::string loaded;
            for (const wchar_t* add_on : add_ons)
            {
                if (!GetModuleHandleW(add_on)) continue;
                if (!loaded.empty()) loaded += ", ";
                for (const wchar_t* c = add_on; *c; ++c) loaded += (char)*c;
            }
            HSVR_LOG("Window: the Present of swap chain %p is called from %ls; frame generation add-ons loaded: %s", (void*)swapchain, name,
                     loaded.empty() ? "none" : loaded.c_str());
        }

        HRESULT STDMETHODCALLTYPE hooked_present(IDXGISwapChain* self, UINT sync_interval, UINT flags)
        {
            log_present_caller(HSVR_RETURN_ADDRESS(), self);
            if (t_in_present || (flags & DXGI_PRESENT_TEST)) return g_original_present(self, sync_interval, flags);
            t_in_present = true;
            bool vr_paced = on_present(self);
            if (!vr_paced) limit_unpaced_frame_rate(self);
            HRESULT hr = g_original_present(self, vr_paced ? 0 : sync_interval, flags);
            if (SUCCEEDED(hr)) clear_next_window_buffer(self);
            if (t_game_present)
            {
                t_game_present = false;
                g_presents_done.fetch_add(1);
            }
            t_in_present = false;
            return hr;
        }

        HRESULT STDMETHODCALLTYPE hooked_present1(IDXGISwapChain1* self, UINT sync_interval, UINT flags, const DXGI_PRESENT_PARAMETERS* params)
        {
            log_present_caller(HSVR_RETURN_ADDRESS(), self);
            if (t_in_present || (flags & DXGI_PRESENT_TEST)) return g_original_present1(self, sync_interval, flags, params);
            t_in_present = true;
            bool vr_paced = on_present(self);
            if (!vr_paced) limit_unpaced_frame_rate(self);
            HRESULT hr = g_original_present1(self, vr_paced ? 0 : sync_interval, flags, params);
            if (SUCCEEDED(hr)) clear_next_window_buffer(self);
            if (t_game_present)
            {
                t_game_present = false;
                g_presents_done.fetch_add(1);
            }
            t_in_present = false;
            return hr;
        }

        // Swaps one entry of a function table. The original is stored first, because the game may
        // call through the table on another thread the moment the new entry is written.
        template <typename Fn>
        bool patch_vtable_slot(void** vtable, int index, void* replacement, Fn& original)
        {
            DWORD old_protect = 0;
            if (!VirtualProtect(&vtable[index], sizeof(void*), PAGE_READWRITE, &old_protect)) return false;
            original = reinterpret_cast<Fn>(vtable[index]);
            vtable[index] = replacement;
            VirtualProtect(&vtable[index], sizeof(void*), old_protect, &old_protect);
            return true;
        }

        // Creates a throwaway swap chain only to learn where DXGI keeps Present, then patches those slots.
        void install_hook_thread()
        {
            using CreateFactoryFn = HRESULT(WINAPI*)(REFIID, void**);
            using CreateDeviceFn = HRESULT(WINAPI*)(IUnknown*, D3D_FEATURE_LEVEL, REFIID, void**);
            auto create_factory = module_function<CreateFactoryFn>(L"dxgi.dll", "CreateDXGIFactory1");
            auto create_device = module_function<CreateDeviceFn>(L"d3d12.dll", "D3D12CreateDevice");
            if (!create_factory || !create_device)
            {
                HSVR_LOG("Hook: DXGI or D3D12 not available");
                return;
            }
            WNDCLASSEXW wc{};
            wc.cbSize = sizeof(wc);
            wc.lpfnWndProc = DefWindowProcW;
            wc.hInstance = GetModuleHandleW(nullptr);
            wc.lpszClassName = L"HalfSwordVRProbeWindow";
            RegisterClassExW(&wc);
            HWND window = CreateWindowExW(0, wc.lpszClassName, L"", WS_OVERLAPPEDWINDOW, 0, 0, 64, 64, nullptr, nullptr, wc.hInstance, nullptr);
            if (!window)
            {
                HSVR_LOG("Hook: could not create the probe window");
                return;
            }
            bool ok = false;
            {
                Com<IDXGIFactory2> factory;
                Com<ID3D12Device> device;
                Com<ID3D12CommandQueue> queue;
                Com<IDXGISwapChain1> swapchain;
                HRESULT hr = create_factory(IID_PPV_ARGS(factory.put()));
                if (SUCCEEDED(hr)) hr = create_device(nullptr, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(device.put()));
                if (SUCCEEDED(hr))
                {
                    D3D12_COMMAND_QUEUE_DESC qd{};
                    qd.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
                    hr = device->CreateCommandQueue(&qd, IID_PPV_ARGS(queue.put()));
                }
                if (SUCCEEDED(hr))
                {
                    DXGI_SWAP_CHAIN_DESC1 sd{};
                    sd.Width = 64;
                    sd.Height = 64;
                    sd.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
                    sd.SampleDesc.Count = 1;
                    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
                    sd.BufferCount = 2;
                    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
                    hr = factory->CreateSwapChainForHwnd(queue.get(), window, &sd, nullptr, nullptr, swapchain.put());
                }
                if (SUCCEEDED(hr) && swapchain)
                {
                    void** vtable = *reinterpret_cast<void***>(swapchain.get());
                    // ID3D12CommandQueue::ExecuteCommandLists is slot 10 of the queue's function table.
                    void** queue_vtable = *reinterpret_cast<void***>(queue.get());
                    ok = patch_vtable_slot(queue_vtable, 10, reinterpret_cast<void*>(&hooked_execute), g_original_execute);
                    if (!ok) HSVR_LOG("Hook: could not hook the command queue");
                    ok = ok && patch_vtable_slot(vtable, 8, reinterpret_cast<void*>(&hooked_present), g_original_present);
                    if (ok) patch_vtable_slot(vtable, 22, reinterpret_cast<void*>(&hooked_present1), g_original_present1);
                }
                else
                {
                    HSVR_LOG("Hook: probe swap chain failed 0x%08X", (unsigned)hr);
                }
            }
            DestroyWindow(window);
            UnregisterClassW(wc.lpszClassName, wc.hInstance);
            HSVR_LOG(ok ? "Hook: Present and the command queue hooked" : "Hook: could not hook Present");
        }
    } // namespace

    bool vr_start()
    {
        Config cfg = config();
        if (!cfg.enabled)
        {
            HSVR_LOG("VR is switched off in HalfSwordVR.ini (enabled=0)");
            return false;
        }
        if (cfg.dev_fake_headset)
        {
            g_fake_headset = true;
            shared().eye_width.store(1280);
            shared().eye_height.store(1280);
            FramePose pose;
            fake_pose(pose);
            {
                std::lock_guard<std::mutex> lock(g_pipe.mutex);
                g_pipe.last_latched = pose;
            }
            shared().xr_ready.store(true);
            HSVR_LOG("TEST MODE: pretend headset (dev_fake_headset=1). No SteamVR is used; both eye views show in the game window.");
            return true;
        }
        // Decided once, here, before anything of OpenXR is loaded: opening an OpenXR instance is what
        // starts SteamVR when it is closed (the game itself has no XR plugin).
        if (cfg.vr_auto != 0 && cfg.require_steamvr_running)
        {
            std::string found;
            const std::string& list = cfg.vr_auto_processes;
            size_t start = 0;
            while (found.empty())
            {
                size_t comma = list.find(',', start);
                std::string name = list.substr(start, comma == std::string::npos ? std::string::npos : comma - start);
                size_t a = name.find_first_not_of(" \t"), b = name.find_last_not_of(" \t");
                if (a != std::string::npos)
                {
                    name = name.substr(a, b - a + 1);
                    std::wstring wide(name.begin(), name.end());
                    if (process_running(wide.c_str())) found = name;
                }
                if (comma == std::string::npos) break;
                start = comma + 1;
            }
            if (found.empty())
            {
                HSVR_LOG("SteamVR is not running (none of %s), so the game starts flat and the mod stays off this session "
                         "(vr_auto=1). Start SteamVR before the game to play in VR.", list.c_str());
                return false;
            }
            HSVR_LOG("SteamVR is running (%s), so the game starts in VR (vr_auto=1)", found.c_str());
        }
        else
        {
            HSVR_LOG("vr_auto=0: starting VR whether or not SteamVR is running (OpenXR opens SteamVR if it is closed)");
        }
        xr_set_bundled_layers(cfg.xr_bundled_layers);
        if (!xr_load_runtime(xr, cfg.xr_api_layers, cfg.xr_api_layers_skip)) return false;

        std::vector<std::string> offered_extensions;
        if (xr.EnumerateInstanceExtensionProperties)
        {
            uint32_t count = 0;
            xr.EnumerateInstanceExtensionProperties(nullptr, 0, &count, nullptr);
            std::vector<XrExtensionProperties> exts(count, {XR_TYPE_EXTENSION_PROPERTIES});
            xr.EnumerateInstanceExtensionProperties(nullptr, count, &count, exts.data());
            bool has_d3d12 = false;
            for (auto& e : exts)
            {
                if (strcmp(e.extensionName, XR_KHR_D3D12_ENABLE_EXTENSION_NAME) == 0) has_d3d12 = true;
                offered_extensions.push_back(e.extensionName);
            }
            std::string all;
            for (const std::string& n : offered_extensions) all += (all.empty() ? "" : " ") + n;
            HSVR_LOG("OpenXR: runtime offers %zu extensions: %s", offered_extensions.size(), all.c_str());
            if (!has_d3d12)
            {
                HSVR_LOG("OpenXR: runtime does not offer Direct3D 12 support");
                return false;
            }
        }

        std::vector<const char*> extensions = {XR_KHR_D3D12_ENABLE_EXTENSION_NAME};
        for (const char* e : controllers_wanted_extensions(offered_extensions)) extensions.push_back(e);
        g_xr_depth_extension = false;
        if (cfg.xr_depth && std::find(offered_extensions.begin(), offered_extensions.end(), std::string(XR_KHR_COMPOSITION_LAYER_DEPTH_EXTENSION_NAME)) != offered_extensions.end())
        {
            extensions.push_back(XR_KHR_COMPOSITION_LAYER_DEPTH_EXTENSION_NAME);
            g_xr_depth_extension = true;
        }
        // The runtime's clock, for the pacing statistics only (how far ahead the eyes are located).
        bool qpc_time_extension = std::find(offered_extensions.begin(), offered_extensions.end(),
                                            std::string(XR_KHR_WIN32_CONVERT_PERFORMANCE_COUNTER_TIME_EXTENSION_NAME)) != offered_extensions.end();
        if (qpc_time_extension) extensions.push_back(XR_KHR_WIN32_CONVERT_PERFORMANCE_COUNTER_TIME_EXTENSION_NAME);
        g_xr_synthesis_extension = false;
        bool synthesis_offered =
                std::find(offered_extensions.begin(), offered_extensions.end(), std::string(XR_EXT_FRAME_SYNTHESIS_EXTENSION_NAME)) != offered_extensions.end();
        // OFXR-Bridge makes the in-between frames itself and asks for the runtime's own smoothing to be off.
        bool frame_gen_layer = xr_layer_loaded("XR_APILAYER_OFXRBridge");
        if (frame_gen_layer) HSVR_LOG("OpenXR: OFXR-Bridge frame generation is loaded; SteamVR's frame synthesis is not asked for");
        if (g_xr_depth_extension && cfg.xr_frame_synthesis && synthesis_offered && !frame_gen_layer)
        {
            extensions.push_back(XR_EXT_FRAME_SYNTHESIS_EXTENSION_NAME);
            g_xr_synthesis_extension = true;
        }
        HSVR_LOG("OpenXR: depth with each frame %s; frame synthesis (SteamVR's spacewarp) %s", g_xr_depth_extension ? "on" : "off",
                 g_xr_synthesis_extension ? "on" : (synthesis_offered ? "offered, switched off (xr_frame_synthesis / xr_depth)" : "not offered by the runtime"));
        XrInstanceCreateInfo ici{XR_TYPE_INSTANCE_CREATE_INFO};
        strncpy(ici.applicationInfo.applicationName, "Half Sword VR", XR_MAX_APPLICATION_NAME_SIZE - 1);
        ici.applicationInfo.applicationVersion = 1;
        strncpy(ici.applicationInfo.engineName, "HalfSwordVR mod", XR_MAX_ENGINE_NAME_SIZE - 1);
        ici.applicationInfo.apiVersion = XR_MAKE_VERSION(1, 0, 0);
        ici.enabledExtensionCount = (uint32_t)extensions.size();
        ici.enabledExtensionNames = extensions.data();
        XrResult r = xr.CreateInstance(&ici, &g_instance);
        if (XR_FAILED(r))
        {
            HSVR_LOG("OpenXR: xrCreateInstance failed (%d)", (int)r);
            return false;
        }
        if (!xr_resolve_functions(xr, g_instance)) return false;
        g_xr_qpc_to_time = nullptr;
        if (qpc_time_extension)
            xr.GetInstanceProcAddr(g_instance, "xrConvertWin32PerformanceCounterToTimeKHR", reinterpret_cast<PFN_xrVoidFunction*>(&g_xr_qpc_to_time));

        XrInstanceProperties ip{XR_TYPE_INSTANCE_PROPERTIES};
        if (XR_SUCCEEDED(xr.GetInstanceProperties(g_instance, &ip)))
        {
            HSVR_LOG("OpenXR: runtime %s %u.%u.%u", ip.runtimeName, (unsigned)XR_VERSION_MAJOR(ip.runtimeVersion),
                     (unsigned)XR_VERSION_MINOR(ip.runtimeVersion), (unsigned)XR_VERSION_PATCH(ip.runtimeVersion));
        }
        XrSystemGetInfo sgi{XR_TYPE_SYSTEM_GET_INFO};
        sgi.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
        r = xr.GetSystem(g_instance, &sgi, &g_system);
        if (XR_FAILED(r))
        {
            HSVR_LOG("OpenXR: no headset found (%s). Is the headset connected to SteamVR?", xr_result_name(r));
            return false;
        }
        XrSystemProperties sp{XR_TYPE_SYSTEM_PROPERTIES};
        XrSystemHandTrackingPropertiesEXT hand_props{XR_TYPE_SYSTEM_HAND_TRACKING_PROPERTIES_EXT};
        if (extensions.size() > 1) sp.next = &hand_props;
        if (XR_SUCCEEDED(xr.GetSystemProperties(g_instance, g_system, &sp))) HSVR_LOG("OpenXR: headset %s", sp.systemName);
        controllers_system_hand_tracking(extensions.size() > 1 && hand_props.supportsHandTracking);
        controllers_create(xr, g_instance);

        uint32_t view_count = 0;
        xr.EnumerateViewConfigurationViews(g_instance, g_system, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, 0, &view_count, nullptr);
        std::vector<XrViewConfigurationView> views(view_count, {XR_TYPE_VIEW_CONFIGURATION_VIEW});
        std::vector<XrFrameSynthesisConfigViewEXT> synthesis_views(view_count, {XR_TYPE_FRAME_SYNTHESIS_CONFIG_VIEW_EXT});
        if (g_xr_synthesis_extension)
            for (uint32_t i = 0; i < view_count; ++i) views[i].next = &synthesis_views[i];
        r = xr.EnumerateViewConfigurationViews(g_instance, g_system, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, view_count, &view_count, views.data());
        if (XR_SUCCEEDED(r) && g_xr_synthesis_extension && view_count >= 1)
        {
            g_mv_width = synthesis_views[0].recommendedMotionVectorImageRectWidth;
            g_mv_height = synthesis_views[0].recommendedMotionVectorImageRectHeight;
            HSVR_LOG("OpenXR: frame synthesis wants %ux%u motion vectors per eye", g_mv_width, g_mv_height);
        }
        if (XR_FAILED(r) || view_count < 2)
        {
            HSVR_LOG("OpenXR: could not read the headset's view sizes (%s)", xr_result_name(r));
            return false;
        }
        int rec_w = (int)views[0].recommendedImageRectWidth;
        int rec_h = (int)views[0].recommendedImageRectHeight;
        // Multiples of 8 keep the engine's scene buffers aligned with what we ask for.
        int w = std::max(256, ((int)(rec_w * cfg.render_scale) + 4) / 8 * 8);
        int h = std::max(256, ((int)(rec_h * cfg.render_scale) + 4) / 8 * 8);
        w = std::min<int>(w, (int)views[0].maxImageRectWidth / 8 * 8);
        h = std::min<int>(h, (int)views[0].maxImageRectHeight / 8 * 8);
        shared().eye_width.store(w);
        shared().eye_height.store(h);
        HSVR_LOG("OpenXR: headset recommends %dx%d per eye; rendering %dx%d per eye (render_scale %.2f)", rec_w, rec_h, w, h, cfg.render_scale);
        g_vr_available = true;
        return true;
    }

    void vr_install_present_hook()
    {
        if (g_fake_headset) return;
        std::thread(install_hook_thread).detach();
    }

    void vr_game_frame_start()
    {
        if (g_fake_headset || !g_vr_available || !shared().xr_running.load()) return;
        // The frame the game is starting will be shown at the display time this wait returns (see the pacing
        // notes at Pacer). Without a wait (the headset not showing the game, or Presents stalled), two periods
        // after the newest frame waited for (the depth of the engine's pipeline).
        int64_t period = g_frame_period.load();
        PaceRecord rec;
        bool waited = false;
        if (g_game_paces.load() && !g_pace_stalled.load())
        {
            // Hold for the frame before to be begun no longer than this: past it the Presents have stopped.
            waited = pace_wait(0, 100.0, &rec);
            if (!waited)
            {
                g_pace_stalled.store(true);
                std::lock_guard<std::mutex> lock(g_pace.m);
                ++g_pace.game_skips;
            }
        }
        XrTime time;
        if (waited) time = rec.time;
        else
        {
            std::lock_guard<std::mutex> lock(g_pace.m);
            time = g_pace.last_time + 2 * period;
        }
        g_game_frame_time.store(time);
        g_game_frame_waited.store(waited);
        // The controllers (the hands the game drives Willie's arms to this frame) for the same moment.
        FramePose head_pose;
        {
            std::lock_guard<std::mutex> lock(g_pipe.mutex);
            head_pose = g_pipe.last_latched;
        }
        bool located = locate_views(time, head_pose);
        XrPoseRaw head;
        if (located)
        {
            const XrEyeRaw& a = head_pose.eye[0];
            const XrEyeRaw& b = head_pose.eye[1];
            head.px = (a.px + b.px) * 0.5f;
            head.py = (a.py + b.py) * 0.5f;
            head.pz = (a.pz + b.pz) * 0.5f;
            head.qx = a.qx;
            head.qy = a.qy;
            head.qz = a.qz;
            head.qw = a.qw;
        }
        controllers_update(xr, g_session.load(), g_local_space.load(), time, located ? &head : nullptr);
    }

    bool vr_latch_frame_pose(FramePose& out)
    {
        FramePose pose;
        {
            std::lock_guard<std::mutex> lock(g_pipe.mutex);
            pose = g_pipe.last_latched;
        }
        if (g_fake_headset)
        {
            fake_pose(pose);
        }
        else if (shared().xr_running.load())
        {
            // The eyes for this game frame's own display time (vr_game_frame_start), located again now, late in the
            // frame, with the newest tracking: the same moment, a fresher prediction (as Unreal's OpenXR does).
            XrTime time = g_game_frame_time.load();
            if (time == 0) time = g_frame_time.load() + 2 * g_frame_period.load();
            pose.paced = locate_views(time, pose) && g_game_frame_waited.load();
            XrTime now = xr_now();
            if (now > 0 && g_game_frame_waited.load())
            {
                std::lock_guard<std::mutex> lock(g_pace.m);
                g_pace.horizon_ms_sum += (double)(time - now) / 1e6;
                ++g_pace.horizon_count;
            }
        }
        if (!pose.valid) return false;
        {
            std::lock_guard<std::mutex> lock(g_pipe.mutex);
            pose.sequence = ++g_pipe.sequence;
            pose.presents_done = g_presents_done.load();
            g_pipe.last_latched = pose;
            g_pipe.game_queue.push_back(pose);
            while (g_pipe.game_queue.size() > (g_fake_headset ? 1u : 8u))
            {
                g_pipe.game_queue.pop_front();
                ++g_pipe.dropped_game;
            }
        }
        out = pose;
        return true;
    }

    Recenter vr_recenter()
    {
        std::lock_guard<std::mutex> lock(g_recenter_mutex);
        return g_recenter;
    }

    bool head_xr_pos_yaw(const FramePose& pose, float pos[3], float& xr_yaw)
    {
        if (!pose.valid) return false;
        const XrEyeRaw& a = pose.eye[0];
        const XrEyeRaw& b = pose.eye[1];
        pos[0] = (a.px + b.px) * 0.5f, pos[1] = (a.py + b.py) * 0.5f, pos[2] = (a.pz + b.pz) * 0.5f;
        Quat q = xr_to_ue_rotation(a.qx, a.qy, a.qz, a.qw);
        // Heading in OpenXR terms: angle about +Y, positive to the left.
        Vec3 fwd_ue = q.rotate({1, 0, 0}); // Unreal forward = OpenXR -Z, Unreal right = OpenXR +X
        xr_yaw = (float)std::atan2(-fwd_ue.y, fwd_ue.x);
        return true;
    }

    void vr_set_recenter_from(const FramePose& pose)
    {
        float head[3];
        float xr_yaw = 0.0f;
        if (!head_xr_pos_yaw(pose, head, xr_yaw)) return;
        const XrEyeRaw& a = pose.eye[0];
        float cx = head[0], cy = head[1], cz = head[2];
        Quat q = xr_to_ue_rotation(a.qx, a.qy, a.qz, a.qw);
        std::lock_guard<std::mutex> lock(g_recenter_mutex);
        ++g_recenter_count;
        g_recenter.valid = true;
        g_recenter.position_cm = xr_to_ue_position(cx, cy, cz, 100.0);
        g_recenter.yaw_deg = quat_yaw_deg(q);
        g_recenter_xr_pos[0] = cx;
        g_recenter_xr_pos[1] = cy;
        g_recenter_xr_pos[2] = cz;
        g_recenter_xr_yaw = xr_yaw;
        HSVR_LOG("Recentered: head at (%.2f, %.2f, %.2f) m, heading %.0f deg", cx, cy, cz, g_recenter.yaw_deg);
    }

    // Your standing height (view_height_from_standing). The recenter's head height is what "standing straight" means
    // (his standing eye height), and it was taken wherever your head happened to be: the automatic recenter runs when the
    // headset session starts, on the splash screen (Dec 13: 13 cm under where he stood all evening, so his eyes sat 13 cm
    // over Willie's and his legs could not reach the floor). Here the highest height you hold steady and level for
    // view_height_hold_s becomes the recenter's height, eased in. Only ever up: a crouch, a bow or a sit is never taken.
    void vr_recenter_follow_standing(const FramePose& pose, double now)
    {
        static double since = -1.0, lo = 0.0, hi = 0.0, target = 0.0, base = 0.0, last_t = -1.0;
        static int seen_count = -1;
        const Config cfg = config();
        const double dt = last_t > 0.0 ? (std::min)(0.1, (std::max)(0.0, now - last_t)) : 0.0;
        last_t = now;
        if (!cfg.view_height_from_standing) return;
        float head[3];
        float xr_yaw = 0.0f;
        if (!head_xr_pos_yaw(pose, head, xr_yaw)) return;
        const XrEyeRaw& a = pose.eye[0];
        const Vec3 fwd = xr_to_ue_rotation(a.qx, a.qy, a.qz, a.qw).rotate({1, 0, 0});
        const double pitch_deg = std::asin((std::max)(-1.0, (std::min)(1.0, fwd.z))) * 57.29578;
        std::lock_guard<std::mutex> lock(g_recenter_mutex);
        if (!g_recenter.valid) return;
        if (seen_count != g_recenter_count)
        {
            // A new recenter (start or Home) is taken as it is; standing taller than it raises it again.
            seen_count = g_recenter_count;
            target = base = g_recenter_xr_pos[1];
            since = -1.0;
        }
        const double y = head[1];
        const double steady_m = (std::max)(0.002, cfg.view_height_steady_cm * 0.01);
        if (std::fabs(pitch_deg) > cfg.view_height_level_deg || y <= target + 0.5 * steady_m) since = -1.0;
        else if (since < 0.0 || (std::max)(hi, y) - (std::min)(lo, y) > steady_m)
            since = now, lo = hi = y;
        else
        {
            lo = (std::min)(lo, y), hi = (std::max)(hi, y);
            if (now - since >= cfg.view_height_hold_s)
            {
                HSVR_LOG("View height: you stood %.1f cm taller than the standing height (head held within %.1f cm, looking %+.0f deg, for %.1f s): "
                         "that is your standing height now (his standing eyes), eased in at %.0f cm/s",
                         (lo - target) * 100.0, (hi - lo) * 100.0, pitch_deg, now - since, cfg.view_height_ease_cms);
                target = lo; // the lowest of the steady stretch: a short rise onto the toes inside it is not taken
                since = -1.0;
            }
        }
        const double was = g_recenter_xr_pos[1];
        if (target > was)
        {
            const double step = (std::max)(0.001, cfg.view_height_ease_cms * 0.01) * dt;
            const double now_y = (std::min)(target, was + step);
            g_recenter_xr_pos[1] = (float)now_y;
            g_recenter.position_cm = xr_to_ue_position(g_recenter_xr_pos[0], g_recenter_xr_pos[1], g_recenter_xr_pos[2], 100.0);
            if (now_y >= target)
                HSVR_LOG("View height: standing height in now, %.1f cm over the recenter's", (now_y - base) * 100.0);
        }
    }

    void vr_render_thread_view_rect(int view_index, int min_x, int min_y, int max_x, int max_y)
    {
        if (view_index < 0 || view_index > 1) return;
        std::lock_guard<std::mutex> lock(g_pipe.mutex);
        if (!g_pipe.separate_mode) return;
        if (!g_pipe.rects_started)
        {
            g_pipe.rects_started = true;
            g_pipe.rect_valid[0] = g_pipe.rect_valid[1] = false;
        }
        g_pipe.rect[view_index][0] = min_x;
        g_pipe.rect[view_index][1] = min_y;
        g_pipe.rect[view_index][2] = max_x;
        g_pipe.rect[view_index][3] = max_y;
        g_pipe.rect_valid[view_index] = max_x > min_x && max_y > min_y;
    }

    // The pose is not attached here: the presenting thread pairs it (see take_pose_for_present).
    void vr_render_thread_frame_done(ID3D12Resource* scene)
    {
        std::lock_guard<std::mutex> lock(g_pipe.mutex);
        if (!g_pipe.rects_started) g_pipe.rect_valid[0] = g_pipe.rect_valid[1] = false; // no per-view callback this frame
        g_pipe.rects_started = false;
        PresentItem item;
        for (int e = 0; e < 2; ++e)
        {
            item.rect_valid[e] = g_pipe.rect_valid[e];
            for (int k = 0; k < 4; ++k) item.rect[e][k] = g_pipe.rect[e][k];
        }
        item.scene.assign(scene);
        if (g_fake_headset && scene && !g_depth_device.load() && config().dev_fake_depth && config().xr_depth)
        {
            // Depth hand-over test without a headset: the engine's own device, from its eye texture.
            static Com<ID3D12Device> fake_device;
            if (SUCCEEDED(scene->GetDevice(IID_PPV_ARGS(fake_device.put())))) g_depth_device.store(fake_device.get());
            HSVR_LOG("TEST MODE: depth hand-over without a headset (dev_fake_depth=1)");
        }
        {
            // The engine drew this frame's depth into the mod's texture only if it was handed out for it.
            std::lock_guard<std::mutex> depth_lock(g_depth_mutex);
            if (g_depth_given) item.depth.assign(g_depth.resource.get());
            g_depth_given = false;
        }
        g_pipe.present_queue.push_back(std::move(item));
        while (g_pipe.present_queue.size() > 4)
        {
            g_pipe.present_queue.pop_front();
            ++g_pipe.dropped_present;
        }
    }

    bool vr_render_thread_depth_texture(uint32_t width, uint32_t height, uint8_t pixel_format, uint32_t samples, void* out_targetable,
                                        void* out_shader_resource)
    {
        ID3D12Device* device = g_depth_device.load();
        if (!device || !config().xr_depth || !out_targetable || !out_shader_resource) return false;
        void** targetable = static_cast<void**>(out_targetable);
        void** shader_resource = static_cast<void**>(out_shader_resource);
        std::lock_guard<std::mutex> lock(g_depth_mutex);
        // The engine asks for depth-stencil (PF_DepthStencil = 11), one sample, into empty slots. Anything else stays the engine's.
        constexpr uint8_t kPixelFormatDepthStencil = 11;
        if (pixel_format != kPixelFormatDepthStencil || samples != 1 || *targetable || *shader_resource || width == 0 || height == 0)
        {
            if (!g_depth_refused_logged)
            {
                g_depth_refused_logged = true;
                HSVR_LOG("Depth: the engine asked for %ux%u format %u, %u samples, slots %p/%p; left to the engine", width, height, (unsigned)pixel_format,
                         samples, *targetable, *shader_resource);
            }
            return false;
        }
        if (!engine_rhi_ready()) return false;
        if (!g_depth.engine || g_depth.width != width || g_depth.height != height)
        {
            // Depth 32-bit float + 8-bit stencil, the engine's own layout for scene depth; made ready for depth
            // writes with the engine's far-depth clear (0, reversed depth), as the engine makes its own.
            D3D12_HEAP_PROPERTIES heap{};
            heap.Type = D3D12_HEAP_TYPE_DEFAULT;
            D3D12_RESOURCE_DESC desc{};
            desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
            desc.Width = width;
            desc.Height = height;
            desc.DepthOrArraySize = 1;
            desc.MipLevels = 1;
            desc.Format = DXGI_FORMAT_R32G8X24_TYPELESS;
            desc.SampleDesc.Count = 1;
            desc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
            desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;
            D3D12_CLEAR_VALUE clear{};
            clear.Format = DXGI_FORMAT_D32_FLOAT_S8X24_UINT;
            clear.DepthStencil.Depth = 0.0f;
            clear.DepthStencil.Stencil = 0;
            Com<ID3D12Resource> resource;
            HRESULT hr = device->CreateCommittedResource(&heap, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_DEPTH_WRITE, &clear,
                                                         IID_PPV_ARGS(resource.put()));
            if (FAILED(hr) || !resource)
            {
                HSVR_LOG_EVERY(10.0, "Depth: making a %ux%u depth texture failed 0x%08X; the engine keeps its own", width, height, (unsigned)hr);
                return false;
            }
            resource->SetName(L"HalfSwordVR eye depth");
            // Engine flags: depth-stencil target, shader resource, input attachment read (what the engine asked for).
            constexpr uint64_t kDepthTextureFlags = 0x4 | 0x8 | 0x200;
            void* engine = engine_wrap_texture(resource.get(), kPixelFormatDepthStencil, kDepthTextureFlags, true);
            if (!engine)
            {
                HSVR_LOG_EVERY(10.0, "Depth: the engine would not take the mod's %ux%u depth texture; it keeps its own", width, height);
                return false;
            }
            if (g_depth.engine) g_depth_old.push_back(std::move(g_depth));
            g_depth = EyeDepthTexture{};
            g_depth.resource = std::move(resource);
            g_depth.engine = engine;
            g_depth.width = width;
            g_depth.height = height;
            g_depth_made.fetch_add(1);
            HSVR_LOG("Depth: the engine draws the eyes' depth into the mod's %ux%u texture (engine texture %p; %zu earlier size(s) kept)", width, height,
                     engine, g_depth_old.size());
        }
        // Each slot gets its own engine reference, as a copy of the engine's own pointer would.
        engine_rhi_add_ref(g_depth.engine);
        *targetable = g_depth.engine;
        engine_rhi_add_ref(g_depth.engine);
        *shader_resource = g_depth.engine;
        g_depth_given = true;
        g_depth_handed.fetch_add(1);
        return true;
    }

    uint64_t vr_depth_handed()
    {
        return g_depth_handed.load();
    }

    uint64_t vr_depth_textures()
    {
        return g_depth_made.load();
    }

    void vr_set_separate_target_mode(bool separate)
    {
        std::lock_guard<std::mutex> lock(g_pipe.mutex);
        g_pipe.separate_mode = separate;
        g_pipe.present_queue.clear();
        g_pipe.rects_started = false;
    }

    void vr_render_thread_target_reset()
    {
        std::lock_guard<std::mutex> lock(g_pipe.mutex);
        g_pipe.present_queue.clear();
        g_pipe.rects_started = false;
    }
} // namespace hsvr
