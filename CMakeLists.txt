cmake_minimum_required(VERSION 3.16)
project(Gravitar LANGUAGES CXX)

# --- C++ standard --------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

# --- SFML 2 --------------------------------------------------------------
# The game targets the SFML 2.x API. We first try to use an SFML 2 that is
# already installed on the system (fast). If none is found, CMake downloads
# and builds SFML 2.6.2 automatically, so the project works with zero setup
# on macOS, Windows and Linux. (SFML 3.x is NOT API-compatible.)
set(SFML_COMPONENTS graphics window system audio network)

# Homebrew ships sfml@2 "keg-only", i.e. outside the default search prefix,
# so add its location as a hint on macOS.
if(APPLE)
    foreach(_p /opt/homebrew/opt/sfml@2 /usr/local/opt/sfml@2)
        if(EXISTS "${_p}")
            list(APPEND CMAKE_PREFIX_PATH "${_p}")
        endif()
    endforeach()
endif()

find_package(SFML 2 COMPONENTS ${SFML_COMPONENTS} CONFIG QUIET)

if(NOT SFML_FOUND)
    message(STATUS "System SFML 2 not found — fetching and building SFML 2.6.2")
    include(FetchContent)
    set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_DOC      OFF CACHE BOOL "" FORCE)
    set(BUILD_SHARED_LIBS   OFF CACHE BOOL "" FORCE) # static-link SFML -> self-contained binary
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG        2.6.2)
    FetchContent_MakeAvailable(SFML)
endif()

# --- Executable ----------------------------------------------------------
file(GLOB GRAVITAR_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(gravitar ${GRAVITAR_SOURCES})

target_include_directories(gravitar PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

target_link_libraries(gravitar PRIVATE
    sfml-graphics sfml-window sfml-system sfml-audio sfml-network)

# Assets are loaded by relative filename; bake in an absolute fallback path so
# the game can be launched from any working directory (see src/Main.cpp).
target_compile_definitions(gravitar PRIVATE
    GRAVITAR_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")

# --- Copy assets next to the built binary (self-contained/distributable) --
add_custom_command(TARGET gravitar POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets" "$<TARGET_FILE_DIR:gravitar>"
    COMMENT "Copying game assets next to the executable")
