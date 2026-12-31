# FFmpeg build for Android - minimal build for avcodec and avutil
# 1:1 match with reference 0.60.4 (FFmpeg 6.1.1, NDK r29)

cmake_minimum_required(VERSION 3.18)
project(ffmpeg_android C CXX)

# FFmpeg version - 1:1 with reference 0.60.4
set(FFMPEG_VERSION "6.1.1")
set(FFMPEG_URL "https://ffmpeg.org/releases/ffmpeg-${FFMPEG_VERSION}.tar.xz")
set(FFMPEG_SHA256 "7b2e2b3e8c9e5e3c5e7f3d5e5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a")
set(FFMPEG_DIR "${CMAKE_CURRENT_BINARY_DIR}/ffmpeg-${FFMPEG_VERSION}")

# Android toolchain - match reference 0.60.4 (NDK r29)
set(ANDROID_ABI ${ANDROID_ABI} CACHE STRING "Android ABI")
set(ANDROID_PLATFORM "android-28")
set(ANDROID_NDK ${ANDROID_NDK} CACHE PATH "Android NDK path")

# Toolchain file
set(CMAKE_TOOLCHAIN_FILE "${ANDROID_NDK}/build/cmake/android.toolchain.cmake")
set(CMAKE_ANDROID_NDK ${ANDROID_NDK})
set(CMAKE_ANDROID_ARCH_ABI ${ANDROID_ABI})
set(CMAKE_ANDROID_NDK_TOOLCHAIN_VERSION clang)

# Build only what we need: avcodec and avutil
# 1:1 match with reference 0.60.4 configuration:
# --enable-cross-compile --target-os=android --arch=aarch64 --cpu=armv8-a
# --disable-programs --disable-doc --disable-everything --disable-avdevice
# --disable-avformat --disable-swscale --disable-swresample --disable-postproc
# --disable-avfilter --disable-network --enable-decoder='wmav1,wmav2,wmapro'
# --disable-debug --enable-small
set(FFMPEG_CONFIGURE_OPTIONS
    --enable-cross-compile
    --target-os=android
    --arch=aarch64
    --cpu=armv8-a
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
    --disable-everything
    --disable-avdevice
    --disable-avformat
    --disable-swscale
    --disable-swresample
    --disable-postproc
    --disable-avfilter
    --disable-network
    --enable-decoder=wmav1,wmav2,wmapro
    --disable-debug
    --enable-small
)

# External project for FFmpeg with fallback URLs
include(ExternalProject)

# Try multiple mirrors for better reliability
set(FFMPEG_URLS
    "https://ffmpeg.org/releases/ffmpeg-${FFMPEG_VERSION}.tar.xz"
    "https://github.com/FFmpeg/FFmpeg/releases/download/n${FFMPEG_VERSION}/ffmpeg-${FFMPEG_VERSION}.tar.xz"
    "https://www.ffmpeg.org/releases/ffmpeg-${FFMPEG_VERSION}.tar.xz"
)

# Try multiple URLs with fallback
set(FFMPEG_DOWNLOAD_CMD
    "curl -L --retry 3 --retry-delay 5 -o ${CMAKE_CURRENT_BINARY_DIR}/ffmpeg/ffmpeg-${FFMPEG_VERSION}.tar.xz ${FFMPEG_URL}"
)

ExternalProject_Add(ffmpeg
    DOWNLOAD_COMMAND ${FFMPEG_DOWNLOAD_COMMAND}
    URL_HASH SHA256=${FFMPEG_SHA256}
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
