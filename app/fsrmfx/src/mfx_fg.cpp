// FidelityFX frame generation provider that draws the generated frame with MetalFX.
//
// The game talks to this exactly as it talks to AMD's frame generation: it creates a frame
// generation context, configures it once per frame (swapchain, HUD-less color, callbacks), records a
// "prepare" with depth, motion vectors and camera data, and later asks for the in-between frame
// (FFX_API_DISPATCH_DESC_TYPE_FRAMEGENERATION). AMD's own swapchain code (built into this dll
// unchanged) does the pacing and presents. Only the in-between frame comes from somewhere else:
// D3DMetal's NGX FrameGeneration feature, which runs MetalFX's frame interpolator.
//
// If MetalFX is not reachable the real frame is copied into the output, so the game keeps working
// and simply shows each frame twice.

#include <windows.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <vector>

#include "../amd/Kits/FidelityFX/api/internal/ffx_provider.h"
#include "../amd/Kits/FidelityFX/api/include/dx12/ffx_api_dx12.h"
#include "../amd/Kits/FidelityFX/framegeneration/include/ffx_framegeneration.h"
#include "../amd/Kits/FidelityFX/framegeneration/include/dx12/ffx_api_framegeneration_dx12.h"
#include "../amd/Kits/FidelityFX/backend/dx12/ffx_dx12.h"
#include "log.h"
#include "mfx_fg.h"
#include "ngx.h"

// In glue.cpp (AMD's swapchain code declares it the same way)
D3D12_RESOURCE_STATES ffxGetDX12StateFromResourceState(FfxApiResourceState state);

namespace {

template <typename T>
const T* FindInChain(const ffxApiHeader* h, uint64_t type)
{
    for (; h; h = h->pNext)
        if (h->type == type) return reinterpret_cast<const T*>(h);
    return nullptr;
}

template <typename T>
void SafeRelease(T*& p)
{
    if (p) { p->Release(); p = nullptr; }
}

D3D12_RESOURCE_STATES ToD3D12(uint32_t s)
{
    return ffxGetDX12StateFromResourceState(static_cast<FfxApiResourceState>(s));
}

void Barrier(ID3D12GraphicsCommandList* cl, ID3D12Resource* r, D3D12_RESOURCE_STATES from, D3D12_RESOURCE_STATES to)
{
    if (!r || from == to) return;
    D3D12_RESOURCE_BARRIER b = {};
    b.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    b.Transition.pResource = r;
    b.Transition.StateBefore = from;
    b.Transition.StateAfter = to;
    b.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;
    cl->ResourceBarrier(1, &b);
}

bool EnvOn(const char* name)
{
    char v[8] = {};
    return GetEnvironmentVariableA(name, v, sizeof v) > 0 && v[0] == '1';
}

// Copies of the prepare inputs. The game's depth and motion vectors are only valid while the prepare
// is recorded (Unreal reuses that memory), but the in-between frame is made later, at present time.
struct Inputs {
    uint64_t frameID = UINT64_MAX;
    ID3D12Resource* depth = nullptr;
    ID3D12Resource* mvecs = nullptr;
    FfxApiDimensions2D renderSize = {};
    FfxApiFloatCoords2D jitter = {};
    FfxApiFloatCoords2D mvScale = {};
    float cameraNear = 0, cameraFar = 0, fovY = 0;
    bool reset = false;
};

constexpr int kInputSlots = 4;   // frames that can be in flight between prepare and generation
constexpr int kRetireAfter = 8;  // dispatches to wait before releasing a feature or copy

struct Retired {
    IUnknown* object = nullptr;
    ngx::Handle* feature = nullptr;
    uint64_t at = 0;
};

ngx::Api g_ngx;

} // namespace

struct MfxFgContext {
    InternalContextHeader header; // must be first: the API layer finds the provider through it
    SRWLOCK lock = SRWLOCK_INIT;
    ID3D12Device* device = nullptr;
    uint32_t createFlags = 0;
    FfxApiDimensions2D displaySize = {};

    // Per-frame callbacks, as AMD's provider keeps them (index = frameID % 2)
    struct Callbacks {
        FfxApiPresentCallbackFunc presentCallback = nullptr;
        void* presentCallbackUserContext = nullptr;
        FfxApiFrameGenerationDispatchFunc frameGenerationCallback = nullptr;
        void* frameGenerationCallbackUserContext = nullptr;
    } callbacks[2];
    uint64_t lastConfigureFrameID = 0;

    FfxApiResource hudless = {};
    Inputs inputs[kInputSlots];

    // MetalFX feature, sized to the presented image
    ngx::Params* params = nullptr;
    ngx::Handle* feature = nullptr;
    UINT featureW = 0, featureH = 0;
    DXGI_FORMAT featureFormat = DXGI_FORMAT_UNKNOWN;
    ID3D12Resource* realOut = nullptr; // NGX also writes the real frame; it is not used
    bool ngxBroken = false;
    bool havePrevious = false;
    uint64_t lastGeneratedFrameID = UINT64_MAX;

    std::vector<Retired> retired;
    uint64_t dispatchCount = 0;
    uint32_t failures = 0;
    bool loggedFirst = false;
    bool loggedFallback = false;
    bool noHudless = false;
    bool noRealOut = false;
    // Run the MetalFX step on the swapchain's async queue so it overlaps the game's rendering: about 5% more
    // frames on an M5 Pro (title and field). FSRMFX_ASYNC=0 turns it off.
    bool forceAsync = true;

    // FSRMFX_TIMING=1: GPU time of the MetalFX step, logged every few hundred generated frames
    struct Timing {
        bool on = false;
        ID3D12QueryHeap* heap = nullptr;
        ID3D12Resource* readback = nullptr;
        const uint64_t* mapped = nullptr;
        uint64_t freq = 0;
        double sumMs = 0, maxMs = 0;
        uint32_t samples = 0;
        LARGE_INTEGER windowStart = {};
        uint64_t windowDispatch = 0;
    } timing;
};

namespace {

void Retire(MfxFgContext* c, IUnknown* obj, ngx::Handle* feature = nullptr)
{
    if (obj || feature) c->retired.push_back({obj, feature, c->dispatchCount + kRetireAfter});
}

void ProcessRetired(MfxFgContext* c, bool all)
{
    for (size_t i = 0; i < c->retired.size();) {
        Retired& r = c->retired[i];
        if (all || r.at <= c->dispatchCount) {
            if (r.feature) g_ngx.Release(r.feature);
            if (r.object) r.object->Release();
            c->retired[i] = c->retired.back();
            c->retired.pop_back();
        } else {
            ++i;
        }
    }
}

// Keeps a same-shaped copy of `src` in `*copy` (re-created when the source changes shape)
bool EnsureCopy(MfxFgContext* c, ID3D12Resource* src, ID3D12Resource** copy, bool* created)
{
    *created = false;
    D3D12_RESOURCE_DESC sd = src->GetDesc();
    if (*copy) {
        D3D12_RESOURCE_DESC cd = (*copy)->GetDesc();
        if (cd.Width == sd.Width && cd.Height == sd.Height && cd.Format == sd.Format && cd.MipLevels == sd.MipLevels &&
            cd.DepthOrArraySize == sd.DepthOrArraySize && cd.SampleDesc.Count == sd.SampleDesc.Count)
            return true;
        Retire(c, *copy);
        *copy = nullptr;
    }
    D3D12_HEAP_PROPERTIES hp = {};
    hp.Type = D3D12_HEAP_TYPE_DEFAULT;
    // Same description as the source so CopyResource is always legal (also for depth formats)
    D3D12_RESOURCE_DESC d = sd;
    d.Alignment = 0;
    d.Flags &= ~(D3D12_RESOURCE_FLAG_ALLOW_SIMULTANEOUS_ACCESS | D3D12_RESOURCE_FLAG_DENY_SHADER_RESOURCE);
    HRESULT hr = c->device->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &d, D3D12_RESOURCE_STATE_COPY_DEST, nullptr,
                                                    IID_PPV_ARGS(copy));
    if (FAILED(hr)) {
        mfx_log("could not allocate a %llux%u copy (format %d): 0x%08lX", (unsigned long long)sd.Width, sd.Height,
                (int)sd.Format, (unsigned long)hr);
        *copy = nullptr;
        return false;
    }
    *created = true;
    return true;
}

// Records "copy src into our copy" and leaves the copy readable by shaders. A copy made just now
// starts in COPY_DEST; an older one was left shader-readable.
void RecordCopy(ID3D12GraphicsCommandList* cl, const FfxApiResource& src, ID3D12Resource* copy, bool fresh)
{
    auto* res = static_cast<ID3D12Resource*>(src.resource);
    const D3D12_RESOURCE_STATES state = ToD3D12(src.state);
    const D3D12_RESOURCE_STATES read = D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
    Barrier(cl, res, state, D3D12_RESOURCE_STATE_COPY_SOURCE);
    if (!fresh) Barrier(cl, copy, read, D3D12_RESOURCE_STATE_COPY_DEST);
    cl->CopyResource(copy, res);
    Barrier(cl, copy, D3D12_RESOURCE_STATE_COPY_DEST, read);
    Barrier(cl, res, D3D12_RESOURCE_STATE_COPY_SOURCE, state);
}

ffxReturnCode_t Prepare(MfxFgContext* c, const ffxDispatchDescFrameGenerationPrepareV2& p)
{
    auto* cl = static_cast<ID3D12GraphicsCommandList*>(p.commandList);
    if (!cl || !p.depth.resource || !p.motionVectors.resource) return FFX_API_RETURN_ERROR_PARAMETER;
    AcquireSRWLockExclusive(&c->lock);
    Inputs& in = c->inputs[p.frameID % kInputSlots];
    bool freshDepth = false, freshMvecs = false;
    bool ok = EnsureCopy(c, static_cast<ID3D12Resource*>(p.depth.resource), &in.depth, &freshDepth) &&
              EnsureCopy(c, static_cast<ID3D12Resource*>(p.motionVectors.resource), &in.mvecs, &freshMvecs);
    if (ok) {
        RecordCopy(cl, p.depth, in.depth, freshDepth);
        RecordCopy(cl, p.motionVectors, in.mvecs, freshMvecs);
        in.frameID = p.frameID;
        in.renderSize = p.renderSize;
        in.jitter = p.jitterOffset;
        in.mvScale = p.motionVectorScale;
        in.cameraNear = p.cameraNear;
        in.cameraFar = p.cameraFar;
        in.fovY = p.cameraFovAngleVertical;
        in.reset = p.reset;
    } else {
        in.frameID = UINT64_MAX;
    }
    ReleaseSRWLockExclusive(&c->lock);
    return FFX_API_RETURN_OK; // a failed copy only means no in-between frame for this one
}

bool EnsureFeature(MfxFgContext* c, ID3D12GraphicsCommandList* cl, ID3D12Resource* color)
{
    if (c->ngxBroken) return false;
    D3D12_RESOURCE_DESC d = color->GetDesc();
    if (c->feature && d.Width == c->featureW && d.Height == c->featureH && d.Format == c->featureFormat) return true;

    if (c->feature) Retire(c, nullptr, c->feature);
    Retire(c, c->realOut);
    c->feature = nullptr;
    c->realOut = nullptr;
    c->havePrevious = false;

    if (!g_ngx.Init(c->device)) {
        c->ngxBroken = true;
        return false;
    }
    D3D12_HEAP_PROPERTIES hp = {};
    hp.Type = D3D12_HEAP_TYPE_DEFAULT;
    D3D12_RESOURCE_DESC td = {};
    td.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    td.Width = d.Width;
    td.Height = d.Height;
    td.DepthOrArraySize = 1;
    td.MipLevels = 1;
    td.Format = d.Format;
    td.SampleDesc.Count = 1;
    td.Flags = D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS;
    if (FAILED(c->device->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &td, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, nullptr,
                                                  IID_PPV_ARGS(&c->realOut)))) {
        mfx_log("could not allocate the %llux%u output (format %d)", (unsigned long long)d.Width, d.Height, (int)d.Format);
        c->realOut = nullptr;
        return false;
    }
    if (!c->params && ngx::Failed(g_ngx.Allocate(&c->params))) {
        c->params = nullptr;
        c->ngxBroken = true;
        mfx_log("NGX parameter block allocation failed");
        return false;
    }
    g_ngx.SetUInt(c->params, "Width", (uint32_t)d.Width);
    g_ngx.SetUInt(c->params, "Height", d.Height);
    g_ngx.SetUInt(c->params, "OutWidth", (uint32_t)d.Width);
    g_ngx.SetUInt(c->params, "OutHeight", d.Height);
    g_ngx.SetUInt(c->params, "CreationNodeMask", 1);
    g_ngx.SetUInt(c->params, "VisibilityNodeMask", 1);
    g_ngx.SetUInt(c->params, "DLSSG.BackbufferFormat", (uint32_t)d.Format);
    ngx::Result r = g_ngx.Create(cl, c->params, &c->feature);
    if (ngx::Failed(r) || !c->feature) {
        // 0xBAD00000 usually means nvngx_dlssg.dll is not in the game folder, or D3DMetal is older than 4
        mfx_log("MetalFX frame interpolation is not available (NGX FrameGeneration: 0x%08X)", r);
        c->feature = nullptr;
        c->ngxBroken = true;
        return false;
    }
    c->featureW = (UINT)d.Width;
    c->featureH = d.Height;
    c->featureFormat = d.Format;
    mfx_log("MetalFX frame interpolation ready (%llux%u, format %d)", (unsigned long long)d.Width, d.Height, (int)d.Format);
    return true;
}

void SetSubrect(MfxFgContext* c, const char* name, int32_t x, int32_t y, uint32_t w, uint32_t h)
{
    char key[96];
    snprintf(key, sizeof key, "DLSSG.%sSubrectBaseX", name); g_ngx.SetUInt(c->params, key, (uint32_t)x);
    snprintf(key, sizeof key, "DLSSG.%sSubrectBaseY", name); g_ngx.SetUInt(c->params, key, (uint32_t)y);
    snprintf(key, sizeof key, "DLSSG.%sSubrectWidth", name); g_ngx.SetUInt(c->params, key, w);
    snprintf(key, sizeof key, "DLSSG.%sSubrectHeight", name); g_ngx.SetUInt(c->params, key, h);
}

constexpr uint32_t kTimingSlots = 8; // a slot is read back 8 generated frames after it was recorded
constexpr uint32_t kTimingReport = 600;

void TimingInit(MfxFgContext* c)
{
    auto& t = c->timing;
    D3D12_COMMAND_QUEUE_DESC qd = {};
    qd.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    ID3D12CommandQueue* q = nullptr;
    if (SUCCEEDED(c->device->CreateCommandQueue(&qd, IID_PPV_ARGS(&q)))) {
        q->GetTimestampFrequency(&t.freq);
        q->Release();
    }
    D3D12_QUERY_HEAP_DESC hd = {};
    hd.Type = D3D12_QUERY_HEAP_TYPE_TIMESTAMP;
    hd.Count = kTimingSlots * 2;
    D3D12_HEAP_PROPERTIES hp = {};
    hp.Type = D3D12_HEAP_TYPE_READBACK;
    D3D12_RESOURCE_DESC bd = {};
    bd.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    bd.Width = kTimingSlots * 2 * sizeof(uint64_t);
    bd.Height = 1;
    bd.DepthOrArraySize = 1;
    bd.MipLevels = 1;
    bd.SampleDesc.Count = 1;
    bd.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    void* map = nullptr;
    if (!t.freq || FAILED(c->device->CreateQueryHeap(&hd, IID_PPV_ARGS(&t.heap))) ||
        FAILED(c->device->CreateCommittedResource(&hp, D3D12_HEAP_FLAG_NONE, &bd, D3D12_RESOURCE_STATE_COPY_DEST, nullptr,
                                                  IID_PPV_ARGS(&t.readback))) ||
        FAILED(t.readback->Map(0, nullptr, &map))) {
        mfx_log("timing: GPU timestamps are not available");
        SafeRelease(t.heap);
        SafeRelease(t.readback);
        return;
    }
    t.mapped = static_cast<const uint64_t*>(map);
    t.on = true;
    QueryPerformanceCounter(&t.windowStart);
    t.windowDispatch = c->dispatchCount;
    mfx_log("timing: on (GPU clock %llu Hz)", (unsigned long long)t.freq);
}

// Reads the slot this frame is about to reuse, then marks the start of the MetalFX step
uint32_t TimingBegin(MfxFgContext* c, ID3D12GraphicsCommandList* cl)
{
    auto& t = c->timing;
    const uint32_t slot = (uint32_t)(c->dispatchCount % kTimingSlots);
    if (c->dispatchCount > kTimingSlots + t.windowDispatch) {
        const uint64_t a = t.mapped[slot * 2], b = t.mapped[slot * 2 + 1];
        if (b > a) {
            const double ms = (double)(b - a) * 1000.0 / (double)t.freq;
            if (ms < 1000.0) {
                t.sumMs += ms;
                if (ms > t.maxMs) t.maxMs = ms;
                t.samples++;
            }
        }
    }
    if (t.samples >= kTimingReport) {
        LARGE_INTEGER now, f;
        QueryPerformanceCounter(&now);
        QueryPerformanceFrequency(&f);
        const double secs = (double)(now.QuadPart - t.windowStart.QuadPart) / (double)f.QuadPart;
        mfx_log("timing: MetalFX step %.2f ms avg, %.2f ms max over %u frames; %.1f generated frames/s",
                t.sumMs / t.samples, t.maxMs, t.samples, secs > 0 ? (double)(c->dispatchCount - t.windowDispatch) / secs : 0.0);
        t.sumMs = t.maxMs = 0;
        t.samples = 0;
        t.windowStart = now;
        t.windowDispatch = c->dispatchCount;
    }
    cl->EndQuery(t.heap, D3D12_QUERY_TYPE_TIMESTAMP, slot * 2);
    return slot;
}

void TimingEnd(MfxFgContext* c, ID3D12GraphicsCommandList* cl, uint32_t slot)
{
    auto& t = c->timing;
    cl->EndQuery(t.heap, D3D12_QUERY_TYPE_TIMESTAMP, slot * 2 + 1);
    cl->ResolveQueryData(t.heap, D3D12_QUERY_TYPE_TIMESTAMP, slot * 2, 2, t.readback, slot * 2 * sizeof(uint64_t));
}

// Fallback: show the real frame again in place of a generated one
void CopyReal(ID3D12GraphicsCommandList* cl, const FfxApiResource& color, const FfxApiResource& out)
{
    auto* src = static_cast<ID3D12Resource*>(color.resource);
    auto* dst = static_cast<ID3D12Resource*>(out.resource);
    Barrier(cl, src, ToD3D12(color.state), D3D12_RESOURCE_STATE_COPY_SOURCE);
    Barrier(cl, dst, ToD3D12(out.state), D3D12_RESOURCE_STATE_COPY_DEST);
    cl->CopyResource(dst, src);
    Barrier(cl, dst, D3D12_RESOURCE_STATE_COPY_DEST, ToD3D12(out.state));
    Barrier(cl, src, D3D12_RESOURCE_STATE_COPY_SOURCE, ToD3D12(color.state));
}

bool Generate(MfxFgContext* c, const ffxDispatchDescFrameGeneration& d)
{
    auto* cl = static_cast<ID3D12GraphicsCommandList*>(d.commandList);
    auto* color = static_cast<ID3D12Resource*>(d.presentColor.resource);
    auto* out = static_cast<ID3D12Resource*>(d.outputs[0].resource);
    Inputs& in = c->inputs[d.frameID % kInputSlots];
    if (in.frameID != d.frameID || !in.depth || !in.mvecs) return false; // no prepare for this frame
    if (!EnsureFeature(c, cl, color)) return false;

    D3D12_RESOURCE_DESC od = out->GetDesc();
    if (!(od.Flags & D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS)) {
        if (!c->loggedFallback) mfx_log("output texture has no UAV access; cannot generate");
        return false;
    }

    const bool reset = d.reset || in.reset || !c->havePrevious || c->lastGeneratedFrameID + 1 != d.frameID;
    const D3D12_RESOURCE_STATES read = D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE;
    const D3D12_RESOURCE_STATES uav = D3D12_RESOURCE_STATE_UNORDERED_ACCESS;
    auto* hudless = c->noHudless ? nullptr : static_cast<ID3D12Resource*>(c->hudless.resource);
    if (hudless) {
        D3D12_RESOURCE_DESC hd = hudless->GetDesc();
        D3D12_RESOURCE_DESC cd = color->GetDesc();
        if (hd.Width != cd.Width || hd.Height != cd.Height) hudless = nullptr; // a stale one from before a resize
    }

    ngx::Params* p = c->params;
    g_ngx.SetResource(p, "DLSSG.Backbuffer", color);
    g_ngx.SetResource(p, "DLSSG.HUDLess", hudless);
    g_ngx.SetResource(p, "DLSSG.Depth", in.depth);
    g_ngx.SetResource(p, "DLSSG.MVecs", in.mvecs);
    g_ngx.SetResource(p, "DLSSG.OutputInterpolated", out);
    g_ngx.SetResource(p, "DLSSG.OutputReal", c->noRealOut ? nullptr : c->realOut);
    g_ngx.SetUInt(p, "DLSSG.Reset", reset ? 1 : 0);

    // FidelityFX scales motion vectors into pixels of the render size; D3DMetal wants pixels of the
    // motion vector area, which differs only when the vectors are at display resolution
    const bool displayResMv = (c->createFlags & FFX_FRAMEGENERATION_ENABLE_DISPLAY_RESOLUTION_MOTION_VECTORS) != 0;
    const uint32_t rw = in.renderSize.width ? in.renderSize.width : c->featureW;
    const uint32_t rh = in.renderSize.height ? in.renderSize.height : c->featureH;
    const uint32_t mvw = displayResMv ? c->displaySize.width : rw;
    const uint32_t mvh = displayResMv ? c->displaySize.height : rh;
    g_ngx.SetFloat(p, "DLSSG.MvecScaleX", in.mvScale.x * (float)mvw / (float)rw);
    g_ngx.SetFloat(p, "DLSSG.MvecScaleY", in.mvScale.y * (float)mvh / (float)rh);
    g_ngx.SetFloat(p, "DLSSG.JitterOffsetX", in.jitter.x);
    g_ngx.SetFloat(p, "DLSSG.JitterOffsetY", in.jitter.y);
    g_ngx.SetUInt(p, "DLSSG.DepthInverted", (c->createFlags & FFX_FRAMEGENERATION_ENABLE_DEPTH_INVERTED) ? 1 : 0);
    // FidelityFX passes near > far for inverted depth and FLT_MAX for an infinite plane
    float zn = fminf(in.cameraNear, in.cameraFar), zf = fmaxf(in.cameraNear, in.cameraFar);
    if (!(zf < 1e30f)) zf = 1e7f;
    if (zn > 0.0f && zn < zf) {
        g_ngx.SetFloat(p, "DLSSG.CameraNear", zn);
        g_ngx.SetFloat(p, "DLSSG.CameraFar", zf);
    }
    if (in.fovY > 0.0f && in.fovY < 3.14f) g_ngx.SetFloat(p, "DLSSG.CameraFOV", in.fovY);
    g_ngx.SetFloat(p, "DLSSG.CameraAspectRatio", (float)rw / (float)rh);

    const D3D12_RESOURCE_DESC cd = color->GetDesc();
    int32_t gx = 0, gy = 0;
    uint32_t gw = (uint32_t)cd.Width, gh = cd.Height;
    if (d.generationRect.width > 0 && d.generationRect.height > 0) {
        gx = d.generationRect.left;
        gy = d.generationRect.top;
        gw = (uint32_t)d.generationRect.width;
        gh = (uint32_t)d.generationRect.height;
    }
    SetSubrect(c, "Backbuffer", gx, gy, gw, gh);
    SetSubrect(c, "Depth", 0, 0, rw, rh);
    SetSubrect(c, "MVecs", 0, 0, mvw, mvh);
    if (hudless) SetSubrect(c, "HUDLess", gx, gy, gw, gh);

    const uint32_t slot = c->timing.on ? TimingBegin(c, cl) : 0;
    Barrier(cl, color, ToD3D12(d.presentColor.state), read);
    if (hudless) Barrier(cl, hudless, ToD3D12(c->hudless.state), read);
    Barrier(cl, out, ToD3D12(d.outputs[0].state), uav);

    ngx::Result r = g_ngx.Evaluate(cl, c->feature, p);

    Barrier(cl, out, uav, ToD3D12(d.outputs[0].state));
    if (hudless) Barrier(cl, hudless, read, ToD3D12(c->hudless.state));
    Barrier(cl, color, read, ToD3D12(d.presentColor.state));
    if (c->timing.on) TimingEnd(c, cl, slot);

    if (ngx::Failed(r)) {
        if (c->failures++ < 5) mfx_log("MetalFX frame interpolation failed: 0x%08X", r);
        c->havePrevious = false;
        return false;
    }
    if (!c->loggedFirst) {
        c->loggedFirst = true;
        mfx_log("first MetalFX frame: render %ux%u, mv scale %.1f,%.1f, depth inverted %d, HUD-less %s", rw, rh,
                in.mvScale.x, in.mvScale.y, (c->createFlags & FFX_FRAMEGENERATION_ENABLE_DEPTH_INVERTED) ? 1 : 0,
                hudless ? "yes" : "no");
    }
    c->havePrevious = true;
    c->lastGeneratedFrameID = d.frameID;
    return true;
}

ffxReturnCode_t Dispatch(MfxFgContext* c, const ffxDispatchDescFrameGeneration& d)
{
    if (!d.commandList || !d.presentColor.resource) return FFX_API_RETURN_ERROR_PARAMETER;
    if (d.numGeneratedFrames == 0) return FFX_API_RETURN_OK;
    if (!d.outputs[0].resource) return FFX_API_RETURN_ERROR_PARAMETER;
    AcquireSRWLockExclusive(&c->lock);
    c->dispatchCount++;
    ProcessRetired(c, false);
    if (!Generate(c, d)) {
        if (!c->loggedFallback && c->ngxBroken) {
            c->loggedFallback = true;
            mfx_log("showing real frames twice (no MetalFX frames)");
        }
        CopyReal(static_cast<ID3D12GraphicsCommandList*>(d.commandList), d.presentColor, d.outputs[0]);
    }
    ReleaseSRWLockExclusive(&c->lock);
    return FFX_API_RETURN_OK;
}

// Forwards the game's per-frame callbacks to AMD's swapchain (same scheme as AMD's provider)
ffxReturnCode_t ForwardFrameGeneration(ffxDispatchDescFrameGeneration* desc, void* ctx)
{
    auto* c = static_cast<MfxFgContext*>(ctx);
    auto& cb = c->callbacks[desc->frameID % 2];
    if (!cb.frameGenerationCallback) return FFX_API_RETURN_ERROR_RUNTIME_ERROR;
    return cb.frameGenerationCallback(desc, cb.frameGenerationCallbackUserContext);
}

ffxReturnCode_t ForwardPresent(ffxCallbackDescFrameGenerationPresent* params, void* ctx)
{
    auto* c = static_cast<MfxFgContext*>(ctx);
    auto& cb = c->callbacks[params->frameID % 2];
    if (!cb.presentCallback) return FFX_API_RETURN_ERROR_RUNTIME_ERROR;
    return cb.presentCallback(params, cb.presentCallbackUserContext);
}

} // namespace

MfxFgProvider::MfxFgProvider()
    // Id: our own tag in the high bits, FidelityFX frame generation 3.1.6 in the low bits
    : ffxProvider(0x5F4D4658ull << 32 | FFX_SDK_MAKE_VERSION(3, 1, 6), FFX_API_EFFECT_ID_FRAMEGENERATION, "3.1.6-metalfx")
{
}

MfxFgProvider& MfxFgProvider::Instance()
{
    static MfxFgProvider p;
    return p;
}

ffxReturnCode_t MfxFgProvider::CreateContext(ffxContext* context, ffxCreateContextDescHeader* header, Allocator& alloc)
{
    auto* desc = FindInChain<ffxCreateContextDescFrameGeneration>(header, FFX_API_CREATE_CONTEXT_DESC_TYPE_FRAMEGENERATION);
    auto* backend = FindInChain<ffxCreateBackendDX12Desc>(header, FFX_API_CREATE_CONTEXT_DESC_TYPE_BACKEND_DX12);
    if (!desc) return FFX_API_RETURN_ERROR_UNKNOWN_DESCTYPE;
    if (!backend || !backend->device) return FFX_API_RETURN_ERROR_PARAMETER;
    MfxFgContext* c = alloc.construct<MfxFgContext>();
    if (!c) return FFX_API_RETURN_ERROR_MEMORY;
    c->header.provider = this;
    c->device = backend->device;
    c->device->AddRef();
    c->createFlags = desc->flags;
    c->displaySize = desc->displaySize;
    c->noHudless = EnvOn("FSRMFX_NO_HUDLESS");
    c->noRealOut = EnvOn("FSRMFX_NO_REALOUT");
    {
        char v[8] = {};
        if (GetEnvironmentVariableA("FSRMFX_ASYNC", v, sizeof v) > 0 && v[0] == '0') c->forceAsync = false;
    }
    if (EnvOn("FSRMFX_TIMING")) TimingInit(c);
    mfx_log("frame generation context %ux%u (max render %ux%u, flags 0x%X): in-between frames come from MetalFX",
            desc->displaySize.width, desc->displaySize.height, desc->maxRenderSize.width, desc->maxRenderSize.height, desc->flags);
    *context = c;
    return FFX_API_RETURN_OK;
}

ffxReturnCode_t MfxFgProvider::DestroyContext(ffxContext* context, Allocator& alloc)
{
    if (!context || !*context) return FFX_API_RETURN_ERROR_PARAMETER;
    auto* c = static_cast<MfxFgContext*>(*context);
    // The game waits for the GPU before destroying frame generation, so everything can go now
    if (c->feature) g_ngx.Release(c->feature);
    ProcessRetired(c, true);
    g_ngx.Destroy(c->params);
    SafeRelease(c->realOut);
    SafeRelease(c->timing.heap);
    SafeRelease(c->timing.readback);
    for (Inputs& in : c->inputs) {
        SafeRelease(in.depth);
        SafeRelease(in.mvecs);
    }
    SafeRelease(c->device);
    c->~MfxFgContext();
    alloc.dealloc(c);
    *context = nullptr;
    return FFX_API_RETURN_OK;
}

ffxReturnCode_t MfxFgProvider::Configure(ffxContext* context, const ffxConfigureDescHeader* header) const
{
    if (!context || !*context || !header) return FFX_API_RETURN_ERROR_PARAMETER;
    auto* c = static_cast<MfxFgContext*>(*context);

    if (header->type == FFX_API_CONFIGURE_DESC_TYPE_FRAMEGENERATION) {
        auto* desc = reinterpret_cast<const ffxConfigureDescFrameGeneration*>(header);
        auto& cb = c->callbacks[desc->frameID % 2];
        const bool callbacksChanged = cb.presentCallback != desc->presentCallback ||
                                      cb.presentCallbackUserContext != desc->presentCallbackUserContext ||
                                      cb.frameGenerationCallback != desc->frameGenerationCallback ||
                                      cb.frameGenerationCallbackUserContext != desc->frameGenerationCallbackUserContext;
        cb.presentCallback = desc->presentCallback;
        cb.presentCallbackUserContext = desc->presentCallbackUserContext;
        cb.frameGenerationCallback = desc->frameGenerationCallback;
        cb.frameGenerationCallbackUserContext = desc->frameGenerationCallbackUserContext;

        AcquireSRWLockExclusive(&c->lock);
        c->hudless = desc->HUDLessColor;
        ReleaseSRWLockExclusive(&c->lock);

        if (!(desc->flags & FFX_FRAMEGENERATION_FLAG_NO_SWAPCHAIN_CONTEXT_NOTIFY)) {
            if (!desc->swapChain) return FFX_API_RETURN_ERROR_PARAMETER;
            FfxFrameGenerationConfig config = {};
            config.header.type = FFX_API_FRAME_GENERATION_CONFIG;
            config.swapChain = desc->swapChain;
            config.frameGenerationCallback = desc->frameGenerationCallback ? ForwardFrameGeneration : nullptr;
            config.frameGenerationCallbackContext = desc->frameGenerationCallback ? c : nullptr;
            config.presentCallback = desc->presentCallback ? ForwardPresent : nullptr;
            config.presentCallbackContext = desc->presentCallback ? c : nullptr;
            config.frameGenerationEnabled = desc->frameGenerationEnabled;
            config.allowAsyncWorkloads = desc->allowAsyncWorkloads || c->forceAsync;
            config.HUDLessColor = desc->HUDLessColor;
            config.flags = desc->flags;
            config.onlyPresentInterpolated = desc->onlyPresentGenerated;
            config.interpolationRect = desc->generationRect;
            config.frameID = desc->frameID;
            config.drawDebugPacingLines = (desc->flags & FFX_FRAMEGENERATION_FLAG_DRAW_DEBUG_PACING_LINES) != 0;
            if (c->lastConfigureFrameID + 1 != desc->frameID && callbacksChanged) {
                // Same as AMD: clear old callbacks before a jump in frame ids so none run with stale contexts
                FfxFrameGenerationConfig reset = config;
                reset.frameGenerationCallback = nullptr;
                reset.frameGenerationCallbackContext = nullptr;
                reset.presentCallback = nullptr;
                reset.presentCallbackContext = nullptr;
                if (ffxSetFrameGenerationConfigToSwapchainDX12(&reset) != FFX_OK) return FFX_API_RETURN_ERROR_RUNTIME_ERROR;
            }
            if (ffxSetFrameGenerationConfigToSwapchainDX12(&config) != FFX_OK) return FFX_API_RETURN_ERROR_RUNTIME_ERROR;
        }
        c->lastConfigureFrameID = desc->frameID;
        return FFX_API_RETURN_OK;
    }
    switch (header->type) {
    case FFX_API_CONFIGURE_DESC_TYPE_GLOBALDEBUG1:
    case FFX_API_CONFIGURE_DESC_TYPE_FRAMEGENERATION_KEYVALUE:
    case FFX_API_CONFIGURE_DESC_TYPE_FRAMEGENERATION_REGISTERDISTORTIONRESOURCE:
        return FFX_API_RETURN_OK; // debug output, debug views and lens distortion: not used here
    default:
        return FFX_API_RETURN_ERROR_UNKNOWN_DESCTYPE;
    }
}

ffxReturnCode_t MfxFgProvider::Query(ffxContext* context, ffxQueryDescHeader* header) const
{
    (void)context;
    if (!header) return FFX_API_RETURN_ERROR_PARAMETER;
    switch (header->type) {
    case FFX_API_QUERY_DESC_TYPE_FRAMEGENERATION_GPU_MEMORY_USAGE: {
        auto* d = reinterpret_cast<ffxQueryDescFrameGenerationGetGPUMemoryUsage*>(header);
        if (d->gpuMemoryUsageFrameGeneration) memset(d->gpuMemoryUsageFrameGeneration, 0, sizeof(FfxApiEffectMemoryUsage));
        return FFX_API_RETURN_OK;
    }
    case FFX_API_QUERY_DESC_TYPE_FRAMEGENERATION_GPU_MEMORY_USAGE_V2: {
        auto* d = reinterpret_cast<ffxQueryDescFrameGenerationGetGPUMemoryUsageV2*>(header);
        if (d->gpuMemoryUsageFrameGeneration) memset(d->gpuMemoryUsageFrameGeneration, 0, sizeof(FfxApiEffectMemoryUsage));
        return FFX_API_RETURN_OK;
    }
    default:
        return FFX_API_RETURN_ERROR_UNKNOWN_DESCTYPE;
    }
}

ffxReturnCode_t MfxFgProvider::Dispatch(ffxContext* context, const ffxDispatchDescHeader* header) const
{
    if (!context || !*context || !header) return FFX_API_RETURN_ERROR_PARAMETER;
    auto* c = static_cast<MfxFgContext*>(*context);
    switch (header->type) {
    case FFX_API_DISPATCH_DESC_TYPE_FRAMEGENERATION:
        return ::Dispatch(c, *reinterpret_cast<const ffxDispatchDescFrameGeneration*>(header));
    case FFX_API_DISPATCH_DESC_TYPE_FRAMEGENERATION_PREPARE_V2:
        return Prepare(c, *reinterpret_cast<const ffxDispatchDescFrameGenerationPrepareV2*>(header));
    case FFX_API_DISPATCH_DESC_TYPE_FRAMEGENERATION_PREPARE: {
        // The older prepare (Unreal's plugin uses it) has the same fields minus the camera vectors
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
        auto* old = reinterpret_cast<const ffxDispatchDescFrameGenerationPrepare*>(header);
        ffxDispatchDescFrameGenerationPrepareV2 p = {};
        p.header = old->header;
        p.frameID = old->frameID;
        p.flags = old->flags;
        p.commandList = old->commandList;
        p.renderSize = old->renderSize;
        p.jitterOffset = old->jitterOffset;
        p.motionVectorScale = old->motionVectorScale;
        p.frameTimeDelta = old->frameTimeDelta;
        p.reset = old->unused_reset;
        p.cameraNear = old->cameraNear;
        p.cameraFar = old->cameraFar;
        p.cameraFovAngleVertical = old->cameraFovAngleVertical;
        p.viewSpaceToMetersFactor = old->viewSpaceToMetersFactor;
        p.depth = old->depth;
        p.motionVectors = old->motionVectors;
#pragma GCC diagnostic pop
        return Prepare(c, p);
    }
    default:
        return FFX_API_RETURN_ERROR_UNKNOWN_DESCTYPE;
    }
}
