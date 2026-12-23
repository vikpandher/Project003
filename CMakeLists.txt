# ============================================================
# CMakeLists.txt
#
# Defines the Project003 C application.
#
# Supports two compilation targets:
#   - Windows: MSVC
#   - Web:     Emscripten / WebAssembly
#
# The compiler and build configuration are selected using
# the presets defined in CMakePresets.json.
# ============================================================

# Minimum version of CMake required.
cmake_minimum_required(VERSION 3.21)

# Define the project and enable C compilation.
project(Project003 LANGUAGES C)

# Require C17 or newer
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Build SDL3 statically instead of as a DLL.
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)

# Emscripten's WebGPU port requires C++ linking.
if(EMSCRIPTEN)
    set(SDL_WEBGPU OFF CACHE BOOL "" FORCE)
endif()

# Add the SDL3 source code to our CMake project.
# EXCLUDE_FROM_ALL skips unrelated SDL targets.
add_subdirectory(Vendor/SDL EXCLUDE_FROM_ALL)

# Define the executable and its source files
add_executable(Project003
    Source/Application.c
    Source/Application.h
    Source/Main.c
)

# Use the Windows GUI subsystem for Release builds.
# Debug builds retain the console subsystem.
if(WIN32)
    set_target_properties(Project003 PROPERTIES
        WIN32_EXECUTABLE $<CONFIG:Release>
    )
endif()

# Link SDL3 to the application.
# CMake also supplies the required SDL headers.
target_link_libraries(Project003 PRIVATE SDL3::SDL3)

# Apply additional settings only when compiling with Emscripten.
# These settings do not affect Windows builds.
if(EMSCRIPTEN)

    # Generate an HTML page instead of a native executable.
    # Emscripten also generates JavaScript and WebAssembly files.
    set_target_properties(Project003 PROPERTIES
        SUFFIX ".html"
    )

    # Enable integration with Emscripten's emrun utility.
    # This allows emrun to capture stdout and stderr output.
    target_link_options(Project003 PRIVATE
        "--emrun"
    )

    # WEB DEBUG COMPILER OPTIONS
    # -g:  Include debugging information (DWARF).
    # -O0: Disable compiler optimizations for easier debugging.
    #
    # These options apply only to Debug builds.
    target_compile_options(Project003 PRIVATE
        $<$<CONFIG:Debug>:-g>
        $<$<CONFIG:Debug>:-O0>
    )

    # WEB DEBUG LINKER OPTIONS
    # Preserve debugging information in the final WebAssembly.
    # Disable link-time optimization for the Debug build.
    target_link_options(Project003 PRIVATE
        $<$<CONFIG:Debug>:-g>
        $<$<CONFIG:Debug>:-O0>
    )

endif()
