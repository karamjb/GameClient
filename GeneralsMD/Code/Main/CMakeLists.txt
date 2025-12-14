# Platform-specific executable type
if(RTS_PLATFORM_WINDOWS)
    add_executable(z_generals WIN32)
else()
    add_executable(z_generals)
endif()

# Use a binary name that doesn't conflict with original game.
set_target_properties(z_generals PROPERTIES OUTPUT_NAME GeneralsOnlineZH)

# Platform-specific libraries
if(RTS_PLATFORM_WINDOWS)
    target_link_libraries(z_generals PRIVATE
        binkstub
        comctl32
        core_debug
        core_profile
        d3d8
        d3dx8
        dinput8
        dxguid
        imm32
        milesstub
        vfw32
        winmm
        z_gameengine
        z_gameenginedevice
        zi_always
    )
    target_link_options(z_generals PRIVATE "/NODEFAULTLIB:libci.lib")
else()
    # macOS and Linux
    target_link_libraries(z_generals PRIVATE
        core_debug
        core_profile
        z_gameengine
        z_gameenginedevice
        zi_always
        SDL2::SDL2
        ${OPENGL_LIBRARIES}
    )
    
    if(APPLE)
        # macOS-specific frameworks
        find_library(COCOA_FRAMEWORK Cocoa REQUIRED)
        find_library(IOKIT_FRAMEWORK IOKit REQUIRED)
        find_library(COREVIDEO_FRAMEWORK CoreVideo REQUIRED)
        target_link_libraries(z_generals PRIVATE
            ${COCOA_FRAMEWORK}
            ${IOKIT_FRAMEWORK}
            ${COREVIDEO_FRAMEWORK}
        )
    else()
        # Linux-specific libraries
        target_link_libraries(z_generals PRIVATE
            pthread
            dl
        )
    endif()
endif()

# TODO Originally referred to build host and user, replace with git info perhaps?
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/GeneratedVersion.h
"#pragma once

#define VERSION_LOCALBUILDNUM 0
#define VERSION_BUILDUSER \"\"
#define VERSION_BUILDLOC \"\"
"
)

# Based on original binary values for these variables.
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/BuildVersion.h
"#pragma once

#define VERSION_MAJOR 1
#define VERSION_MINOR 4
#define VERSION_BUILDNUM 601
"
)

target_include_directories(z_generals PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}
)

# Platform-specific source files
if(RTS_PLATFORM_WINDOWS)
    target_sources(z_generals PRIVATE
        WinMain.cpp
        WinMain.h
    )
    
    # VS2005 and later adds default manifest, we need to turn it off to prevent conflict with custom manifest
    if(NOT IS_VS6_BUILD)
        target_link_options(z_generals PRIVATE
            "/MANIFEST:NO"
        )
    endif()

    target_sources(z_generals PRIVATE
        RTS.RC
    )
else()
    # SDL-based entry point for macOS and Linux
    target_sources(z_generals PRIVATE
        SDL/SDLMain.cpp
        SDL/SDLMain.h
    )
    
    target_include_directories(z_generals PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/SDL
    )
endif()
