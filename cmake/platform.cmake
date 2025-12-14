# Platform detection and configuration for cross-platform builds
# This file handles platform-specific settings for Windows, macOS, and Linux

# Detect platform
if(WIN32)
    set(RTS_PLATFORM_WINDOWS TRUE)
    set(RTS_PLATFORM_NAME "Windows")
elseif(APPLE)
    set(RTS_PLATFORM_MACOS TRUE)
    set(RTS_PLATFORM_NAME "macOS")
elseif(UNIX)
    set(RTS_PLATFORM_LINUX TRUE)
    set(RTS_PLATFORM_NAME "Linux")
else()
    message(FATAL_ERROR "Unsupported platform")
endif()

message(STATUS "Building for platform: ${RTS_PLATFORM_NAME}")

# Platform-specific compile definitions
if(RTS_PLATFORM_WINDOWS)
    add_compile_definitions(RTS_PLATFORM_WINDOWS=1)
elseif(RTS_PLATFORM_MACOS)
    add_compile_definitions(RTS_PLATFORM_MACOS=1)
    add_compile_definitions(RTS_PLATFORM_UNIX=1)
elseif(RTS_PLATFORM_LINUX)
    add_compile_definitions(RTS_PLATFORM_LINUX=1)
    add_compile_definitions(RTS_PLATFORM_UNIX=1)
endif()

# Non-Windows platforms need SDL2 for window management and input
if(NOT RTS_PLATFORM_WINDOWS)
    find_package(SDL2 REQUIRED)
    find_package(OpenGL REQUIRED)
    
    # Create interface libraries for cross-platform dependencies
    add_library(platform_windowing INTERFACE)
    target_link_libraries(platform_windowing INTERFACE SDL2::SDL2 OpenGL::GL)
    
    # Audio - use OpenAL on non-Windows platforms
    find_package(OpenAL REQUIRED)
    add_library(platform_audio INTERFACE)
    target_link_libraries(platform_audio INTERFACE OpenAL::OpenAL)
else()
    # Windows uses native APIs
    add_library(platform_windowing INTERFACE)
    add_library(platform_audio INTERFACE)
endif()
