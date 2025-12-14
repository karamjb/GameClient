# OpenGL configuration for cross-platform rendering
# This replaces DirectX 8 on macOS and Linux

if(NOT RTS_PLATFORM_WINDOWS)
    find_package(OpenGL REQUIRED)
    
    message(STATUS "Found OpenGL: ${OPENGL_LIBRARIES}")
    
    # Create a wrapper target for OpenGL that matches DX8 interface style
    add_library(gfx_backend INTERFACE)
    target_link_libraries(gfx_backend INTERFACE OpenGL::GL)
    
    if(RTS_PLATFORM_MACOS)
        # macOS might need additional frameworks
        find_library(COCOA_FRAMEWORK Cocoa REQUIRED)
        find_library(IOKIT_FRAMEWORK IOKit REQUIRED)
        find_library(COREVIDEO_FRAMEWORK CoreVideo REQUIRED)
        target_link_libraries(gfx_backend INTERFACE
            ${COCOA_FRAMEWORK}
            ${IOKIT_FRAMEWORK}
            ${COREVIDEO_FRAMEWORK}
        )
    endif()
else()
    # On Windows, we use DirectX 8
    add_library(gfx_backend INTERFACE)
    target_link_libraries(gfx_backend INTERFACE d3d8 d3dx8)
endif()
