#pragma once

#include <stddef.h>

// Unity Native Plugin API
// Standard interface to Unity

typedef struct IUnityInterfaces IUnityInterfaces;

typedef struct IUnityInterface IUnityInterface;

// Interfaces are enumerated by GUID
typedef struct UnityInterfaceGUID
{
    unsigned long long m_GUIDHigh;
    unsigned long long m_GUIDLow;
} UnityInterfaceGUID;

#ifdef __cplusplus
#define UNITY_INTERFACE_API extern "C"
#define UNITY_INTERFACE_EXPORT extern "C" __attribute__((visibility("default")))
#else
#define UNITY_INTERFACE_API
#define UNITY_INTERFACE_EXPORT __attribute__((visibility("default")))
#endif

// Unity plugin load/unload events
UNITY_INTERFACE_EXPORT void UnityPluginLoad(IUnityInterfaces* unityInterfaces);
UNITY_INTERFACE_EXPORT void UnityPluginUnload();

#ifdef __cplusplus
extern "C" {
#endif

typedef void* (*IUnityInterfaceGetInterfaceFn)(UnityInterfaceGUID guid);

#ifdef __cplusplus
}
#endif
