cmake_minimum_required(VERSION 3.22)
project(MSBBedrock LANGUAGES CXX)

if(NOT ANDROID)
    message(FATAL_ERROR "MSB Bedrock must be built with the Android NDK.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

# LeviLauncher native mod lifecycle.
FetchContent_Declare(preloader
    GIT_REPOSITORY https://github.com/LiteLDev/preloader-android.git
    GIT_TAG main
)
# Luau's upstream CMake project exposes Luau.VM and Luau.Compiler.
set(LUAU_BUILD_CLI OFF CACHE BOOL "" FORCE)
set(LUAU_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(LUAU_BUILD_WEB OFF CACHE BOOL "" FORCE)
set(LUAU_BUILD_SHARED OFF CACHE BOOL "" FORCE)
FetchContent_Declare(luau
    GIT_REPOSITORY https://github.com/luau-lang/luau.git
    GIT_TAG master
)
FetchContent_MakeAvailable(preloader luau)

add_library(MSBBedrock SHARED
    src/main.cpp
    src/runtime.cpp
)
target_include_directories(MSBBedrock PRIVATE src)
target_link_libraries(MSBBedrock PRIVATE preloader Luau.VM Luau.Compiler android log)
target_compile_options(MSBBedrock PRIVATE
    -fPIC -O2 -ffunction-sections -fdata-sections -fexceptions
    -fvisibility=hidden -fvisibility-inlines-hidden
)
target_link_options(MSBBedrock PRIVATE
    -Wl,--gc-sections -Wl,--hash-style=gnu -Wl,-z,max-page-size=16384
    -Wl,-soname,libMSBBedrock.so
)
set_target_properties(MSBBedrock PROPERTIES OUTPUT_NAME "MSBBedrock")

find_package(Python3 COMPONENTS Interpreter REQUIRED)
add_custom_command(TARGET MSBBedrock POST_BUILD
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/package_levipack.py
        --library $<TARGET_FILE:MSBBedrock>
        --output ${CMAKE_BINARY_DIR}/MSBBedrock.levipack
    BYPRODUCTS ${CMAKE_BINARY_DIR}/MSBBedrock.levipack
    COMMENT "Packaging MSBBedrock.levipack"
    VERBATIM
)
