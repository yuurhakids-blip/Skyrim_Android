/* Android NativeActivity entry point for libmain.so.
 *
 * Reference startup owns callback/event setup and SDL_main runs only after its
 * activity state becomes ready. Renderer/window setup belongs to SDL_main's
 * platform_init and graphics startup, not NativeActivity_onCreate.
 */

#ifdef __ANDROID__
#  include <android/native_activity.h>
#  include <android/native_window.h>
#endif

extern "C" {

/* SDL_main is exported from SDL2 (SDLMAIN_DECLSPEC = SDL_EXPORT).
 * main() is redefined to SDL_main by SDL_main.h on Android.
 */
extern int SDL_main(int argc, char *argv[]);

void ANativeActivity_onCreate(ANativeActivity *activity, void *savedState, size_t savedStateSize) {
    (void)savedState;
    (void)savedStateSize;

    /* Store activity pointer as instance (reference stores state object here) */
    activity->instance = activity;

    /* Start the game via SDL_main (main() is redefined to SDL_main on Android) */
    SDL_main(0, nullptr);
}

} // extern "C"