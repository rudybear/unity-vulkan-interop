using System;
using System.Runtime.InteropServices;
using UnityEngine;

/// <summary>
/// C# wrapper for the Unity Vulkan Interop native plugin.
/// This allows you to provide your own external Vulkan device to Unity.
/// </summary>
public class VulkanInterop : MonoBehaviour
{
    // Native plugin name (without extension)
#if UNITY_IOS || UNITY_TVOS
    private const string PluginName = "__Internal";
#else
    private const string PluginName = "UnityVulkanInterop";
#endif

    // Native function imports
    [DllImport(PluginName)]
    private static extern IntPtr GetRenderEventFunc();

    [DllImport(PluginName)]
    private static extern bool InitializeExternalVulkanDevice();

    [DllImport(PluginName)]
    private static extern void GetExternalDeviceInfo(out IntPtr outInstance, out IntPtr outDevice, out IntPtr outPhysicalDevice);

    [DllImport(PluginName)]
    private static extern void SetDeviceInterceptionEnabled(bool enabled);

    // Public API

    /// <summary>
    /// Enable or disable device interception.
    /// Must be called BEFORE Unity initializes graphics (typically in Awake).
    /// </summary>
    public static void EnableDeviceInterception(bool enabled)
    {
        Debug.Log($"[VulkanInterop] Setting device interception to: {enabled}");
        SetDeviceInterceptionEnabled(enabled);
    }

    /// <summary>
    /// Initialize your external Vulkan device.
    /// Must be called BEFORE Unity initializes graphics (typically in Awake).
    /// </summary>
    /// <returns>True if successful</returns>
    public static bool InitializeExternalDevice()
    {
        Debug.Log("[VulkanInterop] Initializing external Vulkan device...");
        bool result = InitializeExternalVulkanDevice();

        if (result)
        {
            Debug.Log("[VulkanInterop] External Vulkan device initialized successfully");
        }
        else
        {
            Debug.LogError("[VulkanInterop] Failed to initialize external Vulkan device");
        }

        return result;
    }

    /// <summary>
    /// Get information about the external Vulkan device.
    /// </summary>
    public static void GetDeviceInfo(out IntPtr instance, out IntPtr device, out IntPtr physicalDevice)
    {
        GetExternalDeviceInfo(out instance, out device, out physicalDevice);

        Debug.Log($"[VulkanInterop] Device Info:");
        Debug.Log($"  Instance: 0x{instance.ToInt64():X}");
        Debug.Log($"  Device: 0x{device.ToInt64():X}");
        Debug.Log($"  Physical Device: 0x{physicalDevice.ToInt64():X}");
    }

    /// <summary>
    /// Issue a plugin event on the render thread.
    /// </summary>
    public static void IssuePluginEvent(int eventID)
    {
        GL.IssuePluginEvent(GetRenderEventFunc(), eventID);
    }
}
