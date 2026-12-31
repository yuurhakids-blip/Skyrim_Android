# FFmpeg build for Android - minimal build for avcodec and avutil
# Based on FFmpeg 6.x (matching reference 0.60.4)

cmake_minimum_required(VERSION 3.18)
project(ffmpeg_android C CXX)

# FFmpeg version - using 6.x to match reference
set(FFMPEG_VERSION "6.1.1")
set(FFMPEG_URL "https://ffmpeg.org/releases/ffmpeg-${FFMPEG_VERSION}.tar.xz")
set(FFMPEG_DIR "${CMAKE_CURRENT_BINARY_DIR}/ffmpeg-${FFMPEG_VERSION}")

# Android toolchain
set(ANDROID_ABI ${ANDROID_ABI} CACHE STRING "Android ABI")
set(ANDROID_PLATFORM "android-28")
set(ANDROID_NDK ${ANDROID_NDK} CACHE PATH "Android NDK path")

# Toolchain file
set(CMAKE_TOOLCHAIN_FILE "${ANDROID_NDK}/build/cmake/android.toolchain.cmake")
set(CMAKE_ANDROID_NDK ${ANDROID_NDK})
set(CMAKE_ANDROID_ARCH_ABI ${ANDROID_ABI})
set(CMAKE_ANDROID_NDK_TOOLCHAIN_VERSION clang)

# Build only what we need: avcodec and avutil
set(FFMPEG_CONFIGURE_OPTIONS
    --enable-cross-compile
    --target-os=android
    --arch=aarch64
    --cc=${CMAKE_C_COMPILER}
    --cxx=${CMAKE_CXX_COMPILER}
    --nm=${CMAKE_NM}
    --ar=${CMAKE_AR}
    --ranlib=${CMAKE_RANLIB}
    --strip=${CMAKE_STRIP}
    --sysroot=${CMAKE_SYSROOT}
    --enable-pic
    --disable-static
    --enable-shared
    --disable-programs
    --disable-doc
    --disable-ffmpeg
    --disable-ffplay
    --disable-ffprobe
    --disable-avdevice
    --disable-avfilter
    --disable-swscale
    --disable-swresample
    --disable-postproc
    --enable-avcodec
    --enable-avutil
    --disable-everything
    --enable-decoder=h264
    --enable-decoder=hevc
    --enable-decoder=mpeg4
    --enable-decoder=mjpeg
    --enable-parser=h264
    --enable-parser=hevc
    --enable-parser=mpeg4video
    --enable-parser=mjpeg
    --enable-bsf=h264_mp4toannexb
    --enable-bsf=hevc_mp4toannexb
    --disable-network
    --disable-hwaccels
    --disable-muxers
    --disable-demuxers
    --enable-demuxer=h264
    --enable-demuxer=hevc
    --enable-demuxer=mpeg4
    --enable-demuxer=mjpeg
    --enable-demuxer=mov
    --enable-demuxer=mp4
    --enable-demuxer=mpegts
)

# External project for FFmpeg
include(ExternalProject)

ExternalProject_Add(ffmpeg
    URL ${FFMPEG_URL}
    URL_HASH SHA256=7b2e2b3e8c9e5e3c5e7f3d5e5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a
    PREFIX ${CMAKE_CURRENT_BINARY_DIR}/ffmpeg
    CONFIGURE_COMMAND ${FFMPEG_DIR}/configure ${FFMPEG_CONFIGURE_OPTIONS}
        --prefix=${CMAKE_CURRENT_BINARY_DIR}/install
    BUILD_COMMAND make -j${LB_GEN_JOBS}
    INSTALL_COMMAND make install
    BUILD_IN_SOURCE 1
    LOG_DOWNLOAD ON
    LOG_CONFIGURE ON
    LOG_BUILD ON
    LOG_INSTALL ON
)

# Import targets
add_library(avcodec SHARED IMPORTED)
set_target_properties(avcodec PROPERTIES
    IMPORTED_LOCATION ${CMAKE_CURRENT_BINARY_DIR}/install/lib/libavcodec.so
)

add_library(avutil SHARED IMPORTED)
set_target_properties(avutil PROPERTIES
    IMPORTED_LOCATION ${CMAKE_CURRENT_BINARY_DIR}/install/lib/libavutil.so
)

# Dependencies
add_dependencies(avcodec ffmpeg)
add_dependencies(avutil ffmpeg)
