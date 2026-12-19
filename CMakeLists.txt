cmake_minimum_required(VERSION 3.21)
project(calc LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Slint QUIET)
if (NOT Slint_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        Slint
        GIT_REPOSITORY https://github.com/slint-ui/slint.git
        GIT_TAG release/1
        SOURCE_SUBDIR api/cpp
    )
    FetchContent_MakeAvailable(Slint)
endif()

add_executable(calc src/main.cpp)

# Add folder containing miniaudio.h (e.g., include or src)
target_include_directories(calc PRIVATE include src)

slint_target_sources(calc ui/main.slint)
target_link_libraries(calc PRIVATE Slint::Slint)
