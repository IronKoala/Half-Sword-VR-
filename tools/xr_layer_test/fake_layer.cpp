// Stand-in OpenXR API layer for the loader self-test (built once per LAYER_NAME). It passes
// xrCreateInstance down the chain the way a real layer does and prints when xrEndFrame goes through it.
#include <windows.h>
#include <cstring>
#include <openxr/openxr.h>
#include <openxr/openxr_loader_negotiation.h>

// Appends "<who>:<what>" to the XRLT_TRACE variable so the test can read the order calls went through.
static void trace(const char* who, const char* what)
{
    char buf[4096] = {};
    GetEnvironmentVariableA("XRLT_TRACE", buf, sizeof(buf) - 256);
    strcat(buf, buf[0] ? " " : "");
    strcat(buf, who);
    strcat(buf, ":");
    strcat(buf, what);
    SetEnvironmentVariableA("XRLT_TRACE", buf);
}

#ifndef LAYER_NAME
#define LAYER_NAME "XR_APILAYER_test_a"
#endif

static PFN_xrGetInstanceProcAddr g_next_gipa = nullptr;
static PFN_xrEndFrame g_next_end_frame = nullptr;

static XrResult XRAPI_PTR layer_end_frame(XrSession session, const XrFrameEndInfo* info)
{
    trace(LAYER_NAME, "end");
    return g_next_end_frame(session, info);
}

static XrResult XRAPI_PTR layer_gipa(XrInstance instance, const char* name, PFN_xrVoidFunction* fn)
{
    if (!strcmp(name, "xrEndFrame"))
    {
        *fn = reinterpret_cast<PFN_xrVoidFunction>(layer_end_frame);
        return XR_SUCCESS;
    }
    return g_next_gipa(instance, name, fn);
}

static XrResult XRAPI_PTR layer_create(const XrInstanceCreateInfo* info, const XrApiLayerCreateInfo* layer_info, XrInstance* instance)
{
    if (!layer_info || !layer_info->nextInfo || strcmp(layer_info->nextInfo->layerName, LAYER_NAME) != 0)
    {
        trace(LAYER_NAME, "badinfo");
        return XR_ERROR_INITIALIZATION_FAILED;
    }
    g_next_gipa = layer_info->nextInfo->nextGetInstanceProcAddr;
    XrApiLayerCreateInfo down = *layer_info;
    down.nextInfo = layer_info->nextInfo->next;
    XrResult r = layer_info->nextInfo->nextCreateApiLayerInstance(info, &down, instance);
    if (XR_FAILED(r)) return r;
#ifdef LAYER_FAILS_AFTER_CREATE
    // A layer that fails after the runtime made its instance, without closing it.
    trace(LAYER_NAME, "fail");
    return XR_ERROR_RUNTIME_FAILURE;
#endif
    g_next_gipa(*instance, "xrEndFrame", reinterpret_cast<PFN_xrVoidFunction*>(&g_next_end_frame));
    trace(LAYER_NAME, "create");
    return r;
}

extern "C" __declspec(dllexport) XrResult XRAPI_PTR xrNegotiateLoaderApiLayerInterface(const XrNegotiateLoaderInfo*,
                                                                                         const char* layer_name,
                                                                                         XrNegotiateApiLayerRequest* request)
{
    if (strcmp(layer_name, LAYER_NAME) != 0) return XR_ERROR_INITIALIZATION_FAILED;
    request->layerInterfaceVersion = 1;
    request->layerApiVersion = XR_MAKE_VERSION(1, 0, 0);
    request->getInstanceProcAddr = layer_gipa;
    request->createApiLayerInstance = layer_create;
    return XR_SUCCESS;
}
