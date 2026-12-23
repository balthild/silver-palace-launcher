#pragma once
#include "../amd/Kits/FidelityFX/api/internal/ffx_provider.h"

// FidelityFX frame generation contexts whose in-between frames come from MetalFX (see mfx_fg.cpp)
class MfxFgProvider final : public ffxProvider {
public:
    MfxFgProvider();
    static MfxFgProvider& Instance();
    ffxReturnCode_t CreateContext(ffxContext* context, ffxCreateContextDescHeader* desc, Allocator& alloc) override;
    ffxReturnCode_t DestroyContext(ffxContext* context, Allocator& alloc) override;
    ffxReturnCode_t Configure(ffxContext* context, const ffxConfigureDescHeader* desc) const override;
    ffxReturnCode_t Query(ffxContext* context, ffxQueryDescHeader* desc) const override;
    ffxReturnCode_t Dispatch(ffxContext* context, const ffxDispatchDescHeader* desc) const override;
};
