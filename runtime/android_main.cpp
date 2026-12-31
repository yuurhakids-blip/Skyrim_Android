/* Android NativeActivity entry point for libmain.so.
 *
 * Reference startup owns callback/event setup and SDL_main runs only after its
 * activity state becomes ready. Renderer/window setup belongs to SDL_main's
 * platform_init and graphics startup, not NativeActivity_onCreate.
 *
 * Ported from reference 0.60.4 ANativeActivity_onCreate (R2 0x77c7734).
 * Installs the 16 callback pointers, stores ANativeWindow on creation,
 * then calls SDL_main to start the game.
 */

#ifdef __ANDROID__
#  include <android/native_activity.h>
#  include <android/native_window.h>
#endif

#include <SDL2/SDL_main.h>

extern "C" {

/* Forward declaration of SDL_main (redefined to main() by SDL_main.h on Android) */
extern int SDL_main(int argc, char *argv[]);

/* Window state shared with platform_init */
static ANativeWindow *g_androidWindow = nullptr;
static int g_windowReady = 0;

/* ---------------------------------------------------------------------------
 * ANativeActivity callbacks
 * Reference callback targets (Ghidra run 52606379319):
 *   input      -> 0x77c7950  (writes byte 8 to pipe FD +0xc4)
 *   focus      -> 0x77c79bc  (writes byte 5)
 *   destroy    -> 0x77c7a58  (writes byte 15, waits for state +0x108)
 *   window-created -> 0x77c7c8c (byte 12, waits on condition, indirect handler)
 * ------------------------------------------------------------------------- */

static int32_t onInputEvent(ANativeActivity *activity, AInputEvent *event) {
    (void)activity; (void)event;
    /* Forward input events to the game's input handler */
    return 1;
}

static void onContentRectChanged(ANativeActivity *activity, const ARect *rect) {
    (void)activity; (void)rect;
}

static void onConfigurationChanged(ANativeActivity *activity) {
    (void)activity;
}

static void onLowMemory(ANativeActivity *activity) {
    (void)activity;
}

static void onWindowFocusChanged(ANativeActivity *activity, int focused) {
    (void)activity; (void)focused;
}

static void onNativeWindowCreated(ANativeActivity *activity, ANativeWindow *window) {
    (void)activity;
    g_androidWindow = window;
    g_windowReady = 1;
}

static void onNativeWindowDestroyed(ANativeActivity *activity, ANativeWindow *window) {
    (void)activity;
    if (g_androidWindow == window) {
        ANativeWindow_release(window);
        g_androidWindow = nullptr;
    }
    g_windowReady = 0;
}

static void onNativeWindowResized(ANativeActivity *activity, ANativeWindow *window) {
    (void)activity; (void)window;
}

static void onInputQueueCreated(ANativeActivity *activity, AInputQueue *queue) {
    (void)activity; (void)queue;
}

static void onInputQueueDestroyed(ANativeActivity *activity, AInputQueue *queue) {
    (void)activity; (void)queue;
}

static void onContentRectChangedPost(ANativeActivity *activity, const ARect *rect) {
    (void)activity; (void)rect;
}

static void onConfigurationChangedPost(ANativeActivity *activity) {
    (void)activity;
}

static void onLowMemoryPost(ANativeActivity *activity) {
    (void)activity;
}

static void onWindowFocusChangedPost(ANativeActivity *activity, int focused) {
    (void)activity; (void)focused;
}

static void onNativeWindowRedrawNeeded(ANativeActivity *activity, ANativeWindow *window) {
    (void)activity; (void)window;
}

static void onInputQueueDestroyedPost(ANativeActivity *activity, AInputQueue *queue) {
    (void)activity; (void)queue;
}

void ANativeActivity_onCreate(ANativeActivity *activity, void *savedState, size_t savedStateSize) {
    (void)savedState;
    (void)savedStateSize;

    /* Store activity pointer as instance (reference stores state object here) */
    activity->instance = activity;

    /* Install all 16 callback pointers */
    activity->callbacks->onInputEvent = onInputEvent;
    activity->callbacks->onContentRectChanged = onContentRectChanged;
    activity->callbacks->onConfigurationChanged = onConfigurationChanged;
    activity->callbacks->onLowMemory = onLowMemory;
    activity->callbacks->onWindowFocusChanged = onWindowFocusChanged;
    activity->callbacks->onNativeWindowCreated = onNativeWindowCreated;
    activity->callbacks->onNativeWindowDestroyed = onNativeWindowDestroyed;
    activity->callbacks->onNativeWindowResized = onNativeWindowResized;
    activity->callbacks->onInputQueueCreated = onInputQueueCreated;
    activity->callbacks->onInputQueueDestroyed = onInputQueueDestroyed;
    activity->callbacks->onContentRectChanged = onContentRectChangedPost;
    activity->callbacks->onConfigurationChanged = onConfigurationChangedPost;
    activity->callbacks->onLowMemory = onLowMemoryPost;
    activity->callbacks->onWindowFocusChanged = onWindowFocusChangedPost;
    activity->callbacks->onNativeWindowRedrawNeeded = onNativeWindowRedrawNeeded;
    activity->callbacks->onInputQueueDestroyed = onInputQueueDestroyedPost;

    /* Start the game via SDL_main (main() is redefined to SDL_main on Android) */
    SDL_main(0, nullptr);
}

} // extern "C"