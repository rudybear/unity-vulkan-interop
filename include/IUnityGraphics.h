#pragma once

#include "IUnityInterface.h"

typedef enum UnityGfxRenderer
{
    kUnityGfxRendererOpenGL            =  0,
    kUnityGfxRendererD3D11             =  2,
    kUnityGfxRendererNull              =  4,
    kUnityGfxRendererOpenGLES20        =  8,
    kUnityGfxRendererOpenGLES30        = 11,
    kUnityGfxRendererPS4               = 13,
    kUnityGfxRendererXboxOne           = 14,
    kUnityGfxRendererMetal             = 16,
    kUnityGfxRendererOpenGLCore        = 17,
    kUnityGfxRendererD3D12             = 18,
    kUnityGfxRendererVulkan            = 21,
    kUnityGfxRendererNvn               = 22,
    kUnityGfxRendererXboxOneD3D12      = 23,
} UnityGfxRenderer;

typedef enum UnityGfxDeviceEventType
{
    kUnityGfxDeviceEventInitialize     = 0,
    kUnityGfxDeviceEventShutdown       = 1,
    kUnityGfxDeviceEventBeforeReset    = 2,
    kUnityGfxDeviceEventAfterReset     = 3,
} UnityGfxDeviceEventType;

typedef void (*IUnityGraphicsDeviceEventCallback)(UnityGfxDeviceEventType eventType);

typedef struct IUnityGraphics
{
    UnityGfxRenderer (*GetRenderer)();
    void (*RegisterDeviceEventCallback)(IUnityGraphicsDeviceEventCallback callback);
    void (*UnregisterDeviceEventCallback)(IUnityGraphicsDeviceEventCallback callback);
    int  (*ReservedPtr)();  // Reserved for future use
} IUnityGraphics;

// GUID for IUnityGraphics
static const UnityInterfaceGUID IUnityGraphicsGUID = { 0x7CBA0A9CA4DDB544ULL, 0x8C5AD4926EB17B11ULL };

#ifdef __cplusplus
inline IUnityGraphics* GetUnityGraphics(IUnityInterfaceGetInterfaceFn getInterface)
{
    return static_cast<IUnityGraphics*>(getInterface(IUnityGraphicsGUID));
}
#endif

// Unity rendering event signature
typedef void (*UnityRenderingEvent)(int eventId);
typedef void (*UnityRenderingEventAndData)(int eventId, void* data);
