using System;
using UnityEngine;

/// <summary>
/// Example usage of VulkanInterop.
/// This component shows how to initialize and use an external Vulkan device with Unity.
///
/// IMPORTANT: This must be executed BEFORE Unity initializes its graphics device.
/// There are two ways to do this:
/// 1. Use [RuntimeInitializeOnLoadMethod(RuntimeInitializeLoadType.BeforeSceneLoad)]
/// 2. Attach this to a GameObject in the very first scene that loads
/// </summary>
public class VulkanInteropExample : MonoBehaviour
{
    [Header("Device Interception Settings")]
    [Tooltip("Enable to provide your own Vulkan device to Unity")]
    public bool useExternalDevice = true;

    [Header("Runtime Info")]
    [SerializeField] private bool isExternalDeviceInitialized = false;
    [SerializeField] private string instanceHandle = "";
    [SerializeField] private string deviceHandle = "";
    [SerializeField] private string physicalDeviceHandle = "";

    // This is called very early, before Unity initializes graphics
    // Perfect time to set up device interception
    [RuntimeInitializeOnLoadMethod(RuntimeInitializeLoadType.BeforeSplashScreen)]
    private static void InitializeBeforeUnityGraphics()
    {
        Debug.Log("[VulkanInteropExample] BeforeSplashScreen - Setting up Vulkan device interception");

        // Enable device interception
        VulkanInterop.EnableDeviceInterception(true);

        // Initialize external device
        bool success = VulkanInterop.InitializeExternalDevice();

        if (success)
        {
            Debug.Log("[VulkanInteropExample] External Vulkan device is ready!");

            // Get device info
            IntPtr instance, device, physicalDevice;
            VulkanInterop.GetDeviceInfo(out instance, out device, out physicalDevice);

            Debug.Log($"[VulkanInteropExample] Your external Vulkan device handles:");
            Debug.Log($"  VkInstance: 0x{instance.ToInt64():X}");
            Debug.Log($"  VkDevice: 0x{device.ToInt64():X}");
            Debug.Log($"  VkPhysicalDevice: 0x{physicalDevice.ToInt64():X}");
            Debug.Log("[VulkanInteropExample] Unity will now use your external device for rendering!");
        }
        else
        {
            Debug.LogError("[VulkanInteropExample] Failed to initialize external device. Unity will create its own.");
        }
    }

    void Awake()
    {
        Debug.Log("[VulkanInteropExample] Awake - Graphics may already be initialized at this point");
    }

    void Start()
    {
        // At this point, Unity graphics is fully initialized
        // We can query the device info
        UpdateDeviceInfo();
    }

    void Update()
    {
        // Example: Issue a plugin event every frame
        // You can use this to perform custom Vulkan rendering
        // VulkanInterop.IssuePluginEvent(0);
    }

    private void UpdateDeviceInfo()
    {
        IntPtr instance, device, physicalDevice;
        VulkanInterop.GetDeviceInfo(out instance, out device, out physicalDevice);

        isExternalDeviceInitialized = (device != IntPtr.Zero);
        instanceHandle = $"0x{instance.ToInt64():X}";
        deviceHandle = $"0x{device.ToInt64():X}";
        physicalDeviceHandle = $"0x{physicalDevice.ToInt64():X}";
    }

    void OnGUI()
    {
        GUILayout.BeginArea(new Rect(10, 10, 400, 300));
        GUILayout.Box("Unity Vulkan Interop Example");

        GUILayout.Label($"Using External Device: {useExternalDevice}");
        GUILayout.Label($"Device Initialized: {isExternalDeviceInitialized}");

        if (isExternalDeviceInitialized)
        {
            GUILayout.Space(10);
            GUILayout.Label("External Vulkan Device Handles:");
            GUILayout.Label($"  VkInstance: {instanceHandle}");
            GUILayout.Label($"  VkDevice: {deviceHandle}");
            GUILayout.Label($"  VkPhysicalDevice: {physicalDeviceHandle}");
        }

        GUILayout.Space(10);
        GUILayout.Label("The external device is now being used by Unity for all rendering!");

        GUILayout.EndArea();
    }
}
