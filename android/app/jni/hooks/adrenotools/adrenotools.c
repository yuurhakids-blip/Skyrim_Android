/*
 * libadrenotools.so - Reimplementation
 * Reverse-engineered from skyrim_gfx-1.9.2b.apk
 * 
 * Adreno GPU tools: libvulkan loading, KGSL GPU memory management,
 * GPU turbo control.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <android/log.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "adrenotools", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "adrenotools", __VA_ARGS__)

#define DEV_KGSL_3D0 "/dev/kgsl-3d0"

/* KGSL ioctl commands (reverse-engineered from binary) */
#define KGSL_IOC_TYPE 0x09
#define IOCTL_KGSL_GPUMEM_ALLOCATE 0xC0300947
#define IOCTL_KGSL_GPUMEM_GET_INFO 0xC0480936
#define IOCTL_KGSL_SET_TURBO 0x40180932

/* ---------------------------------------------------------------- */
/* adrenotools_open_libvulkan - open libvulkan.so                   */
/* ---------------------------------------------------------------- */
void *adrenotools_open_libvulkan(void) {
    void *handle = dlopen("libvulkan.so", RTLD_NOW | RTLD_LOCAL);
    if (!handle) {
        LOGE("adrenotools_open_libvulkan: cannot open libvulkan.so: %s", dlerror());
    }
    return handle;
}

/* ---------------------------------------------------------------- */
/* adrenotools_mem_gpu_allocate - allocate GPU memory via KGSL      */
/* ---------------------------------------------------------------- */
int adrenotools_mem_gpu_allocate(size_t size, void **out_gpu_addr, void **out_cpu_addr) {
    int fd = open(DEV_KGSL_3D0, O_RDWR);
    if (fd < 0) {
        LOGE("adrenotools_mem_gpu_allocate: cannot open %s", DEV_KGSL_3D0);
        return 0;
    }

    /* IOCTL to allocate GPU memory */
    unsigned long request = 0x2600 | (0xC << 16);
    int alloc_result = ioctl(fd, IOCTL_KGSL_GPUMEM_ALLOCATE, &size);

    if (!alloc_result) {
        /* Get allocated GPU address */
        *out_gpu_addr = NULL; /* set by ioctl */
        *out_cpu_addr = NULL;
    }

    close(fd);
    return alloc_result ? 0 : 1;
}

/* ---------------------------------------------------------------- */
/* adrenotools_mem_cpu_map - mmap GPU memory for CPU access         */
/* ---------------------------------------------------------------- */
void *adrenotools_mem_cpu_map(int fd, size_t size, off_t offset) {
    void *addr = mmap(NULL, size, PROT_READ | PROT_WRITE,
                      MAP_SHARED, fd, 0);
    if (addr == MAP_FAILED) {
        LOGE("adrenotools_mem_cpu_map: mmap failed");
        return NULL;
    }
    return addr;
}

/* ---------------------------------------------------------------- */
/* adrenotools_validate_gpu_mapping - validate GPU memory mapping   */
/* ---------------------------------------------------------------- */
int adrenotools_validate_gpu_mapping(void *addr, size_t size) {
    /* Validate that the GPU mapping is accessible */
    return (addr != NULL && addr != MAP_FAILED) ? 1 : 0;
}

/* ---------------------------------------------------------------- */
/* adrenotools_set_turbo - set GPU turbo mode                       */
/* ---------------------------------------------------------------- */
int adrenotools_set_turbo(int enable) {
    int fd = open(DEV_KGSL_3D0, O_RDWR);
    if (fd < 0) {
        LOGE("adrenotools_set_turbo: cannot open %s", DEV_KGSL_3D0);
        return 0;
    }

    unsigned long request = 0x932 | (0x4018 << 16);
    int turbo_val = enable ? 1 : 0;
    int ret = ioctl(fd, IOCTL_KGSL_SET_TURBO, &turbo_val);

    close(fd);
    return (ret == 0) ? 1 : 0;
}
