if(WIN32)
    add_executable(g_generals WIN32)
else()
    add_executable(g_generals)
endif()

# Use a binary name that doesn't conflict with original game.
if("${CMAKE_SYSTEM}" MATCHES "Windows")
    set_target_properties(g_generals PROPERTIES OUTPUT_NAME generalsv)
elseif(APPLE)
    set_target_properties(g_generals PROPERTIES OUTPUT_NAME "Generals")
else()
    set_target_properties(g_generals PROPERTIES OUTPUT_NAME generalsv)
endif()

target_link_libraries(g_generals PRIVATE
    binkstub
    g_gameengine
    g_gameenginedevice
    gi_always
    milesstub
)

# Platform-specific libraries
if(WIN32)
    target_link_libraries(g_generals PRIVATE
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
    target_link_libraries(g_generals PRIVATE
        ${SDL2_LIBRARIES}
        ${MACOS_FRAMEWORKS}
    )
    target_include_directories(g_generals PRIVATE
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
if (IS_VS6_BUILD)
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/BuildVersion.h
"#pragma once

#define VERSION_MAJOR 1
#define VERSION_MINOR 7
#define VERSION_BUILDNUM 601
"
)
else()
file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/BuildVersion.h
"#pragma once

#define VERSION_MAJOR 1
#define VERSION_MINOR 8
#define VERSION_BUILDNUM 601
"
)
endif()

if(WIN32)
    target_link_options(g_generals PRIVATE "/NODEFAULTLIB:libci.lib")
endif()

target_include_directories(g_generals PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}
    ${CMAKE_BINARY_DIR}/Code/Libraries
)

if(APPLE)
    target_sources(g_generals PRIVATE
        MacMain.cpp
    )
else()
    target_sources(g_generals PRIVATE
        WinMain.cpp
        WinMain.h
    )
endif()

if(WIN32 OR "${CMAKE_SYSTEM}" MATCHES "Windows")
    # VS2005 and later adds default manifest, we need to turn it off to prevent conflict with custom manifest
    if(NOT IS_VS6_BUILD)
        target_link_options(g_generals PRIVATE
            "/MANIFEST:NO"
        )
    endif()

    target_sources(g_generals PRIVATE
        RTS.RC
    )
endif()
