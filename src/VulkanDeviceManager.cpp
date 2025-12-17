#include "VulkanDeviceManager.h"
#include <cstring>
#include <iostream>

VulkanDeviceManager::VulkanDeviceManager()
    : m_instance(VK_NULL_HANDLE)
    , m_physicalDevice(VK_NULL_HANDLE)
    , m_device(VK_NULL_HANDLE)
    , m_graphicsQueue(VK_NULL_HANDLE)
    , m_queueFamilyIndex(0)
    , m_initialized(false)
{
}

VulkanDeviceManager::~VulkanDeviceManager()
{
    Cleanup();
}

bool VulkanDeviceManager::InitializeExternalDevice()
{
    if (m_initialized)
        return true;

    std::cout << "[VulkanDeviceManager] Initializing external Vulkan device..." << std::endl;

    if (!CreateInstance())
    {
        std::cerr << "[VulkanDeviceManager] Failed to create Vulkan instance" << std::endl;
        return false;
    }

    if (!SelectPhysicalDevice())
    {
        std::cerr << "[VulkanDeviceManager] Failed to select physical device" << std::endl;
        return false;
    }

    if (!CreateLogicalDevice())
    {
        std::cerr << "[VulkanDeviceManager] Failed to create logical device" << std::endl;
        return false;
    }

    m_initialized = true;
    std::cout << "[VulkanDeviceManager] External Vulkan device initialized successfully" << std::endl;
    return true;
}

void VulkanDeviceManager::Cleanup()
{
    if (m_device != VK_NULL_HANDLE)
    {
        vkDestroyDevice(m_device, nullptr);
        m_device = VK_NULL_HANDLE;
    }

    if (m_instance != VK_NULL_HANDLE)
    {
        vkDestroyInstance(m_instance, nullptr);
        m_instance = VK_NULL_HANDLE;
    }

    m_initialized = false;
}

bool VulkanDeviceManager::CreateInstance()
{
    VkApplicationInfo appInfo = {};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "Unity Vulkan Interop";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "Unity";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_2;

    // Add required extensions
    m_instanceExtensions.clear();
#ifdef __APPLE__
    m_instanceExtensions.push_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
    m_instanceExtensions.push_back("VK_KHR_get_physical_device_properties2");
#endif

    VkInstanceCreateInfo createInfo = {};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;
    createInfo.enabledExtensionCount = static_cast<uint32_t>(m_instanceExtensions.size());
    createInfo.ppEnabledExtensionNames = m_instanceExtensions.data();
    createInfo.enabledLayerCount = 0;

#ifdef __APPLE__
    createInfo.flags = VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
#endif

    VkResult result = vkCreateInstance(&createInfo, nullptr, &m_instance);
    if (result != VK_SUCCESS)
    {
        std::cerr << "[VulkanDeviceManager] vkCreateInstance failed: " << result << std::endl;
        return false;
    }

    return true;
}

bool VulkanDeviceManager::SelectPhysicalDevice()
{
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(m_instance, &deviceCount, nullptr);

    if (deviceCount == 0)
    {
        std::cerr << "[VulkanDeviceManager] No Vulkan devices found" << std::endl;
        return false;
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(m_instance, &deviceCount, devices.data());

    // Select first suitable device
    for (const auto& device : devices)
    {
        VkPhysicalDeviceProperties deviceProperties;
        vkGetPhysicalDeviceProperties(device, &deviceProperties);

        std::cout << "[VulkanDeviceManager] Found device: " << deviceProperties.deviceName << std::endl;

        // Check if device has graphics queue
        uint32_t queueFamilyIndex = FindQueueFamily(device);
        if (queueFamilyIndex != UINT32_MAX)
        {
            m_physicalDevice = device;
            m_queueFamilyIndex = queueFamilyIndex;
            std::cout << "[VulkanDeviceManager] Selected device: " << deviceProperties.deviceName << std::endl;
            return true;
        }
    }

    std::cerr << "[VulkanDeviceManager] No suitable device found" << std::endl;
    return false;
}

bool VulkanDeviceManager::CreateLogicalDevice()
{
    float queuePriority = 1.0f;

    VkDeviceQueueCreateInfo queueCreateInfo = {};
    queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
    queueCreateInfo.queueFamilyIndex = m_queueFamilyIndex;
    queueCreateInfo.queueCount = 1;
    queueCreateInfo.pQueuePriorities = &queuePriority;

    // Add required device extensions
    m_deviceExtensions.clear();
#ifdef __APPLE__
    m_deviceExtensions.push_back("VK_KHR_portability_subset");
#endif
    // Add external memory extensions for resource sharing
    m_deviceExtensions.push_back(VK_KHR_EXTERNAL_MEMORY_EXTENSION_NAME);
    m_deviceExtensions.push_back(VK_KHR_EXTERNAL_SEMAPHORE_EXTENSION_NAME);

    VkPhysicalDeviceFeatures deviceFeatures = {};

    VkDeviceCreateInfo createInfo = {};
    createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    createInfo.pQueueCreateInfos = &queueCreateInfo;
    createInfo.queueCreateInfoCount = 1;
    createInfo.pEnabledFeatures = &deviceFeatures;
    createInfo.enabledExtensionCount = static_cast<uint32_t>(m_deviceExtensions.size());
    createInfo.ppEnabledExtensionNames = m_deviceExtensions.data();
    createInfo.enabledLayerCount = 0;

    VkResult result = vkCreateDevice(m_physicalDevice, &createInfo, nullptr, &m_device);
    if (result != VK_SUCCESS)
    {
        std::cerr << "[VulkanDeviceManager] vkCreateDevice failed: " << result << std::endl;
        return false;
    }

    vkGetDeviceQueue(m_device, m_queueFamilyIndex, 0, &m_graphicsQueue);

    return true;
}

uint32_t VulkanDeviceManager::FindQueueFamily(VkPhysicalDevice device)
{
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());

    for (uint32_t i = 0; i < queueFamilyCount; i++)
    {
        if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
        {
            return i;
        }
    }

    return UINT32_MAX;
}

bool VulkanDeviceManager::CreateSharedImage(VkImage unityImage, VkDeviceMemory& outSharedMemory)
{
    // This would be used for resource sharing approach
    // Implementation depends on your specific use case
    std::cout << "[VulkanDeviceManager] Shared image creation not yet implemented" << std::endl;
    return false;
}
