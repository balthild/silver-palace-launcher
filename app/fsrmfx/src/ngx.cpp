#include "ngx.h"
#include "log.h"

namespace ngx {

bool Api::Load()
{
    if (create_) return true;
    if (mod_) return false; // loaded before but unusable
    // D3DMetal's dll is installed as nvngx.dll by the launcher; GPTK 4 names it nvngx-on-metalfx.dll
    mod_ = LoadLibraryW(L"nvngx.dll");
    if (!mod_) mod_ = LoadLibraryW(L"nvngx-on-metalfx.dll");
    if (!mod_) {
        mfx_log("no nvngx.dll (is the graphics engine D3DMetal with MetalFX on?)");
        mod_ = reinterpret_cast<HMODULE>(1); // remember the failure
        return false;
    }
    auto get = [&](const char* n) { return reinterpret_cast<void*>(GetProcAddress(mod_, n)); };
    init_ = reinterpret_cast<pfnInit>(get("NVSDK_NGX_D3D12_Init"));
    allocate_ = reinterpret_cast<pfnAllocate>(get("NVSDK_NGX_D3D12_AllocateParameters"));
    destroy_ = reinterpret_cast<pfnDestroy>(get("NVSDK_NGX_D3D12_DestroyParameters"));
    create_ = reinterpret_cast<pfnCreate>(get("NVSDK_NGX_D3D12_CreateFeature"));
    evaluate_ = reinterpret_cast<pfnEvaluate>(get("NVSDK_NGX_D3D12_EvaluateFeature"));
    release_ = reinterpret_cast<pfnRelease>(get("NVSDK_NGX_D3D12_ReleaseFeature"));
    setUI_ = reinterpret_cast<pfnSetUI>(get("NVSDK_NGX_Parameter_SetUI"));
    setF_ = reinterpret_cast<pfnSetF>(get("NVSDK_NGX_Parameter_SetF"));
    setRes_ = reinterpret_cast<pfnSetRes>(get("NVSDK_NGX_Parameter_SetD3d12Resource"));
    setPtr_ = reinterpret_cast<pfnSetPtr>(get("NVSDK_NGX_Parameter_SetVoidPointer"));
    if (!init_ || !allocate_ || !create_ || !evaluate_) {
        mfx_log("nvngx.dll lacks the D3D12 NGX entry points");
        create_ = nullptr;
        return false;
    }
    mfx_log("nvngx.dll loaded (C setters: %s)", (setUI_ && setF_ && setRes_) ? "yes" : "no, using the parameter table");
    return true;
}

bool Api::Init(ID3D12Device* device)
{
    if (inited_) return true;
    if (!Load()) return false;
    // Any application id works with D3DMetal; the data path is not used
    Result r = init_(0x2401, L".", device, nullptr, ApiVersion);
    if (Failed(r)) {
        mfx_log("NGX init failed: 0x%08X", r);
        return false;
    }
    inited_ = true;
    return true;
}

void Api::SetUInt(Params* p, const char* name, uint32_t v)
{
    if (setUI_) setUI_(p, name, v);
    else CallSlot<void (*)(Params*, const char*, unsigned int)>(p, SlotUInt, name, v);
}

void Api::SetFloat(Params* p, const char* name, float v)
{
    if (setF_) setF_(p, name, v);
    else CallSlot<void (*)(Params*, const char*, float)>(p, SlotFloat, name, v);
}

void Api::SetResource(Params* p, const char* name, ID3D12Resource* v)
{
    if (setRes_) setRes_(p, name, v);
    else CallSlot<void (*)(Params*, const char*, ID3D12Resource*)>(p, SlotD3D12Resource, name, v);
}

void Api::SetPointer(Params* p, const char* name, void* v)
{
    if (setPtr_) setPtr_(p, name, v);
    else CallSlot<void (*)(Params*, const char*, void*)>(p, SlotVoidPtr, name, v);
}

} // namespace ngx
