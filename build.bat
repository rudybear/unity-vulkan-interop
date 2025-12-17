@echo off
REM Unity Vulkan Interop - Build Script for Windows

echo ======================================
echo Unity Vulkan Interop - Build Script
echo ======================================

REM Check for Vulkan SDK
if "%VULKAN_SDK%"=="" (
    echo Error: VULKAN_SDK environment variable not set
    echo Please install Vulkan SDK from https://vulkan.lunarg.com/sdk/home
    exit /b 1
)

echo Using Vulkan SDK: %VULKAN_SDK%

REM Create build directory
echo.
echo Creating build directory...
if not exist build mkdir build
cd build

REM Configure
echo.
echo Configuring CMake...
cmake .. -G "Visual Studio 16 2019" -A x64

if %errorlevel% neq 0 (
    echo.
    echo Failed to configure CMake
    echo Try using: cmake .. -G "Visual Studio 17 2022" -A x64
    exit /b 1
)

REM Build
echo.
echo Building plugin...
cmake --build . --config Release

if %errorlevel% equ 0 (
    echo.
    echo ======================================
    echo Build successful!
    echo ======================================
    echo.
    echo Plugin location:
    echo   %CD%\Release\UnityVulkanInterop.dll
    echo.
    echo Copy this file to your Unity project:
    echo   YourUnityProject\Assets\Plugins\
    echo.
) else (
    echo.
    echo Build failed!
    echo.
    exit /b 1
)
