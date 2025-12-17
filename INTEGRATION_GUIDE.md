# Integration Guide: Using Your Own Vulkan Library

This guide shows you how to integrate your existing Vulkan device with Unity using this plugin.

## Overview

There are two approaches:

1. **Provide your device to Unity** - Unity uses YOUR VkDevice for rendering
2. **Share resources** - Unity creates its own device, you share resources

This guide covers both approaches.

---

## Approach 1: Provide Your Device to Unity (Recommended)

This is what OpenXR does. Unity will use your existing Vulkan device for all rendering.

### Step 1: Modify VulkanDeviceManager.h

Add your library's header and replace device members:

```cpp
#pragma once

#include <vulkan/vulkan.h>
#include "YourVulkanLibrary.h"  // Your library header

class VulkanDeviceManager
{
public:
    VulkanDeviceManager();
    ~VulkanDeviceManager();

    // Initialize using YOUR library's device
    bool InitializeExternalDevice();
    void Cleanup();

    // Getters - return your library's handles
    VkInstance GetInstance() const { return m_instance; }
    VkPhysicalDevice GetPhysicalDevice() const { return m_physicalDevice; }
    VkDevice GetDevice() const { return m_device; }
    VkQueue GetGraphicsQueue() const { return m_graphicsQueue; }
    uint32_t GetQueueFamilyIndex() const { return m_queueFamilyIndex; }

    bool IsInitialized() const { return m_initialized; }

private:
    // These will be populated from your library
    VkInstance m_instance;
    VkPhysicalDevice m_physicalDevice;
    VkDevice m_device;
    VkQueue m_graphicsQueue;
    uint32_t m_queueFamilyIndex;
    bool m_initialized;

    // Optional: Keep reference to your library
    YourVulkanLibrary* m_yourLibrary;
};
```

### Step 2: Modify VulkanDeviceManager.cpp

Replace device creation with your library's device:

```cpp
#include "VulkanDeviceManager.h"
#include <iostream>

VulkanDeviceManager::VulkanDeviceManager()
    : m_instance(VK_NULL_HANDLE)
    , m_physicalDevice(VK_NULL_HANDLE)
    , m_device(VK_NULL_HANDLE)
    , m_graphicsQueue(VK_NULL_HANDLE)
    , m_queueFamilyIndex(0)
    , m_initialized(false)
    , m_yourLibrary(nullptr)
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

    std::cout << "[VulkanDeviceManager] Getting device from your library..." << std::endl;

    // Option A: Your library has a singleton or global instance
    m_yourLibrary = YourVulkanLibrary::GetInstance();

    // Option B: Create your library instance
    // m_yourLibrary = new YourVulkanLibrary();
    // if (!m_yourLibrary->Initialize()) {
    //     return false;
    // }

    // Get Vulkan handles from your library
    m_instance = m_yourLibrary->GetVkInstance();
    m_physicalDevice = m_yourLibrary->GetVkPhysicalDevice();
    m_device = m_yourLibrary->GetVkDevice();
    m_graphicsQueue = m_yourLibrary->GetVkQueue();
    m_queueFamilyIndex = m_yourLibrary->GetQueueFamilyIndex();

    // Verify we got valid handles
    if (m_instance == VK_NULL_HANDLE ||
        m_device == VK_NULL_HANDLE ||
        m_physicalDevice == VK_NULL_HANDLE)
    {
        std::cerr << "[VulkanDeviceManager] Invalid Vulkan handles from library" << std::endl;
        return false;
    }

    m_initialized = true;

    std::cout << "[VulkanDeviceManager] Successfully got device from your library:" << std::endl;
    std::cout << "  Instance: " << m_instance << std::endl;
    std::cout << "  Physical Device: " << m_physicalDevice << std::endl;
    std::cout << "  Device: " << m_device << std::endl;
    std::cout << "  Queue Family: " << m_queueFamilyIndex << std::endl;

    return true;
}

void VulkanDeviceManager::Cleanup()
{
    // IMPORTANT: Don't destroy the Vulkan objects!
    // Your library owns them and will clean them up.

    // Just clear our references
    m_instance = VK_NULL_HANDLE;
    m_physicalDevice = VK_NULL_HANDLE;
    m_device = VK_NULL_HANDLE;
    m_graphicsQueue = VK_NULL_HANDLE;
    m_initialized = false;

    // Optional: Clean up your library instance if you created it
    // if (m_yourLibrary) {
    //     delete m_yourLibrary;
    //     m_yourLibrary = nullptr;
    // }
}
```

### Step 3: Update CMakeLists.txt

Link your library:

```cmake
# Find your Vulkan library
find_library(YOUR_VULKAN_LIB
    NAMES YourVulkanLibrary
    PATHS
        /path/to/your/lib
        ${CMAKE_CURRENT_SOURCE_DIR}/../YourLib/lib
)

# Or if it's a CMake project
# add_subdirectory(../YourVulkanLibrary YourLib)

# Include your library headers
target_include_directories(UnityVulkanInterop PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${Vulkan_INCLUDE_DIRS}
    /path/to/your/library/include  # Add your include path
)

# Link your library
target_link_libraries(UnityVulkanInterop PRIVATE
    ${Vulkan_LIBRARIES}
    ${YOUR_VULKAN_LIB}  # Add your library
)
```

### Step 4: Initialize Your Library First

In your C# code:

```csharp
[RuntimeInitializeOnLoadMethod(RuntimeInitializeLoadType.BeforeSplashScreen)]
static void InitializeVulkan()
{
    // IMPORTANT: Initialize your library's device BEFORE calling Unity's function
    // This could be a P/Invoke call to your library:
    // YourLibraryInit();

    // Then initialize the Unity plugin (which will get your device)
    VulkanInterop.EnableDeviceInterception(true);
    bool success = VulkanInterop.InitializeExternalDevice();

    if (success)
    {
        Debug.Log("Unity will use your library's Vulkan device!");
    }
}
```

### Step 5: Build and Test

```bash
./build.sh  # or build.bat on Windows
```

---

## Approach 2: Share Resources Between Devices

If you can't provide your device to Unity (e.g., your device uses different extensions), you can share resources.

### Requirements

Both devices must:
- Use the same VkPhysicalDevice
- Support external memory extensions
- Support external semaphore extensions

### Step 1: Enable External Memory Extensions

Modify `VulkanDeviceManager.cpp`:

```cpp
bool VulkanDeviceManager::CreateLogicalDevice()
{
    // ... existing code ...

    // Add external memory extensions
    m_deviceExtensions.push_back(VK_KHR_EXTERNAL_MEMORY_EXTENSION_NAME);
    m_deviceExtensions.push_back(VK_KHR_EXTERNAL_SEMAPHORE_EXTENSION_NAME);

#ifdef _WIN32
    m_deviceExtensions.push_back(VK_KHR_EXTERNAL_MEMORY_WIN32_EXTENSION_NAME);
    m_deviceExtensions.push_back(VK_KHR_EXTERNAL_SEMAPHORE_WIN32_EXTENSION_NAME);
#else
    m_deviceExtensions.push_back(VK_KHR_EXTERNAL_MEMORY_FD_EXTENSION_NAME);
    m_deviceExtensions.push_back(VK_KHR_EXTERNAL_SEMAPHORE_FD_EXTENSION_NAME);
#endif

    // ... rest of device creation ...
}
```

### Step 2: Create Shared Images

```cpp
// In VulkanDeviceManager.cpp
bool VulkanDeviceManager::CreateSharedImage(VkImage unityImage, VkDeviceMemory& outSharedMemory)
{
    // Get Unity's device
    UnityVulkanInitilizationData unityData = s_VulkanGraphics->GetInitializationData();

    // Create external memory info
    VkExternalMemoryImageCreateInfo externalInfo = {};
    externalInfo.sType = VK_STRUCTURE_TYPE_EXTERNAL_MEMORY_IMAGE_CREATE_INFO;

#ifdef _WIN32
    externalInfo.handleTypes = VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_BIT;
#else
    externalInfo.handleTypes = VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT;
#endif

    // Create shared image
    VkImageCreateInfo imageInfo = {};
    imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    imageInfo.pNext = &externalInfo;
    imageInfo.imageType = VK_IMAGE_TYPE_2D;
    imageInfo.format = VK_FORMAT_R8G8B8A8_UNORM;
    imageInfo.extent = {1920, 1080, 1};
    imageInfo.mipLevels = 1;
    imageInfo.arrayLayers = 1;
    imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    imageInfo.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    VkImage sharedImage;
    VkResult result = vkCreateImage(m_device, &imageInfo, nullptr, &sharedImage);
    if (result != VK_SUCCESS)
        return false;

    // Get memory requirements
    VkMemoryRequirements memReqs;
    vkGetImageMemoryRequirements(m_device, sharedImage, &memReqs);

    // Allocate exportable memory
    VkExportMemoryAllocateInfo exportInfo = {};
    exportInfo.sType = VK_STRUCTURE_TYPE_EXPORT_MEMORY_ALLOCATE_INFO;
    exportInfo.handleTypes = externalInfo.handleTypes;

    VkMemoryAllocateInfo allocInfo = {};
    allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocInfo.pNext = &exportInfo;
    allocInfo.allocationSize = memReqs.size;
    allocInfo.memoryTypeIndex = FindMemoryType(memReqs.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

    result = vkAllocateMemory(m_device, &allocInfo, nullptr, &outSharedMemory);
    if (result != VK_SUCCESS)
    {
        vkDestroyImage(m_device, sharedImage, nullptr);
        return false;
    }

    vkBindImageMemory(m_device, sharedImage, outSharedMemory, 0);
    return true;
}
```

### Step 3: Export/Import Memory Handle

```cpp
// Export from your device
#ifdef _WIN32
VkMemoryGetWin32HandleInfoKHR handleInfo = {};
handleInfo.sType = VK_STRUCTURE_TYPE_MEMORY_GET_WIN32_HANDLE_INFO_KHR;
handleInfo.memory = yourMemory;
handleInfo.handleType = VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_WIN32_BIT;

HANDLE handle;
vkGetMemoryWin32HandleKHR(m_device, &handleInfo, &handle);
#else
VkMemoryGetFdInfoKHR handleInfo = {};
handleInfo.sType = VK_STRUCTURE_TYPE_MEMORY_GET_FD_INFO_KHR;
handleInfo.memory = yourMemory;
handleInfo.handleType = VK_EXTERNAL_MEMORY_HANDLE_TYPE_OPAQUE_FD_BIT;

int fd;
vkGetMemoryFdKHR(m_device, &handleInfo, &fd);
#endif

// Import into Unity's device
// (You'll need to call Vulkan functions on Unity's device via IUnityGraphicsVulkan)
```

---

## Example: Integration with Hypothetical Library

Let's say you have a library called "MyVulkanRenderer":

```cpp
// MyVulkanRenderer API
class MyVulkanRenderer {
public:
    static MyVulkanRenderer* Instance();

    VkInstance GetInstance();
    VkPhysicalDevice GetPhysicalDevice();
    VkDevice GetDevice();
    VkQueue GetGraphicsQueue();
    uint32_t GetQueueFamilyIndex();
};
```

Your integration would be:

```cpp
// In VulkanDeviceManager.cpp
bool VulkanDeviceManager::InitializeExternalDevice()
{
    MyVulkanRenderer* renderer = MyVulkanRenderer::Instance();

    m_instance = renderer->GetInstance();
    m_physicalDevice = renderer->GetPhysicalDevice();
    m_device = renderer->GetDevice();
    m_graphicsQueue = renderer->GetGraphicsQueue();
    m_queueFamilyIndex = renderer->GetQueueFamilyIndex();

    m_initialized = (m_device != VK_NULL_HANDLE);
    return m_initialized;
}

void VulkanDeviceManager::Cleanup()
{
    // Don't destroy anything - MyVulkanRenderer owns the device
    m_initialized = false;
}
```

That's it! Unity will now use MyVulkanRenderer's Vulkan device.

---

## Common Issues

### Issue: Device Handle is NULL

**Cause**: Your library's device isn't initialized yet

**Solution**: Initialize your library BEFORE calling `VulkanInterop.InitializeExternalDevice()`

### Issue: Crashes on Shutdown

**Cause**: Double-free of Vulkan objects

**Solution**: Don't call `vkDestroyDevice()` in Cleanup() - your library owns the device

### Issue: Unity Creates Its Own Device

**Cause**: Initialization happens too late

**Solution**: Use `RuntimeInitializeOnLoadMethod(RuntimeInitializeLoadType.BeforeSplashScreen)`

---

## Testing Your Integration

1. Add debug logging to verify device handles:

```cpp
std::cout << "Instance: " << m_instance << std::endl;
std::cout << "Device: " << m_device << std::endl;
```

2. Check Unity console for:
```
[UnityVulkanPlugin] Providing external Vulkan device to Unity
```

3. Verify the device handles match your library's handles

---

## Need Help?

Check the main README.md for troubleshooting tips and references.
