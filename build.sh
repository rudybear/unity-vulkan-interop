#!/bin/bash

# Unity Vulkan Interop - Build Script
# This script builds the native plugin for Unity

set -e

echo "======================================"
echo "Unity Vulkan Interop - Build Script"
echo "======================================"

# Check for Vulkan SDK
if [ -z "$VULKAN_SDK" ]; then
    echo "Warning: VULKAN_SDK environment variable not set"
    echo "Attempting to find Vulkan SDK..."

    if [ "$(uname)" == "Darwin" ]; then
        # macOS
        if [ -d "$HOME/VulkanSDK" ]; then
            export VULKAN_SDK=$(ls -d $HOME/VulkanSDK/*/macOS | tail -n 1)
            echo "Found Vulkan SDK at: $VULKAN_SDK"
        fi
    elif [ "$(expr substr $(uname -s) 1 5)" == "Linux" ]; then
        # Linux
        if [ -d "/usr/share/vulkan" ]; then
            echo "Found Vulkan installation"
        fi
    fi
fi

# Create build directory
echo ""
echo "Creating build directory..."
mkdir -p build
cd build

# Configure
echo ""
echo "Configuring CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
echo ""
echo "Building plugin..."
cmake --build . --config Release

# Check result
if [ $? -eq 0 ]; then
    echo ""
    echo "======================================"
    echo "✅ Build successful!"
    echo "======================================"
    echo ""
    echo "Plugin location:"

    if [ "$(uname)" == "Darwin" ]; then
        echo "  $(pwd)/libUnityVulkanInterop.bundle"
    elif [ "$(expr substr $(uname -s) 1 5)" == "Linux" ]; then
        echo "  $(pwd)/libUnityVulkanInterop.so"
    fi

    echo ""
    echo "Copy this file to your Unity project:"
    echo "  YourUnityProject/Assets/Plugins/"
    echo ""
else
    echo ""
    echo "❌ Build failed!"
    echo ""
    exit 1
fi
