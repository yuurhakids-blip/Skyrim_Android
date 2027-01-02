cmake_minimum_required(VERSION 3.18)
# The game: host runtime + recompiled code from port/runtime and port/gen.
get_filename_component(PORT ${CMAKE_CURRENT_SOURCE_DIR}/../../../.. ABSOLUTE)
file(GLOB GEN_SRC ${PORT}/gen/*.c)
# Exclude custom D3D9 implementation (using DXVK instead)
# Keep bridge files for COM shim functions (com_host, com_QueryInterface, etc.)
# Keep BC emulation (d3d9_bcemu.cpp) for texture locking/unlocking
file(GLOB RT_SRC ${PORT}/runtime/*.c)
file(GLOB RT_CXX ${PORT}/runtime/*.cpp)
list(FILTER RT_CXX EXCLUDE REGEX ".*d3d9_device\\.cpp")
# Keep d3d9_bridge.cpp for COM shim functions needed by generated bridge
# Keep d3d9_bcemu.cpp for BC emulation (texture locking/unlocking)
# Reconstructed gfx:: engine (runtime/gfx) — partial GLES3 implementation.
file(GLOB GFX_SRC ${PORT}/runtime/gfx/*.cpp)
list(FILTER GFX_SRC EXCLUDE REGEX ".*gles3_renderer\\.cpp")
list(FILTER GFX_SRC EXCLUDE REGEX ".*renderer\\.cpp")

add_library(lbgen OBJECT ${GEN_SRC})
set_property(TARGET lbgen PROPERTY JOB_POOL_COMPILE gen)
target_include_directories(lbgen PRIVATE ${PORT}/runtime ${PORT}/gen)
target_compile_definitions(lbgen PRIVATE GAME_SKYRIM)
# -DLB_STRICT_ORDER=ON: full x86 memory ordering in the recompiled code (as 0.17-0.20; slower)
option(LB_STRICT_ORDER "x86 (TSO) ordering for guest memory accesses" OFF)
if(LB_STRICT_ORDER)
  target_compile_definitions(lbgen PRIVATE LB_STRICT_ORDER)
endif()
target_compile_options(lbgen PRIVATE -std=gnu11 -O2 -mtune=cortex-a73 -g0 -fno-strict-aliasing -fwrapv -fsigned-char -w -fPIC)
# The lifted D3DCompiler runs every runtime shader compile (on the phone's GPU
# path): build it with full optimisation. Everything is -O2 now (speed).
file(GLOB D3DC_SRC ${PORT}/gen/x3da_*.c)
set_source_files_properties(${D3DC_SRC} PROPERTIES COMPILE_OPTIONS "-O2")

add_library(main SHARED ${RT_SRC} ${RT_CXX} ${GFX_SRC} $<TARGET_OBJECTS:lbgen>)
target_include_directories(main PRIVATE ${PORT}/runtime ${PORT}/gen ../sdlinc
    ../dxvk/include/native/directx ../dxvk/include/native/windows)
target_compile_definitions(main PRIVATE GAME_SKYRIM)
target_compile_options(main PRIVATE -O2 -fno-strict-aliasing -fwrapv -fsigned-char -Wno-everything -fvisibility=default
    $<$<COMPILE_LANGUAGE:C>:-std=gnu11>)
# Link with DXVK D3D9 implementation (Vulkan backend)
# DT_NEEDED: libEGL.so, libGLESv3.so removed - DXVK uses Vulkan directly
target_link_libraries(main PRIVATE SDL2 dxvk_d3d9
    ${CMAKE_CURRENT_SOURCE_DIR}/../ffmpeg/arm64-v8a/libavcodec.so
    ${CMAKE_CURRENT_SOURCE_DIR}/../ffmpeg/arm64-v8a/libavutil.so
    m z $<$<BOOL:${ANDROID}>:log> $<$<BOOL:${ANDROID}>:android> $<$<BOOL:${ANDROID}>:vulkan>)
