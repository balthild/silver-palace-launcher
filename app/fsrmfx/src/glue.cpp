// The five FidelityFX API entry points of amd_fidelityfx_framegeneration_dx12.dll, plus the few DX12
// backend helpers AMD's swapchain code calls.
//
// AMD's loader (amd_fidelityfx_loader_dx12.dll, the game's own copy) sends every frame generation
// call (effects FRAMEGENERATION and FRAMEGENERATIONSWAPCHAIN) to this dll. Swapchain contexts go to
// AMD's open-source swapchain provider, built in unchanged; frame generation contexts go to the
// MetalFX provider in mfx_fg.cpp.

#include <windows.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <stdio.h>
#include <string.h>

#include "../amd/Kits/FidelityFX/api/internal/ffx_provider.h"
#include "../amd/Kits/FidelityFX/api/internal/ffx_backends.h"
#include "../amd/Kits/FidelityFX/api/internal/ffx_message.h"
#include "../amd/Kits/FidelityFX/api/include/dx12/ffx_api_dx12.h"
#include "../amd/Kits/FidelityFX/backend/dx12/ffx_dx12.h"
#include "../amd/Kits/FidelityFX/framegeneration/fsr3/include/ffx_provider_fsr3framegenerationswapchain.h"
#include "log.h"
#include "mfx_fg.h"

namespace {

ffxProvider* const kProviders[] = { &MfxFgProvider::Instance(), &ffxProvider_Fsr3FrameGenerationSwapChain::GetInstance() };

ffxProvider* ProviderFor(uint64_t type)
{
    for (ffxProvider* p : kProviders)
        if (p->CanProvide(type)) return p;
    return nullptr;
}

ffxProvider* ProviderOf(ffxContext* context)
{
    return (context && *context) ? GetAssociatedProvider(*context) : nullptr;
}

} // namespace

extern "C" {

FFX_API_ENTRY ffxReturnCode_t ffxCreateContext(ffxContext* context, ffxCreateContextDescHeader* desc, const ffxAllocationCallbacks* memCb)
{
    if (!context || !desc) return FFX_API_RETURN_ERROR_PARAMETER;
    *context = nullptr;
    // A version override from the game names AMD's providers; there is only one of each here
    ffxProvider* p = ProviderFor(desc->type);
    if (!p) return FFX_API_RETURN_NO_PROVIDER;
    Allocator alloc{ memCb };
    return p->CreateContext(context, desc, alloc);
}

FFX_API_ENTRY ffxReturnCode_t ffxDestroyContext(ffxContext* context, const ffxAllocationCallbacks* memCb)
{
    ffxProvider* p = ProviderOf(context);
    if (!p) return FFX_API_RETURN_ERROR_PARAMETER;
    Allocator alloc{ memCb };
    return p->DestroyContext(context, alloc);
}

FFX_API_ENTRY ffxReturnCode_t ffxConfigure(ffxContext* context, const ffxConfigureDescHeader* desc)
{
    if (!desc) return FFX_API_RETURN_ERROR_PARAMETER;
    ffxProvider* p = ProviderOf(context);
    if (!p) return FFX_API_RETURN_ERROR_PARAMETER;
    return p->Configure(context, desc);
}

FFX_API_ENTRY ffxReturnCode_t ffxQuery(ffxContext* context, ffxQueryDescHeader* desc)
{
    if (!desc) return FFX_API_RETURN_ERROR_PARAMETER;
    if (!context || !*context) {
        if (desc->type == FFX_API_QUERY_DESC_TYPE_GET_VERSIONS) {
            auto* q = reinterpret_cast<ffxQueryDescGetVersions*>(desc);
            ffxProvider* p = ProviderFor(q->createDescType);
            uint64_t available = p ? 1 : 0;
            if (q->outputCount) {
                const bool countOnly = *q->outputCount == 0 || (!q->versionIds && !q->versionNames);
                if (!countOnly && available) {
                    if (q->versionIds) q->versionIds[0] = p->GetId();
                    if (q->versionNames) q->versionNames[0] = p->GetVersionName();
                }
                *q->outputCount = available;
            }
            return FFX_API_RETURN_OK;
        }
        ffxProvider* p = ProviderFor(desc->type);
        return p ? p->Query(nullptr, desc) : (ffxReturnCode_t)FFX_API_RETURN_NO_PROVIDER;
    }
    if (desc->type == FFX_API_QUERY_DESC_TYPE_GET_PROVIDER_VERSION) {
        auto* q = reinterpret_cast<ffxQueryGetProviderVersion*>(desc);
        ffxProvider* p = ProviderOf(context);
        q->versionId = p ? p->GetId() : 0;
        q->versionName = p ? p->GetVersionName() : nullptr;
        return FFX_API_RETURN_OK;
    }
    return ProviderOf(context)->Query(context, desc);
}

FFX_API_ENTRY ffxReturnCode_t ffxDispatch(ffxContext* context, const ffxDispatchDescHeader* desc)
{
    if (!desc) return FFX_API_RETURN_ERROR_PARAMETER;
    ffxProvider* p = ProviderOf(context);
    if (!p) return FFX_API_RETURN_ERROR_PARAMETER;
    return p->Dispatch(context, desc);
}

} // extern "C"

// ---- DX12 backend helpers used by AMD's swapchain code (same behaviour as AMD's ffx_dx12.cpp) ----

void ffxPrintMessage(uint32_t type, const wchar_t* message)
{
    if (type == FFX_API_MESSAGE_TYPE_ERROR || type == FFX_API_MESSAGE_TYPE_WARNING)
        mfx_log("FidelityFX %s: %ls", type == FFX_API_MESSAGE_TYPE_ERROR ? "error" : "warning", message);
}

FfxCommandList ffxGetCommandListDX12(ID3D12CommandList* cmdList)
{
    return reinterpret_cast<FfxCommandList>(cmdList);
}

FfxSwapchain ffxGetSwapchainDX12(IDXGISwapChain4* swapchain)
{
    return reinterpret_cast<FfxSwapchain>(swapchain);
}

IDXGISwapChain4* ffxGetDX12SwapchainPtr(FfxSwapchain swapchain)
{
    return reinterpret_cast<IDXGISwapChain4*>(swapchain);
}

FfxApiResource ffxGetResourceDX12(const ID3D12Resource* resource, FfxApiResourceDescription description, const wchar_t* name, uint32_t state)
{
    (void)name;
    FfxApiResource r = {};
    r.resource = const_cast<ID3D12Resource*>(resource);
    r.state = state;
    r.description = description;
    return r;
}

D3D12_RESOURCE_STATES ffxGetDX12StateFromResourceState(FfxApiResourceState state)
{
    switch (state) {
    case FFX_API_RESOURCE_STATE_GENERIC_READ: return D3D12_RESOURCE_STATE_GENERIC_READ;
    case FFX_API_RESOURCE_STATE_UNORDERED_ACCESS: return D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
    case FFX_API_RESOURCE_STATE_PIXEL_COMPUTE_READ:
        return D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    case FFX_API_RESOURCE_STATE_COMPUTE_READ: return D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
    case FFX_API_RESOURCE_STATE_PIXEL_READ: return D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;
    case FFX_API_RESOURCE_STATE_COPY_SRC: return D3D12_RESOURCE_STATE_COPY_SOURCE;
    case FFX_API_RESOURCE_STATE_COPY_DEST: return D3D12_RESOURCE_STATE_COPY_DEST;
    case FFX_API_RESOURCE_STATE_INDIRECT_ARGUMENT: return D3D12_RESOURCE_STATE_INDIRECT_ARGUMENT;
    case FFX_API_RESOURCE_STATE_PRESENT: return D3D12_RESOURCE_STATE_PRESENT;
    case FFX_API_RESOURCE_STATE_RENDER_TARGET: return D3D12_RESOURCE_STATE_RENDER_TARGET;
    case FFX_API_RESOURCE_STATE_DEPTH_ATTACHMENT: return D3D12_RESOURCE_STATE_DEPTH_WRITE;
    default: return D3D12_RESOURCE_STATE_COMMON;
    }
}

namespace {

struct FormatPair {
    FfxApiSurfaceFormat ffx;
    DXGI_FORMAT dxgi;
};

// The formats a swapchain or its copies can use
const FormatPair kFormats[] = {
    { FFX_API_SURFACE_FORMAT_R32G32B32A32_TYPELESS, DXGI_FORMAT_R32G32B32A32_TYPELESS },
    { FFX_API_SURFACE_FORMAT_R32G32B32A32_FLOAT, DXGI_FORMAT_R32G32B32A32_FLOAT },
    { FFX_API_SURFACE_FORMAT_R16G16B16A16_TYPELESS, DXGI_FORMAT_R16G16B16A16_TYPELESS },
    { FFX_API_SURFACE_FORMAT_R16G16B16A16_FLOAT, DXGI_FORMAT_R16G16B16A16_FLOAT },
    { FFX_API_SURFACE_FORMAT_R10G10B10A2_TYPELESS, DXGI_FORMAT_R10G10B10A2_TYPELESS },
    { FFX_API_SURFACE_FORMAT_R10G10B10A2_UNORM, DXGI_FORMAT_R10G10B10A2_UNORM },
    { FFX_API_SURFACE_FORMAT_R8G8B8A8_TYPELESS, DXGI_FORMAT_R8G8B8A8_TYPELESS },
    { FFX_API_SURFACE_FORMAT_R8G8B8A8_UNORM, DXGI_FORMAT_R8G8B8A8_UNORM },
    { FFX_API_SURFACE_FORMAT_R8G8B8A8_SRGB, DXGI_FORMAT_R8G8B8A8_UNORM_SRGB },
    { FFX_API_SURFACE_FORMAT_B8G8R8A8_TYPELESS, DXGI_FORMAT_B8G8R8A8_TYPELESS },
    { FFX_API_SURFACE_FORMAT_B8G8R8A8_UNORM, DXGI_FORMAT_B8G8R8A8_UNORM },
    { FFX_API_SURFACE_FORMAT_B8G8R8A8_SRGB, DXGI_FORMAT_B8G8R8A8_UNORM_SRGB },
    { FFX_API_SURFACE_FORMAT_R11G11B10_FLOAT, DXGI_FORMAT_R11G11B10_FLOAT },
    { FFX_API_SURFACE_FORMAT_R16G16_FLOAT, DXGI_FORMAT_R16G16_FLOAT },
    { FFX_API_SURFACE_FORMAT_R32_FLOAT, DXGI_FORMAT_R32_FLOAT },
    { FFX_API_SURFACE_FORMAT_R8_UNORM, DXGI_FORMAT_R8_UNORM },
};

} // namespace

DXGI_FORMAT ffxGetDX12FormatFromSurfaceFormat(FfxApiSurfaceFormat format)
{
    for (const FormatPair& f : kFormats)
        if (f.ffx == format) return f.dxgi;
    return DXGI_FORMAT_UNKNOWN;
}

FfxApiSurfaceFormat ffxGetSurfaceFormatDX12(DXGI_FORMAT format)
{
    for (const FormatPair& f : kFormats)
        if (f.dxgi == format) return f.ffx;
    return FFX_API_SURFACE_FORMAT_UNKNOWN;
}

FfxApiResourceDescription ffxGetResourceDescriptionDX12(const ID3D12Resource* resource, FfxApiResourceUsage additionalUsages)
{
    FfxApiResourceDescription r = {};
    if (!resource) return r;
    D3D12_RESOURCE_DESC d = const_cast<ID3D12Resource*>(resource)->GetDesc();
    if (d.Dimension == D3D12_RESOURCE_DIMENSION_BUFFER) {
        r.type = FFX_API_RESOURCE_TYPE_BUFFER;
        r.usage = FFX_API_RESOURCE_USAGE_UAV;
        r.size = (uint32_t)d.Width;
        r.stride = d.Height;
        return r;
    }
    uint32_t usage = FFX_API_RESOURCE_USAGE_READ_ONLY;
    if (d.Flags & D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS) usage |= FFX_API_RESOURCE_USAGE_UAV;
    if (d.Flags & D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL) usage |= FFX_API_RESOURCE_USAGE_DEPTHTARGET;
    r.usage = usage | additionalUsages;
    r.type = d.Dimension == D3D12_RESOURCE_DIMENSION_TEXTURE3D ? FFX_API_RESOURCE_TYPE_TEXTURE3D
           : d.Dimension == D3D12_RESOURCE_DIMENSION_TEXTURE1D ? FFX_API_RESOURCE_TYPE_TEXTURE1D
                                                               : FFX_API_RESOURCE_TYPE_TEXTURE2D;
    r.width = (uint32_t)d.Width;
    r.height = d.Height;
    r.depth = d.DepthOrArraySize;
    r.mipCount = d.MipLevels;
    r.format = ffxGetSurfaceFormatDX12(d.Format);
    return r;
}

// Only used for the memory-usage query; an estimate of zero is acceptable there
FfxErrorCode GetResourceSizeFromDescription(FfxDevice, const FfxCreateResourceDescription*, uint64_t* sizeInBytes, uint64_t* alignment)
{
    if (sizeInBytes) *sizeInBytes = 0;
    if (alignment) *alignment = 1;
    return FFX_OK;
}

BOOL WINAPI DllMain(HINSTANCE inst, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(inst);
        mfx_log("FidelityFX frame generation -> MetalFX bridge loaded");
    }
    return TRUE;
}
