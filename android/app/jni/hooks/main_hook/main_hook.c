/*
 * libmain_hook.so - Trampoline for dlopen hooks
 * Redirects dlopen calls to hook_impl
 */

#include <android/log.h>
#include <dlfcn.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "main_hook", __VA_ARGS__)

typedef void* (*hook_dlopen_t)(const char*, int);
static hook_dlopen_t original_hook_dlopen = NULL;

void* dlopen(const char* filename, int flags) {
    if (!original_hook_dlopen) {
        void* handle = dlopen("libhook_impl.so", RTLD_NOW | RTLD_GLOBAL);
        if (handle) {
            original_hook_dlopen = dlsym(handle, "hook_dlopen");
        }
    }
    
    if (original_hook_dlopen) {
        return original_hook_dlopen(filename, flags);
    }
    
    // Fallback to real dlopen
    void* handle = dlopen("libhook_impl.so", RTLD_NOW | RTLD_GLOBAL);
    if (handle) {
        hook_dlopen_t real_dlopen = dlsym(handle, "real_dlopen");
        if (real_dlopen) {
            return real_dlopen(filename, flags);
        }
    }
    
    return NULL;
}
