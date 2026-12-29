/* Android NativeActivity entry point for libmain.so.
 *
 * Reference startup owns callback/event setup and SDL_main runs only after its
 * activity state becomes ready. Renderer/window setup belongs to SDL_main's
 * platform_init and graphics startup, not NativeActivity_onCreate.
 */

#ifdef __ANDROID__
#  include <android/native_activity.h>
#endif

extern "C" {

void ANativeActivity_onCreate(ANativeActivity *activity, void *savedState, size_t savedStateSize) {
    (void)activity;
    (void)savedState;
    (void)savedStateSize;
}

}
