/* Android NativeActivity entry point for libmain.so.
 *
 * Reference startup owns callback/event setup and SDL_main runs only after its
 * activity state becomes ready. Renderer/window setup belongs to SDL_main's
 * platform_init and graphics startup, not NativeActivity_onCreate.
 */

#ifdef __ANDROID__
#  include <android/native_activity.h>
#  include <android/native_window.h>
#  include <jni.h>
#  include <string.h>
#  include <stdlib.h>
#  include <android/log.h>
#  define SKYRIM_LOG(...) __android_log_print(ANDROID_LOG_INFO, "SkyrimNative", __VA_ARGS__)
#else
#  define SKYRIM_LOG(...) do {} while (0)
#endif

extern "C" {

/* SDL_main is exported from SDL2 (SDLMAIN_DECLSPEC = SDL_EXPORT).
 * main() is redefined to SDL_main by SDL_main.h on Android.
 */
extern int SDL_main(int argc, char *argv[]);

/* JNI bridge: called from SkyrimActivity.java to invoke SDL_main -> main().
 * SDLActivity's built-in SDLMain thread does not reliably call SDL_main on
 * all Android devices/configurations, so we call it directly from Java. */
#ifdef __ANDROID__
JNIEXPORT jint JNICALL
Java_com_bestrim_skyrim_SkyrimActivity_nativeMain(JNIEnv* env, jclass clazz, jobjectArray args) {
    (void)clazz;
    int argc = 0;
    char** argv = nullptr;

    if (args != nullptr) {
        argc = env->GetArrayLength(args);
        argv = (char**)calloc(argc > 0 ? argc : 1, sizeof(char*));
        for (int i = 0; i < argc; i++) {
            jstring str = (jstring)env->GetObjectArrayElement(args, i);
            const char* cstr = env->GetStringUTFChars(str, nullptr);
            argv[i] = strdup(cstr);
            env->ReleaseStringUTFChars(str, cstr);
            env->DeleteLocalRef(str);
        }
    }

    SKYRIM_LOG("nativeMain: calling SDL_main argc=%d", argc);
    int ret = SDL_main(argc, argv);

    for (int i = 0; i < argc; i++) {
        free(argv[i]);
    }
    free(argv);

    SKYRIM_LOG("nativeMain: SDL_main returned %d", ret);
    return ret;
}
#endif

void ANativeActivity_onCreate(ANativeActivity *activity, void *savedState, size_t savedStateSize) {
    (void)savedState;
    (void)savedStateSize;

    /* Store activity pointer as instance (reference stores state object here) */
    activity->instance = activity;

    /* Do NOT call SDL_main here - the Java side (SkyrimActivity.onCreate) will call
     * nativeMain() via JNI, which then calls SDL_main. Calling SDL_main here
     * causes a crash because the Java side hasn't set up yet. */
}

} // extern "C"