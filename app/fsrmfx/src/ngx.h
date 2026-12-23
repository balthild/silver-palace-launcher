// Minimal NGX calls used to reach D3DMetal's MetalFX frame interpolator.
//
// D3DMetal (Apple Game Porting Toolkit 4 and later) ships an nvngx.dll that implements the NGX
// "FrameGeneration" feature on top of MetalFX's MTLFXFrameInterpolator. Only the handful of entry
// points and parameter names below are used. They are written from the public behaviour of that
// dll (names as strings, plain C entry points); no NVIDIA header is included or copied.
#pragma once
#include <windows.h>
#include <d3d12.h>
#include <stdint.h>

namespace ngx {

typedef uint32_t Result;
inline bool Failed(Result r) { return (r & 0xFFF00000u) == 0xBAD00000u; }

enum : uint32_t { FeatureFrameGeneration = 11 };
enum : uint32_t { ApiVersion = 0x15 };

struct Params; // opaque parameter block owned by nvngx.dll
struct Handle; // opaque feature handle

// The parameter block is a C++ object with one virtual Set per value type. Slot numbers are the
// layout nvngx-on-metalfx.dll uses; the exported C setters are preferred when the dll has them.
enum ParamSlot : int { SlotVoidPtr = 0, SlotD3D12Resource = 1, SlotUInt = 4, SlotFloat = 6 };

class Api {
public:
    bool Load(); // false: no nvngx.dll, or it lacks the D3D12 entry points
    bool Init(ID3D12Device* device);
    Result Allocate(Params** out) { return allocate_(out); }
    void Destroy(Params* p) { if (destroy_ && p) destroy_(p); }
    Result Create(ID3D12GraphicsCommandList* cl, Params* p, Handle** out) { return create_(cl, FeatureFrameGeneration, p, out); }
    Result Evaluate(ID3D12GraphicsCommandList* cl, Handle* h, Params* p) { return evaluate_(cl, h, p, nullptr); }
    void Release(Handle* h) { if (release_ && h) release_(h); }

    void SetUInt(Params* p, const char* name, uint32_t v);
    void SetFloat(Params* p, const char* name, float v);
    void SetResource(Params* p, const char* name, ID3D12Resource* v);
    void SetPointer(Params* p, const char* name, void* v);

private:
    typedef Result (*pfnInit)(unsigned long long, const wchar_t*, ID3D12Device*, const void*, uint32_t);
    typedef Result (*pfnAllocate)(Params**);
    typedef Result (*pfnDestroy)(Params*);
    typedef Result (*pfnCreate)(ID3D12GraphicsCommandList*, uint32_t, Params*, Handle**);
    typedef Result (*pfnEvaluate)(ID3D12GraphicsCommandList*, const Handle*, Params*, void*);
    typedef Result (*pfnRelease)(Handle*);
    typedef void (*pfnSetUI)(Params*, const char*, unsigned int);
    typedef void (*pfnSetF)(Params*, const char*, float);
    typedef void (*pfnSetRes)(Params*, const char*, ID3D12Resource*);
    typedef void (*pfnSetPtr)(Params*, const char*, void*);

    template <typename Fn, typename... A>
    static void CallSlot(Params* p, int slot, A... args)
    {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<Fn>(vtbl[slot])(p, args...);
    }

    HMODULE mod_ = nullptr;
    bool inited_ = false;
    pfnInit init_ = nullptr;
    pfnAllocate allocate_ = nullptr;
    pfnDestroy destroy_ = nullptr;
    pfnCreate create_ = nullptr;
    pfnEvaluate evaluate_ = nullptr;
    pfnRelease release_ = nullptr;
    pfnSetUI setUI_ = nullptr;
    pfnSetF setF_ = nullptr;
    pfnSetRes setRes_ = nullptr;
    pfnSetPtr setPtr_ = nullptr;
};

} // namespace ngx
