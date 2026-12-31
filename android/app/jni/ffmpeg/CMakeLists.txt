# FFmpeg prebuilt libraries for Android - using reference 0.60.4 prebuilt libraries
# 1:1 match with reference 0.60.4 prebuilt libraries

cmake_minimum_required(VERSION 3.18)
project(ffmpeg_android C CXX)

# Use prebuilt libraries from reference 0.60.4
# These are the exact same libraries from the reference APK (FFmpeg 6.1.1)

# Set the prebuilt library directory
set(FFMPEG_PREBUILT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/arm64-v8a)

# Import targets for prebuilt libraries
add_library(avcodec SHARED IMPORTED)
set_target_properties(avcodec PROPERTIES
    IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/arm64-v8a/libavcodec.so
    IMPORTED_SONAME libavcodec.so
)

add_library(avutil SHARED IMPORTED)
set_target_properties(avutil PROPERTIES
    IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/arm64-v8a/libavutil.so
    IMPORTED_SONAME libavutil.so
)

# Link directories for the prebuilt libraries
link_directories(${CMAKE_CURRENT_SOURCE_DIR}/arm64-v8a)

# No build step needed - using prebuilt libraries from reference 0.60.4 APK
# The libraries are copied from reference 0.60.4 APK (FFmpeg 6.1.1, NDK r29)
# Configuration: --enable-decoder=wmav1,wmav2,wmapro --disable-avformat --cpu=armv8-a
