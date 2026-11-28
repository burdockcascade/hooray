cmake_minimum_required(VERSION 3.28)
project(hooray LANGUAGES CXX)

# Require C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include the FetchContent module
include(FetchContent)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
        raylib
        GIT_REPOSITORY  https://github.com/raysan5/raylib
        GIT_TAG         6.2
)
FetchContent_MakeAvailable(raylib)

FetchContent_Declare(
        sigslot
        GIT_REPOSITORY  https://github.com/palacaze/sigslot
        GIT_TAG         v1.2.3
)
FetchContent_MakeAvailable(sigslot)

FetchContent_Declare(
        entt
        GIT_REPOSITORY  https://github.com/skypjack/entt
        GIT_TAG         v4.0.0
)
FetchContent_MakeAvailable(entt)

add_library(hooray STATIC
        src/app.cpp
)

target_include_directories(hooray PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(hooray PUBLIC raylib sigslot EnTT::EnTT)

# ---------------------------------------------------------
# Examples
# ---------------------------------------------------------
option(HOORAY_BUILD_EXAMPLES "Build hooray examples" ON)

if(HOORAY_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()