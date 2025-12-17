# Quick Start Guide

Get up and running with Unity Vulkan device interception in 5 minutes.

## Prerequisites

- Vulkan SDK installed
- Unity 2020.3+ with Vulkan graphics API
- CMake 3.15+

## Build the Plugin

### macOS/Linux
```bash
./build.sh
```

### Windows
```cmd
build.bat
```

## Set Up Unity

1. **Copy the plugin** to `YourUnityProject/Assets/Plugins/`:
   - macOS: `libUnityVulkanInterop.bundle`
   - Linux: `libUnityVulkanInterop.so`
   - Windows: `UnityVulkanInterop.dll`

2. **Copy C# scripts** to `YourUnityProject/Assets/Scripts/`:
   - `VulkanInterop.cs`
   - `VulkanInteropExample.cs`

3. **Configure Unity for Vulkan**:
   - Edit → Project Settings → Player
   - Other Settings → Graphics APIs: Keep only **Vulkan**
   - Apply

4. **Add the example script**:
   - Create an empty GameObject in your scene
   - Add the `VulkanInteropExample` component

5. **Click Play!**

## What to Expect

In the Unity console, you should see:

```
[VulkanInteropExample] BeforeSplashScreen - Setting up Vulkan device interception
[VulkanDeviceManager] Initializing external Vulkan device...
[VulkanDeviceManager] External Vulkan device initialized successfully
[UnityVulkanPlugin] Providing external Vulkan device to Unity
```

In the Game view, you'll see an overlay showing your device handles.

## Next Steps

### Option 1: Use Your Own Vulkan Library

Edit `src/VulkanDeviceManager.cpp`:

```cpp
bool VulkanDeviceManager::InitializeExternalDevice()
{
    // Replace device creation with your library:
    m_instance = YourLibrary::GetVkInstance();
    m_device = YourLibrary::GetVkDevice();
    m_physicalDevice = YourLibrary::GetVkPhysicalDevice();
    m_graphicsQueue = YourLibrary::GetVkQueue();
    m_queueFamilyIndex = YourLibrary::GetQueueFamilyIndex();

    m_initialized = true;
    return true;
}
```

See `INTEGRATION_GUIDE.md` for detailed instructions.

### Option 2: Custom Rendering

Implement rendering logic in `UnityVulkanPlugin.cpp`:

```cpp
static void UNITY_INTERFACE_API OnRenderEvent(int eventID, void* data)
{
    // Your Vulkan rendering code here
    // Access the device via s_DeviceManager
}
```

Call from C#:
```csharp
VulkanInterop.IssuePluginEvent(eventID);
```

## Verification

### Check Plugin Loaded
Console should show:
```
[UnityVulkanPlugin] Plugin loaded
```

### Check Device Interception
Console should show:
```
[UnityVulkanPlugin] Providing external Vulkan device to Unity
```

### Check Device Handles
In the Game view GUI, verify the device handles are non-zero.

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Plugin not loading | Check it's in `Assets/Plugins/` |
| Device interception fails | Ensure initialization happens before Unity graphics init |
| Build errors | Verify Vulkan SDK is installed and `VULKAN_SDK` is set |
| Crashes on shutdown | Don't destroy Vulkan objects in your library cleanup |

## Key Files

- `src/VulkanDeviceManager.cpp` - **Edit this** to use your Vulkan library
- `src/UnityVulkanPlugin.cpp` - Main plugin logic
- `UnityProject/Assets/Scripts/VulkanInterop.cs` - C# wrapper
- `README.md` - Full documentation
- `INTEGRATION_GUIDE.md` - Detailed integration steps

## How It Works (Simplified)

```
Your Code
    ↓
Initialize External Device (VulkanDeviceManager)
    ↓
Unity Starts Graphics Init
    ↓
Plugin Intercepts (OnVulkanInitializationCallback)
    ↓
Plugin Provides Your Device to Unity
    ↓
Unity Uses Your Device for Rendering ✅
```

## What's Next?

1. **Integrate your library** - See `INTEGRATION_GUIDE.md`
2. **Add custom rendering** - Implement `OnRenderEvent()`
3. **Share resources** - Use external memory extensions
4. **Test thoroughly** - Verify device handles match

## Support

- Full documentation: `README.md`
- Integration guide: `INTEGRATION_GUIDE.md`
- Example code: `UnityProject/Assets/Scripts/VulkanInteropExample.cs`

---

**Ready to integrate?** Start with `INTEGRATION_GUIDE.md` for step-by-step instructions on connecting your Vulkan library.
