cmake_minimum_required(VERSION 3.25)

# Use packagename_ROOT for FindPackage.
if(POLICY CMP0074)
    cmake_policy(SET CMP0074 NEW)
endif()

# Disable default MSVC setting CRT type so we can set it ourselves.
if(POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
endif()

# Disable default MSVC warning level so we can set it ourselves.
if(POLICY CMP0092)
    cmake_policy(SET CMP0092 NEW)
endif()

# Allow specifying MSVC debug configurations.
#if(POLICY CMP0141)
#    cmake_policy(SET CMP0141 NEW)
#endif()

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_SOURCE_DIR}/cmake/")

include(FeatureSummary)
include(CMakeDependentOption)

# We don't support in tree builds, so help people make the right choice.
if (CMAKE_BINARY_DIR STREQUAL CMAKE_SOURCE_DIR)
    message(FATAL_ERROR "Building in-source is not supported! Create a build dir and remove ${CMAKE_SOURCE_DIR}/CMakeCache.txt")
endif()

# Top level project, doesn't really affect anything.
project(genzh LANGUAGES C CXX)

# This file handles extra settings wanted/needed for different compilers.
include(cmake/compilers.cmake)

include(FetchContent)

# Find/Add build dependencies and stubs shared by all projects
if((WIN32 OR "${CMAKE_SYSTEM}" MATCHES "Windows") AND ${CMAKE_SIZEOF_VOID_P} EQUAL 4)
    include(cmake/miles.cmake)
    include(cmake/bink.cmake)
    include(cmake/dx8.cmake)
else()
    # For non-Windows platforms (Linux, macOS), create stub targets for Windows-specific libraries
    add_library(milesstub INTERFACE)
    add_library(binkstub INTERFACE)
    add_library(d3d8lib INTERFACE)
    
    # Add cross-platform alternatives for macOS and Linux
    if(APPLE)
        # macOS specific setup
        find_package(SDL2 REQUIRED)
        find_package(OpenAL REQUIRED)
        
        # Link Cocoa framework for macOS windowing
        find_library(COCOA_LIBRARY Cocoa REQUIRED)
        find_library(IOKIT_LIBRARY IOKit REQUIRED)
        find_library(COREVIDEO_LIBRARY CoreVideo REQUIRED)
        find_library(COREAUDIO_LIBRARY CoreAudio REQUIRED)
        find_library(AUDIOUNIT_LIBRARY AudioUnit REQUIRED)
        find_library(FORCEFEEDBACK_LIBRARY ForceFeedback REQUIRED)
        find_library(CARBON_LIBRARY Carbon REQUIRED)
        find_library(METAL_LIBRARY Metal REQUIRED)
        find_library(QUARTZCORE_LIBRARY QuartzCore REQUIRED)
        
        set(MACOS_FRAMEWORKS
            ${COCOA_LIBRARY}
            ${IOKIT_LIBRARY}
            ${COREVIDEO_LIBRARY}
            ${COREAUDIO_LIBRARY}
            ${AUDIOUNIT_LIBRARY}
            ${FORCEFEEDBACK_LIBRARY}
            ${CARBON_LIBRARY}
            ${METAL_LIBRARY}
            ${QUARTZCORE_LIBRARY}
        )
        
        target_link_libraries(milesstub INTERFACE ${OPENAL_LIBRARY} ${MACOS_FRAMEWORKS})
        target_link_libraries(binkstub INTERFACE ${SDL2_LIBRARIES})
        target_link_libraries(d3d8lib INTERFACE ${SDL2_LIBRARIES} ${MACOS_FRAMEWORKS})
        
        target_include_directories(milesstub INTERFACE ${OPENAL_INCLUDE_DIR})
        target_include_directories(binkstub INTERFACE ${SDL2_INCLUDE_DIRS})
        target_include_directories(d3d8lib INTERFACE ${SDL2_INCLUDE_DIRS})
        
        # Define macOS platform macro
        add_compile_definitions(PLATFORM_MACOS)
    elseif(UNIX)
        # Linux specific setup
        find_package(SDL2 REQUIRED)
        find_package(OpenAL REQUIRED)
        find_package(OpenGL REQUIRED)
        
        target_link_libraries(milesstub INTERFACE ${OPENAL_LIBRARY})
        target_link_libraries(binkstub INTERFACE ${SDL2_LIBRARIES})
        target_link_libraries(d3d8lib INTERFACE ${SDL2_LIBRARIES} ${OPENGL_LIBRARIES})
        
        target_include_directories(milesstub INTERFACE ${OPENAL_INCLUDE_DIR})
        target_include_directories(binkstub INTERFACE ${SDL2_INCLUDE_DIRS})
        target_include_directories(d3d8lib INTERFACE ${SDL2_INCLUDE_DIRS} ${OPENGL_INCLUDE_DIR})
        
        # Define Linux platform macro
        add_compile_definitions(PLATFORM_LINUX)
    endif()
endif()

# Define a dummy stlport target when not on VC6.
if (IS_VS6_BUILD)
    include(cmake/stlport.cmake)
else()
    add_library(stlport INTERFACE)
endif()

include(cmake/config.cmake)
include(cmake/gamespy.cmake)
include(cmake/lzhl.cmake)

if (IS_VS6_BUILD)
    # The original max sdk does not compile against a modern compiler.
    # If there is a desire to make this work, then a fixed max sdk needs to be created.
    add_subdirectory(Dependencies/MaxSDK)
endif()
add_subdirectory(Dependencies/Utility)
add_subdirectory(resources)

add_subdirectory(Core)

# Add main build targets
if(RTS_BUILD_ZEROHOUR)
    add_subdirectory(GeneralsMD)
endif()

if(RTS_BUILD_GENERALS)
    add_subdirectory(Generals)
endif()

feature_summary(WHAT ENABLED_FEATURES DESCRIPTION "Enabled features:")
feature_summary(WHAT DISABLED_FEATURES DESCRIPTION "Disabled features:")
