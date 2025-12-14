if(WIN32 OR "${CMAKE_SYSTEM}" MATCHES "Windows")
    add_executable(g_generals WIN32)
else()
    add_executable(g_generals)
endif()

# Use a binary name that doesn't conflict with original game.
if("${CMAKE_SYSTEM}" MATCHES "Windows")
    set_target_properties(g_generals PROPERTIES OUTPUT_NAME generalsv)
else()
    set_target_properties(g_generals PROPERTIES OUTPUT_NAME generalsv)
endif()

# Common libraries
target_link_libraries(g_generals PRIVATE
    g_gameengine
    g_gameenginedevice
    gi_always
)

if(WIN32 OR "${CMAKE_SYSTEM}" MATCHES "Windows")
    target_link_libraries(g_generals PRIVATE
        binkstub
        comctl32
        d3d8
        d3dx8
        dinput8
        dxguid
        imm32
        milesstub
        vfw32
        winmm
    )
    
    target_link_options(g_generals PRIVATE "/NODEFAULTLIB:libci.lib")

    target_sources(g_generals PRIVATE
        WinMain.cpp
        WinMain.h
    )

    # VS2005 and later adds default manifest, we need to turn it off to prevent conflict with custom manifest
    if(NOT IS_VS6_BUILD)
        target_link_options(g_generals PRIVATE
            "/MANIFEST:NO"
        )
    endif()

    target_sources(g_generals PRIVATE
        RTS.RC
    )
else()
    target_sources(g_generals PRIVATE
        UnixMain.cpp
    )
    # Add pthread and dl if needed
    target_link_libraries(g_generals PRIVATE pthread dl)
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

target_include_directories(g_generals PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}
    ${CMAKE_BINARY_DIR}/Code/Libraries
)
