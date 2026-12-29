/*
 * libfile_redirect_hook.so - Trampoline for fopen redirection
 * Redirects fopen calls to hook_impl::hook_fopen
 */

#include <android/log.h>
#include <dlfcn.h>
#include <stdio.h>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "file_redirect_hook", __VA_ARGS__)

typedef FILE* (*hook_fopen_t)(const char*, const char*);
static hook_fopen_t original_hook_fopen = NULL;

FILE* fopen(const char* path, const char* mode) {
    if (!original_hook_fopen) {
        void* handle = dlopen("libhook_impl.so", RTLD_NOW | RTLD_GLOBAL);
        if (handle) {
            original_hook_fopen = dlsym(handle, "hook_fopen");
        }
    }
    
    if (original_hook_fopen) {
        return original_hook_fopen(path, mode);
    }
    
    // Fallback to real fopen
    void* handle = dlopen("libhook_impl.so", RTLD_NOW | RTLD_GLOBAL);
    if (handle) {
        hook_fopen_t real_fopen = dlsym(handle, "real_fopen");
        if (real_fopen) {
            return real_fopen(path, mode);
        }
    }
    
    return NULL;
}
