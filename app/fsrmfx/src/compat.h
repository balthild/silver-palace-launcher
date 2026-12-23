// Force-included into every file (-include compat.h): fills gaps between AMD's MSVC sources
// and older mingw-w64 headers. Nothing here changes behaviour.
#pragma once
#include <windows.h>
#include <initguid.h>
#include <d3d12.h>
#include <cmath>
#include <algorithm>

#ifndef __ID3D12Resource1_INTERFACE_DEFINED__
DEFINE_GUID(IID_ID3D12Resource1, 0x9d5e227a, 0x4430, 0x4161, 0x88, 0xb3, 0x3e, 0xca, 0x6b, 0xb1, 0x6e, 0x19);
#endif
#ifndef __ID3D12Resource2_INTERFACE_DEFINED__
DEFINE_GUID(IID_ID3D12Resource2, 0xbe36ec3b, 0xea85, 0x4aeb, 0xa4, 0x5a, 0xe9, 0xd7, 0x64, 0x04, 0xa4, 0x95);
#endif
#ifndef WKPDID_D3DDebugObjectNameW
DEFINE_GUID(WKPDID_D3DDebugObjectNameW, 0x4cca5fd8, 0x921f, 0x42c8, 0x85, 0x66, 0x70, 0xca, 0xf2, 0xa9, 0xb7, 0x41);
#endif

// SetThreadDescription is missing from older mingw headers: look it up at run time instead.
static inline HRESULT mfx_SetThreadDescription(HANDLE thread, PCWSTR name)
{
    typedef HRESULT(WINAPI * fn_t)(HANDLE, PCWSTR);
    static fn_t fn = (fn_t)(void*)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetThreadDescription");
    return fn ? fn(thread, name) : E_NOTIMPL;
}
#define SetThreadDescription mfx_SetThreadDescription
