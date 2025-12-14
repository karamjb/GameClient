# SDL2 configuration for cross-platform builds
# This is used on macOS and Linux instead of Windows native APIs

if(NOT RTS_PLATFORM_WINDOWS)
    find_package(SDL2 CONFIG QUIET)
    if(NOT SDL2_FOUND)
        find_package(SDL2 REQUIRED)
    endif()

    # Ensure we have the SDL2 target available
    if(TARGET SDL2::SDL2)
        message(STATUS "Found SDL2 (modern CMake target)")
    elseif(SDL2_FOUND)
        # Create modern target if only old-style variables are available
        add_library(SDL2::SDL2 INTERFACE IMPORTED)
        set_target_properties(SDL2::SDL2 PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${SDL2_INCLUDE_DIRS}"
            INTERFACE_LINK_LIBRARIES "${SDL2_LIBRARIES}"
        )
        message(STATUS "Found SDL2 (legacy variables): ${SDL2_INCLUDE_DIRS}")
    else()
        message(FATAL_ERROR "SDL2 is required for non-Windows builds")
    endif()
endif()
