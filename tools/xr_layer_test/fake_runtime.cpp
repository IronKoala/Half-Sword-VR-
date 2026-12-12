// Stand-in OpenXR runtime for the loader self-test: makes an instance and answers xrEndFrame.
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

static XrResult XRAPI_PTR rt_create_instance(const XrInstanceCreateInfo*, XrInstance* instance)
{
    *instance = reinterpret_cast<XrInstance>(static_cast<uintptr_t>(0x1234));
    trace("runtime", "create");
    return XR_SUCCESS;
}

static XrResult XRAPI_PTR rt_end_frame(XrSession, const XrFrameEndInfo*)
{
    trace("runtime", "end");
    return XR_SUCCESS;
}

static XrResult XRAPI_PTR rt_enumerate_extensions(const char*, uint32_t, uint32_t* count, XrExtensionProperties*)
{
    *count = 0;
    return XR_SUCCESS;
}

static XrResult XRAPI_PTR rt_gipa(XrInstance, const char* name, PFN_xrVoidFunction* fn)
{
    *fn = nullptr;
    if (!strcmp(name, "xrCreateInstance")) *fn = reinterpret_cast<PFN_xrVoidFunction>(rt_create_instance);
    else if (!strcmp(name, "xrEndFrame")) *fn = reinterpret_cast<PFN_xrVoidFunction>(rt_end_frame);
    else if (!strcmp(name, "xrEnumerateInstanceExtensionProperties")) *fn = reinterpret_cast<PFN_xrVoidFunction>(rt_enumerate_extensions);
    else if (!strcmp(name, "xrGetInstanceProcAddr")) *fn = reinterpret_cast<PFN_xrVoidFunction>(rt_gipa);
    return *fn ? XR_SUCCESS : XR_ERROR_FUNCTION_UNSUPPORTED;
}

extern "C" __declspec(dllexport) XrResult XRAPI_PTR xrNegotiateLoaderRuntimeInterface(const XrNegotiateLoaderInfo*,
                                                                                         XrNegotiateRuntimeRequest* request)
{
    request->runtimeInterfaceVersion = 1;
    request->runtimeApiVersion = XR_MAKE_VERSION(1, 0, 0);
    request->getInstanceProcAddr = rt_gipa;
    return XR_SUCCESS;
}
