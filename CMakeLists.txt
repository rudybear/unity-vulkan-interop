cmake_minimum_required(VERSION 3.15)
project(UnityVulkanInterop)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Vulkan
find_package(Vulkan REQUIRED)

# Plugin source files
set(PLUGIN_SOURCES
    src/UnityVulkanPlugin.cpp
    src/VulkanDeviceManager.cpp
)

set(PLUGIN_HEADERS
    include/UnityVulkanPlugin.h
    include/VulkanDeviceManager.h
    include/IUnityInterface.h
    include/IUnityGraphics.h
    include/IUnityGraphicsVulkan.h
)

# Create shared library
add_library(UnityVulkanInterop SHARED ${PLUGIN_SOURCES} ${PLUGIN_HEADERS})

# Include directories
target_include_directories(UnityVulkanInterop PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${Vulkan_INCLUDE_DIRS}
)

# Link Vulkan
target_link_libraries(UnityVulkanInterop PRIVATE
    ${Vulkan_LIBRARIES}
)

# Platform-specific settings
if(WIN32)
    target_compile_definitions(UnityVulkanInterop PRIVATE UNITY_WIN=1)
elseif(APPLE)
    target_compile_definitions(UnityVulkanInterop PRIVATE UNITY_OSX=1)
    set_target_properties(UnityVulkanInterop PROPERTIES
        SUFFIX ".bundle"
    )
elseif(UNIX)
    target_compile_definitions(UnityVulkanInterop PRIVATE UNITY_LINUX=1)
endif()

# Output to Plugins folder
set_target_properties(UnityVulkanInterop PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/UnityProject/Assets/Plugins"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/UnityProject/Assets/Plugins"
)
