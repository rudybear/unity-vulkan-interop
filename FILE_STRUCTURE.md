# Project File Structure

Complete overview of all files in this project and their purposes.

## Root Directory

```
unityexternalvulkan/
│
├── README.md                      # Main documentation
├── QUICKSTART.md                  # 5-minute setup guide
├── INTEGRATION_GUIDE.md           # Detailed integration instructions
├── FILE_STRUCTURE.md              # This file - project overview
├── CMakeLists.txt                 # CMake build configuration
├── build.sh                       # Build script for macOS/Linux
├── build.bat                      # Build script for Windows
├── .gitignore                     # Git ignore rules
│
├── include/                       # C++ Header Files
│   ├── IUnityInterface.h          # Unity Plugin API - base interface
│   ├── IUnityGraphics.h           # Unity Graphics API interface
│   ├── IUnityGraphicsVulkan.h     # Unity Vulkan API (V1 and V2)
│   ├── VulkanDeviceManager.h      # External device manager header
│   └── UnityVulkanPlugin.h        # Plugin exported functions
│
├── src/                           # C++ Implementation Files
│   ├── VulkanDeviceManager.cpp    # External device creation/management
│   └── UnityVulkanPlugin.cpp      # Plugin implementation & interception
│
└── UnityProject/Assets/           # Unity C# Scripts
    └── Scripts/
        ├── VulkanInterop.cs       # C# wrapper for native plugin
        └── VulkanInteropExample.cs # Example usage script
```

## File Descriptions

### Documentation Files

| File | Purpose |
|------|---------|
| `README.md` | Complete documentation with build instructions, usage guide, troubleshooting |
| `QUICKSTART.md` | Fast 5-minute setup for getting started quickly |
| `INTEGRATION_GUIDE.md` | Detailed guide for integrating your own Vulkan library |
| `FILE_STRUCTURE.md` | This file - explains project structure |

### Build Files

| File | Purpose |
|------|---------|
| `CMakeLists.txt` | CMake configuration for building the native plugin |
| `build.sh` | Shell script to build on macOS/Linux |
| `build.bat` | Batch script to build on Windows |
| `.gitignore` | Git ignore patterns for build artifacts and IDE files |

### C++ Headers (`include/`)

| File | Purpose | Modify? |
|------|---------|---------|
| `IUnityInterface.h` | Unity's base plugin interface definition | ❌ No |
| `IUnityGraphics.h` | Unity's graphics device event callbacks | ❌ No |
| `IUnityGraphicsVulkan.h` | Unity's Vulkan-specific API (V1 and V2 interfaces) | ❌ No |
| `VulkanDeviceManager.h` | Manages your external Vulkan device | ✅ Yes - to integrate your library |
| `UnityVulkanPlugin.h` | Declares exported C functions for Unity | ⚠️ Maybe - if adding new features |

### C++ Implementation (`src/`)

| File | Purpose | Modify? |
|------|---------|---------|
| `VulkanDeviceManager.cpp` | Creates/manages external Vulkan device | ✅ **YES** - Main integration point |
| `UnityVulkanPlugin.cpp` | Plugin lifecycle, device interception logic | ⚠️ Maybe - for custom rendering |

### Unity C# Scripts (`UnityProject/Assets/Scripts/`)

| File | Purpose | Modify? |
|------|---------|---------|
| `VulkanInterop.cs` | C# wrapper for native plugin functions | ⚠️ Maybe - if adding new features |
| `VulkanInteropExample.cs` | Example showing how to use the plugin | ✅ Yes - customize for your needs |

## Key Integration Points

### For Using Your Own Vulkan Library

**Primary file to modify:**
- `src/VulkanDeviceManager.cpp` - Replace device creation with your library's device

**Optional modifications:**
- `include/VulkanDeviceManager.h` - Add your library's header includes
- `CMakeLists.txt` - Link your library
- `UnityProject/Assets/Scripts/VulkanInteropExample.cs` - Customize initialization

### For Custom Rendering

**Primary files to modify:**
- `src/UnityVulkanPlugin.cpp` - Implement `OnRenderEvent()` function
- `UnityProject/Assets/Scripts/VulkanInterop.cs` - Add C# methods for your rendering

## Build Output

After building, the plugin will be generated:

| Platform | Output Location | Output Name |
|----------|----------------|-------------|
| macOS | `build/` | `libUnityVulkanInterop.bundle` |
| Linux | `build/` | `libUnityVulkanInterop.so` |
| Windows | `build/Release/` | `UnityVulkanInterop.dll` |

**Important:** Copy the built plugin to `UnityProject/Assets/Plugins/` in your Unity project.

## Unity Interface Headers Explained

### IUnityInterface.h
- Base interface for all Unity plugins
- Defines `UnityPluginLoad()` and `UnityPluginUnload()`
- GUID-based interface retrieval system

### IUnityGraphics.h
- Graphics device lifecycle events
- `kUnityGfxDeviceEventInitialize` - Graphics initializing
- `kUnityGfxDeviceEventShutdown` - Graphics shutting down
- Graphics API detection (Vulkan, D3D11, Metal, etc.)

### IUnityGraphicsVulkan.h
- **IUnityGraphicsVulkan** (V1) - Basic Vulkan access
- **IUnityGraphicsVulkanV2** (V2) - Device interception support
  - `InterceptInitialization()` - Hook device creation
  - `GetInitializationData()` - Get Unity's Vulkan handles
  - `InterceptVulkanAPI()` - Hook Vulkan function calls

## Data Flow

### Plugin Load Sequence
```
1. Unity loads plugin → UnityPluginLoad()
2. Plugin retrieves IUnityGraphics interface
3. Plugin retrieves IUnityGraphicsVulkanV2 interface
4. Plugin registers device event callback
5. C# calls InitializeExternalVulkanDevice()
   → VulkanDeviceManager creates external device
6. Unity initializes graphics
   → OnGraphicsDeviceEvent(kUnityGfxDeviceEventInitialize)
   → OnVulkanInitializationCallback() called
   → Plugin provides external device to Unity
7. Unity uses external device for rendering ✅
```

### Device Interception Sequence
```
UnityVulkanPlugin.cpp
  └─ OnGraphicsDeviceEvent()
      └─ Registers: AddInterceptInitialization()
          └─ OnVulkanInitializationCallback()
              └─ Gets device from VulkanDeviceManager
                  └─ Provides to Unity via UnityVulkanInitilizationData
```

## Which Files Do I Need to Modify?

### Scenario 1: Using Your Existing Vulkan Library

**Must modify:**
- ✅ `src/VulkanDeviceManager.cpp` - Replace device creation

**Probably modify:**
- ⚠️ `CMakeLists.txt` - Link your library
- ⚠️ `include/VulkanDeviceManager.h` - Include your library's headers

**Don't need to modify:**
- ❌ `src/UnityVulkanPlugin.cpp`
- ❌ Unity interface headers
- ❌ C# scripts (unless customizing)

### Scenario 2: Adding Custom Rendering

**Must modify:**
- ✅ `src/UnityVulkanPlugin.cpp` - Implement `OnRenderEvent()`

**Probably modify:**
- ⚠️ `UnityProject/Assets/Scripts/VulkanInterop.cs` - Add rendering methods

**Don't need to modify:**
- ❌ `src/VulkanDeviceManager.cpp`
- ❌ Unity interface headers

### Scenario 3: Resource Sharing (Not Device Interception)

**Must modify:**
- ✅ `src/VulkanDeviceManager.cpp` - Enable external memory extensions
- ✅ `src/VulkanDeviceManager.cpp` - Implement `CreateSharedImage()`

**Probably modify:**
- ⚠️ `src/UnityVulkanPlugin.cpp` - Add resource sharing logic

## Dependencies

### Build Dependencies
- CMake 3.15+
- Vulkan SDK (headers + loader library)
- C++17 compiler

### Runtime Dependencies
- Vulkan runtime (driver)
- Unity 2020.3+ with Vulkan support

### Unity Dependencies
- Graphics API set to Vulkan
- Platform support for Vulkan (check Unity's platform requirements)

## Where to Start?

1. **Just want to test it?**
   → Follow `QUICKSTART.md`

2. **Want to integrate your library?**
   → Follow `INTEGRATION_GUIDE.md`
   → Focus on `src/VulkanDeviceManager.cpp`

3. **Want to understand the code?**
   → Start with `src/UnityVulkanPlugin.cpp`
   → Read Unity interface headers
   → Check example: `UnityProject/Assets/Scripts/VulkanInteropExample.cs`

4. **Want to add features?**
   → Modify `src/UnityVulkanPlugin.cpp` (native)
   → Modify `UnityProject/Assets/Scripts/VulkanInterop.cs` (C#)

## Need Help?

- Check `README.md` for detailed documentation
- Check `INTEGRATION_GUIDE.md` for integration steps
- Check `QUICKSTART.md` for quick setup
- See troubleshooting section in `README.md`
