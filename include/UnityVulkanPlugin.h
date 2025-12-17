#pragma once

#include "IUnityInterface.h"
#include "IUnityGraphics.h"
#include "IUnityGraphicsVulkan.h"

// C API exports for Unity
extern "C"
{
    // Called from Unity to get rendering event callback
    UNITY_INTERFACE_EXPORT UnityRenderingEventAndData GetRenderEventFunc();

    // Initialize external Vulkan device (call this before Unity graphics initialization)
    UNITY_INTERFACE_EXPORT bool InitializeExternalVulkanDevice();

    // Get external device info
    UNITY_INTERFACE_EXPORT void GetExternalDeviceInfo(void** outInstance, void** outDevice, void** outPhysicalDevice);

    // Enable/disable device interception
    UNITY_INTERFACE_EXPORT void SetDeviceInterceptionEnabled(bool enabled);
}
