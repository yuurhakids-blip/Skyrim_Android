/*
 * libgsl_alloc_hook.so - Trampoline for GSL allocation hooks
 * Redirects gsl hooks to hook_impl
 */

#include <android/log.h>
#include <dlfcn.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "gsl_alloc_hook", __VA_ARGS__)

typedef void* (*gsl_alloc_t)(size_t);
typedef void (*gsl_free_t)(void*);

static gsl_alloc_t original_gsl_alloc = NULL;
static gsl_free_t original_gsl_free = NULL;

void* gsl_alloc(size_t size) {
    if (!original_gsl_alloc) {
        void* handle = dlopen("libhook_impl.so", RTLD_NOW | RTLD_GLOBAL);
        if (handle) {
            original_gsl_alloc = dlsym(handle, "hook_gsl_alloc");
        }
    }
    
    if (original_gsl_alloc) {
        return original_gsl_alloc(size);
    }
    
    return NULL;
}

void gsl_free(void* ptr) {
    if (!original_gsl_free) {
        void* handle = dlopen("libhook_impl.so", RTLD_NOW | RTLD_GLOBAL);
        if (handle) {
            original_gsl_free = dlsym(handle, "hook_gsl_free");
        }
    }
    
    if (original_gsl_free) {
        original_gsl_free(ptr);
    }
}
