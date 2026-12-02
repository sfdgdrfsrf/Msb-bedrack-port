cmake_minimum_required(VERSION 3.22)
project(MSBBedrock LANGUAGES C CXX)

option(MSB_HOST_TESTS "Build host-side value type tests without Android SDK" OFF)
if(MSB_HOST_TESTS)
    enable_testing()
    add_executable(msb_value_types_test tests/value_types_test.cpp)
    add_library(msb_local_world STATIC src/bedrock/LocalWorldAuthority.cpp)
    target_include_directories(msb_local_world PUBLIC src/bedrock)
    target_compile_features(msb_local_world PUBLIC cxx_std_17)
    add_executable(msb_local_world_test tests/local_world_authority_test.cpp)
    target_link_libraries(msb_local_world_test PRIVATE msb_local_world)
    add_test(NAME local_world_authority COMMAND msb_local_world_test)
    target_include_directories(msb_value_types_test PRIVATE src)
    target_compile_features(msb_value_types_test PRIVATE cxx_std_20)
    add_test(NAME value_types COMMAND msb_value_types_test)
    find_package(OpenSSL REQUIRED)
    add_library(msb_server_bridge STATIC server/ServerBridge.cpp)
    target_include_directories(msb_server_bridge PUBLIC server)
    target_compile_features(msb_server_bridge PUBLIC cxx_std_17)
    target_link_libraries(msb_server_bridge PUBLIC OpenSSL::Crypto)
    add_executable(msb_server_bridge_test tests/server_bridge_test.cpp)
    target_link_libraries(msb_server_bridge_test PRIVATE msb_server_bridge)
    add_test(NAME server_bridge COMMAND msb_server_bridge_test)
    return()
endif()

if(NOT ANDROID)
    message(FATAL_ERROR "Use -DMSB_HOST_TESTS=ON for host tests, or build with the Android NDK.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(preloader
    GIT_REPOSITORY https://github.com/LiteLDev/preloader-android.git
    GIT_TAG main
)
set(LUAU_BUILD_CLI OFF CACHE BOOL "" FORCE)
set(LUAU_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(LUAU_BUILD_WEB OFF CACHE BOOL "" FORCE)
set(LUAU_BUILD_SHARED OFF CACHE BOOL "" FORCE)
FetchContent_Declare(luau
    GIT_REPOSITORY https://github.com/luau-lang/luau.git
    GIT_TAG 0.748
)
# BedrockTools is consumed as a header-only optional runtime ABI. Its own
# shared library is discovered at runtime with dlopen; it is not linked here.
FetchContent_Declare(bedrocktools_sdk
    GIT_REPOSITORY https://github.com/QYCottage/BedrockTools.git
    GIT_TAG main
)
FetchContent_MakeAvailable(preloader luau)
# BedrockTools is a header-only SDK in this repository (no CMakeLists.txt).
# Populate its source tree explicitly so its public headers are present at build time.
FetchContent_GetProperties(bedrocktools_sdk)
if(NOT bedrocktools_sdk_POPULATED)
    FetchContent_Populate(bedrocktools_sdk)
endif()

add_library(MSBBedrock SHARED
    src/main.cpp
    src/runtime.cpp
    src/roblox/RobloxApi.cpp
    src/bedrock/BedrockAdapter.cpp
    src/bedrock/LocalWorldAuthority.cpp
    src/security/Permissions.cpp
)
target_include_directories(MSBBedrock PRIVATE
    src
    ${bedrocktools_sdk_SOURCE_DIR}/include
)
target_link_libraries(MSBBedrock PRIVATE
    preloader Luau.VM Luau.Compiler android log ${CMAKE_DL_LIBS}
)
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
