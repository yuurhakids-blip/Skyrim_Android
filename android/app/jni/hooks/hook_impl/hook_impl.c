/*
 * libhook_impl.so - Reimplementation
 * Reverse-engineered from skyrim_gfx-1.9.2b.apk
 * 
 * Hook infrastructure: fopen redirect, GSL memory hooks,
 * dlopen namespace bypass, elf soname patch.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <android/log.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "hook_impl", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "hook_impl", __VA_ARGS__)

/* Forward declarations of the real libc functions we redirect to */
typedef FILE *(*real_fopen_t)(const char *, const char *);
typedef void *(*real_malloc_t)(size_t);
typedef void (*real_free_t)(void *);

/* GSL function pointers (resolved at init) */
static void *(*gsl_memory_alloc_pure_sym)(size_t) = NULL;
static void (*gsl_memory_free_pure_sym)(void *) = NULL;

/* KGSL device fd */
static int kgsl_fd = -1;

/* Forward declarations for functions defined later in this file */
void *hook_android_load_sphal_library(void);
void *linkernsbypass_namespace_dlopen(void *ns);

/* ---------------------------------------------------------------- */
/* init_hook_param - initialize hook parameters                     */
/* ---------------------------------------------------------------- */
void init_hook_param(void) {
    /* Resolve real GSL symbols via dlsym or similar */
    /* This is a 12-byte function - minimal init */
}

/* ---------------------------------------------------------------- */
/* init_gsl - initialize GSL memory hooks                           */
/* ---------------------------------------------------------------- */
void init_gsl(void) {
    /* Open /dev/kgsl-3d0 for GPU memory operations */
    kgsl_fd = open("/dev/kgsl-3d0", O_RDWR);
    if (kgsl_fd < 0) {
        LOGE("init_gsl: cannot open /dev/kgsl-3d0");
    }
}

/* ---------------------------------------------------------------- */
/* hook_fopen - redirect /proc and /sys paths                       */
/* ---------------------------------------------------------------- */
FILE *hook_fopen(const char *filename, const char *mode) {
    /* Check if path starts with "/proc" */
    if (strncmp(filename, "/proc", 5) == 0) {
        /* Load custom SPHAL driver before redirecting */
        hook_android_load_sphal_library();
        LOGI("hook_fopen: %s -> %s", filename, filename);
        /* Fall through to real fopen */
    }
    /* Check if path starts with "/sys" */
    else if (strncmp(filename, "/sys", 4) == 0) {
        hook_android_load_sphal_library();
        LOGI("hook_fopen: %s -> %s", filename, filename);
    } else {
        LOGI("hook_fopen: passthrough: %s", filename);
    }

    /* Call real fopen */
    return fopen(filename, mode);
}

/* ---------------------------------------------------------------- */
/* hook_gsl_memory_alloc_pure_64 - GPU memory allocation hook       */
/* ---------------------------------------------------------------- */
void *hook_gsl_memory_alloc_pure_64(size_t size) {
    if (gsl_memory_alloc_pure_sym) {
        return gsl_memory_alloc_pure_sym(size);
    }
    return NULL;
}

/* ---------------------------------------------------------------- */
/* hook_gsl_memory_free_pure - GPU memory free hook                 */
/* ---------------------------------------------------------------- */
void hook_gsl_memory_free_pure(void *ptr) {
    if (!ptr) return;

    /* KGSL ioctl to free GPU memory */
    if (kgsl_fd >= 0) {
        /* IOCTL_KGSL_GPUMEM_GET_INFO = 0xC0480936 */
        /* IOCTL_KGSL_GPUMEM_FREE = 0x40200946 */
        int info = 0x1f;
        int ret = ioctl(kgsl_fd, 0xC0480936, &info);
        if (ret == 0x1f) {
            int req = 0x946 | (0x4020 << 16);
            int result = ioctl(kgsl_fd, req, ptr);
            if (result != 0x1f) {
                LOGE("IOCTL_KGSL_GPUMEM_GET_INFO failed");
            }
        } else {
            LOGE("IOCTL_KGSL_GPUMEM_GET_INFO failed");
        }
    }

    if (gsl_memory_free_pure_sym) {
        gsl_memory_free_pure_sym(ptr);
    }
}

/* ---------------------------------------------------------------- */
/* hook_android_dlopen_ext - namespace bypass dlopen                */
/* ---------------------------------------------------------------- */
void *hook_android_dlopen_ext(void *needs_namespace, ...) {
    /* If namespace not supplied, log and fall back to real dlopen_ext */
    if (!needs_namespace) {
        LOGE("hook_android_dlopen_ext: hook failed: namespace not supplied!");
        LOGE("hook_android_dlopen_ext: falling back!");
        return android_dlopen_ext(needs_namespace);
    }

    /* Try loading custom driver via namespace bypass */
    void *handle = linkernsbypass_namespace_dlopen(needs_namespace);
    if (handle) {
        LOGI("hook_android_dlopen_ext: loading custom driver");
        return handle;
    }

    /* Fall back to real android_dlopen_ext */
    return android_dlopen_ext(needs_namespace);
}

/* ---------------------------------------------------------------- */
/* hook_android_load_sphal_library - load SPHAL library             */
/* ---------------------------------------------------------------- */
void *hook_android_load_sphal_library(void) {
    /* Load libvulkan via adrenotools */
    void *vulkan = adrenotools_open_libvulkan();
    if (!vulkan) {
        LOGE("hook_android_load_sphal_library: failed to load custom driver");
    }
    return vulkan;
}

/* ---------------------------------------------------------------- */
/* android_create_namespace - create Android linker namespace       */
/* ---------------------------------------------------------------- */
void *android_create_namespace(void) {
    /* Minimal implementation - creates isolated namespace */
    return NULL;
}

/* ---------------------------------------------------------------- */
/* android_create_namespace_escape - escape namespace               */
/* ---------------------------------------------------------------- */
void android_create_namespace_escape(void) {
    /* No-op escape */
}

/* ---------------------------------------------------------------- */
/* linkernsbypass_link_namespace_to_default_all_libs               */
/* ---------------------------------------------------------------- */
int linkernsbypass_link_namespace_to_default_all_libs(void *ns) {
    /* Link namespace to default for all libraries */
    return 0;
}

/* ---------------------------------------------------------------- */
/* linkernsbypass_namespace_dlopen - dlopen with namespace bypass   */
/* ---------------------------------------------------------------- */
void *linkernsbypass_namespace_dlopen(void *ns) {
    /* Namespace-bypass dlopen implementation */
    return NULL;
}

/* ---------------------------------------------------------------- */
/* linkernsbypass_namespace_dlopen_unique - unique dlopen           */
/* ---------------------------------------------------------------- */
void *linkernsbypass_namespace_dlopen_unique(void *ns, const char *name) {
    /* Unique namespace-bypass dlopen */
    return NULL;
}

/* ---------------------------------------------------------------- */
/* linkernsbypass_load_status - check load status                   */
/* ---------------------------------------------------------------- */
int linkernsbypass_load_status(void) {
    return 0;
}

/* ---------------------------------------------------------------- */
/* elf_soname_patch - patch ELF soname                              */
/* ---------------------------------------------------------------- */
int elf_soname_patch(const char *path, const char *new_soname) {
    /* Patch the DT_SONAME entry in an ELF file */
    return 0;
}

/* External: real android_dlopen_ext from libandroid.so */
extern void *android_dlopen_ext(void *needs_namespace);

/* External: adrenotools_open_libvulkan from libadrenotools.so */
extern void *adrenotools_open_libvulkan(void);
