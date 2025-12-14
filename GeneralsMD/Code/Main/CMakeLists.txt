if(WIN32)
    add_executable(z_generals WIN32)
else()
    add_executable(z_generals)
endif()

# Use a binary name that doesn't conflict with original game.
if("${CMAKE_SYSTEM}" MATCHES "Windows")
    set_target_properties(z_generals PROPERTIES OUTPUT_NAME GeneralsOnlineZH)
elseif(APPLE)
    set_target_properties(z_generals PROPERTIES OUTPUT_NAME "Generals Zero Hour")
else()
    set_target_properties(z_generals PROPERTIES OUTPUT_NAME GeneralsOnlineZH)
endif()

target_link_libraries(z_generals PRIVATE
    binkstub
    core_debug
    core_profile
    milesstub
    z_gameengine
    z_gameenginedevice
    zi_always
)

# Platform-specific libraries
if(WIN32)
    target_link_libraries(z_generals PRIVATE
        comctl32
        d3d8
        d3dx8
        dinput8
        dxguid
        imm32
        vfw32
        winmm
    )
elseif(APPLE)
    find_package(SDL2 REQUIRED)
    target_link_libraries(z_generals PRIVATE
        ${SDL2_LIBRARIES}
        ${MACOS_FRAMEWORKS}
    )
    target_include_directories(z_generals PRIVATE
        ${SDL2_INCLUDE_DIRS}
    )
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

if(WIN32)
    target_link_options(z_generals PRIVATE "/NODEFAULTLIB:libci.lib")
endif()

target_include_directories(z_generals PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}
)

if(APPLE)
    target_sources(z_generals PRIVATE
        MacMain.cpp
    )
else()
    target_sources(z_generals PRIVATE
        WinMain.cpp
        WinMain.h
    )
endif()

if(WIN32 OR "${CMAKE_SYSTEM}" MATCHES "Windows")
    # VS2005 and later adds default manifest, we need to turn it off to prevent conflict with custom manifest
    if(NOT IS_VS6_BUILD)
        target_link_options(z_generals PRIVATE
            "/MANIFEST:NO"
        )
    endif()

    target_sources(z_generals PRIVATE
        RTS.RC
    )
endif()
