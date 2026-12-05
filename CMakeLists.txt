cmake_minimum_required(VERSION 3.16)
project(renderer_parser LANGUAGES CXX)

# ---------------------------------------------------------------------------
# Language / build type
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Default to Release: a software rasterizer in Debug can be 10-50x slower.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(SOFTRENDER_SANITIZE "Enable AddressSanitizer + UBSan (GCC/Clang)" OFF)
option(SOFTRENDER_NATIVE "Compile with -march=native (not portable)" OFF)
option(SOFTRENDER_WINDOW "Build the live window mode (needs SDL2, used only to blit pixels)" ON)

# ---------------------------------------------------------------------------
# Sources: everything under src/. Window/input code (src/platform/) is only
# compiled when SOFTRENDER_WINDOW is ON, so a TGA-only build never needs SDL.
# ---------------------------------------------------------------------------
file(GLOB_RECURSE SOFTRENDER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

file(GLOB_RECURSE SOFTRENDER_PLATFORM_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/platform/*.cpp")

list(FILTER SOFTRENDER_SOURCES EXCLUDE REGEX ".*/src/platform/.*")

set(SOFTRENDER_HAS_WINDOW OFF)
if(SOFTRENDER_WINDOW)
    if(SOFTRENDER_PLATFORM_SOURCES)
        list(APPEND SOFTRENDER_SOURCES ${SOFTRENDER_PLATFORM_SOURCES})
        set(SOFTRENDER_HAS_WINDOW ON)
    else()
        message(STATUS "SOFTRENDER_WINDOW is ON but src/platform/ has no .cpp files yet; skipping")
    endif()
endif()

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")
    message(FATAL_ERROR "src/main.cpp not found. Create it (even an empty main()) and re-run CMake.")
endif()

# ---------------------------------------------------------------------------
# Executable
# ---------------------------------------------------------------------------
add_executable(renderer_parser ${SOFTRENDER_SOURCES})
target_include_directories(renderer_parser PRIVATE src third_party)

if(MSVC)
    target_compile_options(renderer_parser PRIVATE /W4)
else()
    target_compile_options(renderer_parser PRIVATE -Wall -Wextra -Wpedantic)

    # Out-of-bounds writes into the framebuffer / z-buffer are the classic bug
    # in a software rasterizer; build with this on while developing.
    if(SOFTRENDER_SANITIZE)
        target_compile_options(renderer_parser PRIVATE
            -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(renderer_parser PRIVATE
            -fsanitize=address,undefined)
    endif()

    if(SOFTRENDER_NATIVE)
        target_compile_options(renderer_parser PRIVATE -march=native)
    endif()
endif()

# ---------------------------------------------------------------------------
# SDL2 (window mode only), used purely as a pixel blitter
# ---------------------------------------------------------------------------
if(SOFTRENDER_HAS_WINDOW)
    # Prefer a system-installed SDL2 (apt install libsdl2-dev,
    # brew install sdl2, vcpkg install sdl2, ...). Otherwise fetch and build it.
    find_package(SDL2 CONFIG QUIET)

    if(NOT SDL2_FOUND)
        message(STATUS "SDL2 not found on the system, fetching it...")
        include(FetchContent)
        set(SDL_SHARED OFF CACHE BOOL "" FORCE)
        set(SDL_STATIC ON  CACHE BOOL "" FORCE)
        set(SDL_TEST   OFF CACHE BOOL "" FORCE)
	set(FETCHCONTENT_QUIET OFF)
        FetchContent_Declare(
            SDL2
            GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
            GIT_TAG        release-2.32.8
	    GIT_SHALLOW    TRUE
       	    GIT_PROGRESS   TRUE
        )
        FetchContent_MakeAvailable(SDL2)
        message(STATUS "SDL2 has been fetched")
    endif()

    # Target names differ between system and fetched/static builds.
    if(TARGET SDL2::SDL2)
        set(SOFTRENDER_SDL_TARGET SDL2::SDL2)
    elseif(TARGET SDL2::SDL2-static)
        set(SOFTRENDER_SDL_TARGET SDL2::SDL2-static)
    elseif(TARGET SDL2-static)
        set(SOFTRENDER_SDL_TARGET SDL2-static)
    else()
        message(FATAL_ERROR "SDL2 was found/fetched but no usable target exists")
    endif()

    target_link_libraries(renderer_parser PRIVATE ${SOFTRENDER_SDL_TARGET})

    # Guard window code with #ifdef SOFTRENDER_HAS_WINDOW so the TGA-only
    # build still compiles.
    # SDL2main isn't linked, so main() stays a plain main(); call
    # SDL_SetMainReady() before SDL_Init() (matters on Windows).
    target_compile_definitions(renderer_parser PRIVATE
        SOFTRENDER_HAS_WINDOW=1
        SDL_MAIN_HANDLED)

    file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/outputs")
    target_compile_definitions(renderer_parser PRIVATE
        SOFTRENDER_OUTPUT_DIR="${CMAKE_SOURCE_DIR}/outputs")

    file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/inputs")
    target_compile_definitions(renderer_parser PRIVATE
        SOFTRENDER_INPUT_DIR="${CMAKE_SOURCE_DIR}/inputs")
endif()
