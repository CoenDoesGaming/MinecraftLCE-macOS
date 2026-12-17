cmake_minimum_required(VERSION 3.25)

# Stage 1 of the native macOS port:
# - builds the already-proven SDL3 + Metal platform probe from inside this repo;
# - provides a repeatable source/dependency audit for the legacy VS projects.
# The Minecraft engine/client targets are intentionally not wired yet: their
# Windows64 4J/Iggy/Miles libraries and Win32/D3D11 interfaces need porting first.

if(NOT APPLE)
    message(FATAL_ERROR "This project currently configures the macOS port on macOS only.")
endif()

if(NOT CMAKE_OSX_ARCHITECTURES)
    set(CMAKE_OSX_ARCHITECTURES "arm64" CACHE STRING "macOS target architecture" FORCE)
endif()

if(NOT CMAKE_OSX_ARCHITECTURES STREQUAL "arm64")
    message(FATAL_ERROR
        "This initial port target supports Apple Silicon arm64 only. "
        "CMAKE_OSX_ARCHITECTURES='${CMAKE_OSX_ARCHITECTURES}'")
endif()

if(NOT CMAKE_OSX_DEPLOYMENT_TARGET)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "13.0" CACHE STRING "Minimum macOS version" FORCE)
endif()

project(MinecraftLCE_MacOSPort
    VERSION 0.1.0
    LANGUAGES C CXX OBJCXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL3 3.2 CONFIG REQUIRED COMPONENTS SDL3-shared)
find_package(Python3 COMPONENTS Interpreter REQUIRED)

find_library(FOUNDATION_FRAMEWORK Foundation REQUIRED)
find_library(APPKIT_FRAMEWORK AppKit REQUIRED)
find_library(METAL_FRAMEWORK Metal REQUIRED)
find_library(QUARTZCORE_FRAMEWORK QuartzCore REQUIRED)

add_library(MinecraftLCE_MacOSPlatform STATIC
    Minecraft.Client/MacOS/Metal/MetalFrameRenderer.mm
    Minecraft.Client/MacOS/Metal/MetalRenderManager.mm
    Minecraft.Client/MacOS/Metal/MacOS_C4JRender.mm
    Minecraft.Client/MacOS/MacOS_LegacyGraphics.cpp
    Minecraft.Client/MacOS/MacOS_UIController.cpp
    Minecraft.Client/MacOS/MacOS_App.cpp
    Minecraft.Client/MacOS/MacOS_PlatformServices.cpp
    Minecraft.Client/MacOS/MacOS_ThreadStubs.cpp
    Minecraft.Client/MacOS/MacOS_Audio.cpp
)

target_include_directories(MinecraftLCE_MacOSPlatform PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/Windows64/4JLibs/inc"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/Windows64/Iggy/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/MacOS"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/MacOS/Metal"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.World"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.World/x64headers"
)
target_compile_definitions(MinecraftLCE_MacOSPlatform PRIVATE _MACOS=1)
set_target_properties(MinecraftLCE_MacOSPlatform PROPERTIES CXX_STANDARD 14 CXX_STANDARD_REQUIRED ON)
target_compile_options(MinecraftLCE_MacOSPlatform PRIVATE
    "-include${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/MacOS/PlatformPrelude.h"
)

target_compile_options(MinecraftLCE_MacOSPlatform PRIVATE
    "$<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>"
    "$<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic>"
    "$<$<COMPILE_LANGUAGE:OBJCXX>:-Wall;-Wextra>"
)

target_link_libraries(MinecraftLCE_MacOSPlatform PUBLIC
    SDL3::SDL3
    ${FOUNDATION_FRAMEWORK}
    ${APPKIT_FRAMEWORK}
    ${METAL_FRAMEWORK}
    ${QUARTZCORE_FRAMEWORK}
)

add_executable(MinecraftLCE_MetalProbe
    Minecraft.Client/MacOS/Metal/MetalBootstrap.mm
)
target_compile_options(MinecraftLCE_MetalProbe PRIVATE
    "$<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc;-Wall;-Wextra>"
)
target_link_libraries(MinecraftLCE_MetalProbe PRIVATE MinecraftLCE_MacOSPlatform)

# First shared-client compile batch. Keep this opt-in so the standalone Metal
# target remains usable while platform headers are isolated incrementally.
add_library(MinecraftLCE_SharedClientCompile OBJECT EXCLUDE_FROM_ALL
    Minecraft.Client/Tesselator.cpp
    Minecraft.Client/Textures.cpp
    Minecraft.Client/GameRenderer.cpp
    Minecraft.Client/LevelRenderer.cpp
    Minecraft.Client/Chunk.cpp
    Minecraft.Client/DefaultRenderer.cpp
    Minecraft.Client/EntityRenderer.cpp
    Minecraft.Client/TileRenderer.cpp
    Minecraft.Client/ItemRenderer.cpp
    Minecraft.Client/Font.cpp
    Minecraft.Client/Gui.cpp
    Minecraft.Client/BufferedImage.cpp
    Minecraft.World/Entity.cpp
    Minecraft.World/Random.cpp
    Minecraft.World/HitResult.cpp
    Minecraft.World/AABB.cpp
    Minecraft.World/Vec3.cpp
    Minecraft.World/Tile.cpp
)
file(GLOB MINECRAFT_SHARED_RENDERERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/*Renderer.cpp"
)
target_sources(MinecraftLCE_SharedClientCompile PRIVATE ${MINECRAFT_SHARED_RENDERERS})
target_include_directories(MinecraftLCE_SharedClientCompile PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/Common"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/Windows64/4JLibs/inc"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/Windows64/Iggy/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/MacOS"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/MacOS/Metal"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.World"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.World/x64headers"
)
target_compile_definitions(MinecraftLCE_SharedClientCompile PRIVATE _MACOS=1)
set_target_properties(MinecraftLCE_SharedClientCompile PROPERTIES CXX_STANDARD 14 CXX_STANDARD_REQUIRED ON)
target_compile_options(MinecraftLCE_SharedClientCompile PRIVATE -Wno-deprecated-declarations)
target_compile_options(MinecraftLCE_SharedClientCompile PRIVATE
    "-include${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/MacOS/PlatformPrelude.h"
)

file(GLOB_RECURSE MINECRAFT_ALL_SHARED_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.World/*.cpp"
)
include(cmake/MacOSKnownCompileFailures.cmake)
list(FILTER MINECRAFT_ALL_SHARED_SOURCES EXCLUDE REGEX
    "/(Windows64|Xbox|Durango|Orbis|PS3|PSVita|MacOS|PS3Extras|boost_1_53_0|Iggy|Miles|Edge|Common/(XUI|UI))/")
add_library(MinecraftLCE_AllSharedCompile OBJECT EXCLUDE_FROM_ALL
    ${MINECRAFT_ALL_SHARED_SOURCES}
)
target_include_directories(MinecraftLCE_AllSharedCompile PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client
    ${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/Common
    ${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/Windows64/4JLibs/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/Windows64/Iggy/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/MacOS
    ${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/MacOS/Metal
    ${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.World
    ${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.World/x64headers
)
target_compile_definitions(MinecraftLCE_AllSharedCompile PRIVATE _MACOS=1)
set_target_properties(MinecraftLCE_AllSharedCompile PROPERTIES CXX_STANDARD 14 CXX_STANDARD_REQUIRED ON)
target_compile_options(MinecraftLCE_AllSharedCompile PRIVATE
    -Wno-deprecated-declarations
    -fdeclspec
    "-include${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/MacOS/PlatformPrelude.h"
)

# Exercise the real client loop separately; this documents remaining app/UI
# contract gaps without preventing the currently portable shared batch from building.
add_library(MinecraftLCE_ClientCoreAttempt OBJECT EXCLUDE_FROM_ALL
    Minecraft.Client/Minecraft.cpp
)
target_include_directories(MinecraftLCE_ClientCoreAttempt PRIVATE
    $<TARGET_PROPERTY:MinecraftLCE_SharedClientCompile,INCLUDE_DIRECTORIES>
)
target_compile_definitions(MinecraftLCE_ClientCoreAttempt PRIVATE _MACOS=1)
set_target_properties(MinecraftLCE_ClientCoreAttempt PROPERTIES CXX_STANDARD 14 CXX_STANDARD_REQUIRED ON)
target_compile_options(MinecraftLCE_ClientCoreAttempt PRIVATE
    "-include${CMAKE_CURRENT_SOURCE_DIR}/Minecraft.Client/MacOS/PlatformPrelude.h"
)

add_executable(MinecraftLCE_GameLinkAttempt EXCLUDE_FROM_ALL
    Minecraft.Client/MacOS/GameLinkAttemptMain.cpp
    $<TARGET_OBJECTS:MinecraftLCE_AllSharedCompile>
    $<TARGET_OBJECTS:MinecraftLCE_ClientCoreAttempt>
)
target_link_libraries(MinecraftLCE_GameLinkAttempt PRIVATE MinecraftLCE_MacOSPlatform)

set_target_properties(MinecraftLCE_MetalProbe PROPERTIES
    OUTPUT_NAME "MinecraftLCE_MetalProbe"
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_GUI_IDENTIFIER "org.mclce.macos.metalprobe"
    MACOSX_BUNDLE_BUNDLE_NAME "Minecraft LCE Metal Probe"
)

add_custom_target(macos_port_audit
    COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tools/macos_port_audit.py"
            --root "${CMAKE_CURRENT_SOURCE_DIR}"
            --output "${CMAKE_CURRENT_BINARY_DIR}/macos-port-audit.md"
    BYPRODUCTS "${CMAKE_CURRENT_BINARY_DIR}/macos-port-audit.md"
    COMMENT "Auditing legacy Windows/console dependencies for the macOS port"
    VERBATIM
)

message(STATUS "Minecraft LCE macOS port stage: 2 (Metal frame backend + dependency audit)")
message(STATUS "Target architecture: ${CMAKE_OSX_ARCHITECTURES}")
message(STATUS "The shared-client link attempt includes all currently compilable client/world sources.")
