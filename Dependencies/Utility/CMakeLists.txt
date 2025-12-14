add_library(core_utility INTERFACE)

target_include_directories(core_utility INTERFACE ".")

# On non-Windows platforms, include DirectX compatibility headers
if(NOT RTS_PLATFORM_WINDOWS)
    target_include_directories(core_utility INTERFACE "Utility/dx_compat")
endif()
