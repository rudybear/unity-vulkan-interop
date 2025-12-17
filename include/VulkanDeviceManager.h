#pragma once

#include <vulkan/vulkan.h>
#include <vector>
#include <string>

class VulkanDeviceManager
{
public:
    VulkanDeviceManager();
    ~VulkanDeviceManager();

    // Initialize your external Vulkan device
    bool InitializeExternalDevice();

    // Cleanup
    void Cleanup();

    // Get device info to provide to Unity
    VkInstance GetInstance() const { return m_instance; }
    VkPhysicalDevice GetPhysicalDevice() const { return m_physicalDevice; }
    VkDevice GetDevice() const { return m_device; }
    VkQueue GetGraphicsQueue() const { return m_graphicsQueue; }
    uint32_t GetQueueFamilyIndex() const { return m_queueFamilyIndex; }

    // Check if external device is initialized
    bool IsInitialized() const { return m_initialized; }

    // Alternative: Share resources with Unity's device
    bool CreateSharedImage(VkImage unityImage, VkDeviceMemory& outSharedMemory);

private:
    bool CreateInstance();
    bool SelectPhysicalDevice();
    bool CreateLogicalDevice();
    uint32_t FindQueueFamily(VkPhysicalDevice device);

    VkInstance m_instance;
    VkPhysicalDevice m_physicalDevice;
    VkDevice m_device;
    VkQueue m_graphicsQueue;
    uint32_t m_queueFamilyIndex;
    bool m_initialized;

    std::vector<const char*> m_instanceExtensions;
    std::vector<const char*> m_deviceExtensions;
};
