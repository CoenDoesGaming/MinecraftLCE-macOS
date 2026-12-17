#pragma once

// Graphics handles at the platform boundary. Windows keeps its native D3D11
// types; Apple code receives opaque handles and includes Metal only in .mm files.
#if defined(_WIN32)
#include <d3d11.h>
#include <dxgi.h>
using MacOSPlatformDeviceHandle = ID3D11Device *;
using MacOSPlatformContextHandle = ID3D11DeviceContext *;
using MacOSPlatformColorTargetHandle = ID3D11RenderTargetView *;
using MacOSPlatformDepthTargetHandle = ID3D11DepthStencilView *;
#elif defined(__APPLE__)
using MacOSPlatformDeviceHandle = void *;
using MacOSPlatformContextHandle = void *;
using MacOSPlatformColorTargetHandle = void *;
using MacOSPlatformDepthTargetHandle = void *;
#else
#error "No graphics handle mapping exists for this platform"
#endif
