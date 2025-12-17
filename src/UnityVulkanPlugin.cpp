#include "UnityVulkanPlugin.h"
#include "VulkanDeviceManager.h"
#include <iostream>
#include <cstring>

// Global state
static IUnityInterfaces* s_UnityInterfaces = nullptr;
static IUnityGraphics* s_Graphics = nullptr;
static IUnityGraphicsVulkanV2* s_VulkanGraphics = nullptr;
static VulkanDeviceManager* s_DeviceManager = nullptr;
static bool s_DeviceInterceptionEnabled = true;

// Forward declarations
static void UNITY_INTERFACE_API OnGraphicsDeviceEvent(UnityGfxDeviceEventType eventType);
static void OnVulkanInitializationCallback(const UnityVulkanPluginEventConfig* config);

// Unity plugin lifecycle
UNITY_INTERFACE_EXPORT void UNITY_INTERFACE_API UnityPluginLoad(IUnityInterfaces* unityInterfaces)
{
    std::cout << "[UnityVulkanPlugin] Plugin loading..." << std::endl;

    s_UnityInterfaces = unityInterfaces;
    s_Graphics = unityInterfaces->Get<IUnityGraphics>();
    s_VulkanGraphics = unityInterfaces->Get<IUnityGraphicsVulkanV2>();

    if (s_Graphics)
    {
        s_Graphics->RegisterDeviceEventCallback(OnGraphicsDeviceEvent);

        // Trigger initialization event manually if already initialized
        UnityGfxRenderer renderer = s_Graphics->GetRenderer();
        if (renderer == kUnityGfxRendererVulkan)
        {
            OnGraphicsDeviceEvent(kUnityGfxDeviceEventInitialize);
        }
    }

    std::cout << "[UnityVulkanPlugin] Plugin loaded" << std::endl;
}

UNITY_INTERFACE_EXPORT void UNITY_INTERFACE_API UnityPluginUnload()
{
    std::cout << "[UnityVulkanPlugin] Plugin unloading..." << std::endl;

    if (s_Graphics)
    {
        s_Graphics->UnregisterDeviceEventCallback(OnGraphicsDeviceEvent);
    }

    if (s_DeviceManager)
    {
        delete s_DeviceManager;
        s_DeviceManager = nullptr;
    }
}

// Graphics device events
static void UNITY_INTERFACE_API OnGraphicsDeviceEvent(UnityGfxDeviceEventType eventType)
{
    switch (eventType)
    {
        case kUnityGfxDeviceEventInitialize:
        {
            std::cout << "[UnityVulkanPlugin] Graphics device initializing..." << std::endl;

            if (s_Graphics->GetRenderer() == kUnityGfxRendererVulkan)
            {
                if (!s_VulkanGraphics)
                {
                    std::cerr << "[UnityVulkanPlugin] ERROR: Vulkan graphics interface not available!" << std::endl;
                    return;
                }

                // Register initialization intercept BEFORE Unity creates its device
                if (s_DeviceInterceptionEnabled)
                {
                    std::cout << "[UnityVulkanPlugin] Registering device interception callback..." << std::endl;
                    s_VulkanGraphics->AddInterceptInitialization(OnVulkanInitializationCallback, nullptr);
                }
                else
                {
                    std::cout << "[UnityVulkanPlugin] Device interception disabled, using Unity's device" << std::endl;

                    // Get Unity's device info
                    UnityVulkanInitilizationData initData = s_VulkanGraphics->GetInitializationData();
                    std::cout << "[UnityVulkanPlugin] Unity Vulkan device:" << std::endl;
                    std::cout << "  Instance: " << initData.instance << std::endl;
                    std::cout << "  Physical Device: " << initData.physicalDevice << std::endl;
                    std::cout << "  Device: " << initData.device << std::endl;
                    std::cout << "  Queue Family: " << initData.queueFamilyIndex << std::endl;
                }
            }
            break;
        }

        case kUnityGfxDeviceEventShutdown:
        {
            std::cout << "[UnityVulkanPlugin] Graphics device shutting down..." << std::endl;
            break;
        }

        case kUnityGfxDeviceEventBeforeReset:
        case kUnityGfxDeviceEventAfterReset:
            break;
    }
}

// Vulkan initialization interception callback
static void OnVulkanInitializationCallback(const UnityVulkanPluginEventConfig* config)
{
    std::cout << "[UnityVulkanPlugin] Vulkan initialization intercept callback triggered!" << std::endl;

    if (!s_DeviceManager)
    {
        std::cout << "[UnityVulkanPlugin] No external device manager, Unity will create its own device" << std::endl;
        return;
    }

    if (!s_DeviceManager->IsInitialized())
    {
        std::cout << "[UnityVulkanPlugin] External device not initialized, Unity will create its own device" << std::endl;
        return;
    }

    // Get the initialization data structure
    UnityVulkanInitilizationData* initData = reinterpret_cast<UnityVulkanInitilizationData*>(
        const_cast<PFN_vkGetInstanceProcAddr*>(config->graphicsQueueAccess)
    );

    std::cout << "[UnityVulkanPlugin] Providing external Vulkan device to Unity:" << std::endl;
    std::cout << "  Instance: " << s_DeviceManager->GetInstance() << std::endl;
    std::cout << "  Physical Device: " << s_DeviceManager->GetPhysicalDevice() << std::endl;
    std::cout << "  Device: " << s_DeviceManager->GetDevice() << std::endl;
    std::cout << "  Queue Family: " << s_DeviceManager->GetQueueFamilyIndex() << std::endl;

    // Override Unity's device with our external device
    initData->instanceOverride = s_DeviceManager->GetInstance();
    initData->physicalDeviceOverride = s_DeviceManager->GetPhysicalDevice();
    initData->deviceOverride = s_DeviceManager->GetDevice();
    initData->graphicsQueueOverride = s_DeviceManager->GetGraphicsQueue();
    initData->queueFamilyIndexOverride = s_DeviceManager->GetQueueFamilyIndex();

    std::cout << "[UnityVulkanPlugin] External device successfully provided to Unity" << std::endl;
}

// Rendering event callback
static void UNITY_INTERFACE_API OnRenderEvent(int eventID, void* data)
{
    // You can implement custom rendering logic here
    // This is called on the render thread
}

// Exported functions
extern "C"
{
    UNITY_INTERFACE_EXPORT UnityRenderingEventAndData UNITY_INTERFACE_API GetRenderEventFunc()
    {
        return OnRenderEvent;
    }

    UNITY_INTERFACE_EXPORT bool UNITY_INTERFACE_API InitializeExternalVulkanDevice()
    {
        std::cout << "[UnityVulkanPlugin] InitializeExternalVulkanDevice called from C#" << std::endl;

        if (!s_DeviceManager)
        {
            s_DeviceManager = new VulkanDeviceManager();
        }

        bool success = s_DeviceManager->InitializeExternalDevice();

        if (success)
        {
            std::cout << "[UnityVulkanPlugin] External Vulkan device initialized successfully" << std::endl;
            std::cout << "  Instance: " << s_DeviceManager->GetInstance() << std::endl;
            std::cout << "  Physical Device: " << s_DeviceManager->GetPhysicalDevice() << std::endl;
            std::cout << "  Logical Device: " << s_DeviceManager->GetDevice() << std::endl;
        }
        else
        {
            std::cerr << "[UnityVulkanPlugin] Failed to initialize external Vulkan device" << std::endl;
        }

        return success;
    }

    UNITY_INTERFACE_EXPORT void UNITY_INTERFACE_API GetExternalDeviceInfo(void** outInstance, void** outDevice, void** outPhysicalDevice)
    {
        if (s_DeviceManager && s_DeviceManager->IsInitialized())
        {
            *outInstance = s_DeviceManager->GetInstance();
            *outDevice = s_DeviceManager->GetDevice();
            *outPhysicalDevice = s_DeviceManager->GetPhysicalDevice();
        }
        else
        {
            *outInstance = nullptr;
            *outDevice = nullptr;
            *outPhysicalDevice = nullptr;
        }
    }

    UNITY_INTERFACE_EXPORT void UNITY_INTERFACE_API SetDeviceInterceptionEnabled(bool enabled)
    {
        std::cout << "[UnityVulkanPlugin] Device interception " << (enabled ? "enabled" : "disabled") << std::endl;
        s_DeviceInterceptionEnabled = enabled;
    }
}
