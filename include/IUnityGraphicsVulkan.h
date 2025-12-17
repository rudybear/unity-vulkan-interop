#pragma once

#include "IUnityInterface.h"
#include <vulkan/vulkan.h>

// Vulkan hooks allowing plug-ins to intercept various Vulkan entry points
typedef struct UnityVulkanPluginEventConfig
{
    PFN_vkGetInstanceProcAddr* graphicsQueueAccess;  // Function for resolving Vulkan symbols
    uint32_t renderPassPrecondition;                  // Precondition flags
    uint32_t renderPassUserPrecondition;              // User precondition flags
    uint32_t flags;                                   // Additional flags
} UnityVulkanPluginEventConfig;

typedef enum UnityVulkanEventRenderPassPreCondition
{
    kUnityVulkanRenderPass_DontCare = 0,
    kUnityVulkanRenderPass_EnsureInside = 1,
    kUnityVulkanRenderPass_EnsureOutside = 2
} UnityVulkanEventRenderPassPreCondition;

typedef void (*IUnityGraphicsVulkanEventCallback)(const UnityVulkanPluginEventConfig* config);

// IUnityGraphicsVulkan - basic interface
typedef struct IUnityGraphicsVulkan
{
    bool (*AddInterceptInitialization)(IUnityGraphicsVulkanEventCallback callback, void* userData);
    void (*RemoveInterceptInitialization)(IUnityGraphicsVulkanEventCallback callback, void* userData);

    PFN_vkGetInstanceProcAddr (*GetInstanceProcAddr)();

    bool (*EnsureOutsideRenderPass)();
    bool (*EnsureInsideRenderPass)();

    UnityVulkanPluginEventConfig (*AccessQueue)(void* callback, void* userData, UnityVulkanEventRenderPassPreCondition precondition);
    void (*ConfigureEvent)(int eventID, const UnityVulkanPluginEventConfig* config);

    void* reserved0;
    void* reserved1;
} IUnityGraphicsVulkan;

// GUID for IUnityGraphicsVulkan
static const UnityInterfaceGUID IUnityGraphicsVulkanGUID = { 0x95355348d4ef4209ULL, 0xA166D63B8FD94BAB5ULL };

// Initialization intercept structure
typedef struct UnityVulkanInitilizationData
{
    // Input from Unity
    PFN_vkGetInstanceProcAddr getInstanceProcAddr;
    VkInstance instance;
    VkPhysicalDevice physicalDevice;
    VkDevice device;
    VkQueue graphicsQueue;
    uint32_t queueFamilyIndex;

    // Output to Unity (if you want to override)
    VkInstance instanceOverride;
    VkPhysicalDevice physicalDeviceOverride;
    VkDevice deviceOverride;
    VkQueue graphicsQueueOverride;
    uint32_t queueFamilyIndexOverride;
} UnityVulkanInitilizationData;

// IUnityGraphicsVulkanV2 - extended interface with device interception
typedef struct IUnityGraphicsVulkanV2
{
    // Base interface methods
    bool (*AddInterceptInitialization)(IUnityGraphicsVulkanEventCallback callback, void* userData);
    void (*RemoveInterceptInitialization)(IUnityGraphicsVulkanEventCallback callback, void* userData);

    PFN_vkGetInstanceProcAddr (*GetInstanceProcAddr)();

    bool (*EnsureOutsideRenderPass)();
    bool (*EnsureInsideRenderPass)();

    UnityVulkanPluginEventConfig (*AccessQueue)(void* callback, void* userData, UnityVulkanEventRenderPassPreCondition precondition);
    void (*ConfigureEvent)(int eventID, const UnityVulkanPluginEventConfig* config);

    // V2 methods for device interception
    bool (*InterceptInitialization)(PFN_vkGetInstanceProcAddr getInstanceProcAddr,
                                   void* userCallback,
                                   void* userData);

    void (*InterceptVulkanAPI)(const char* name, PFN_vkVoidFunction* outFunc);

    // Get current Vulkan instance data
    UnityVulkanInitilizationData (*GetInitializationData)();
} IUnityGraphicsVulkanV2;

// GUID for IUnityGraphicsVulkanV2
static const UnityInterfaceGUID IUnityGraphicsVulkanV2GUID = { 0xF1F14614712142f8ULL, 0x9E096C5CABFD4A39ULL };

#ifdef __cplusplus
inline IUnityGraphicsVulkan* GetUnityGraphicsVulkan(IUnityInterfaceGetInterfaceFn getInterface)
{
    return static_cast<IUnityGraphicsVulkan*>(getInterface(IUnityGraphicsVulkanGUID));
}

inline IUnityGraphicsVulkanV2* GetUnityGraphicsVulkanV2(IUnityInterfaceGetInterfaceFn getInterface)
{
    return static_cast<IUnityGraphicsVulkanV2*>(getInterface(IUnityGraphicsVulkanV2GUID));
}
#endif
