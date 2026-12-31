/* Android NativeActivity entry point for libmain.so.
 *
 * Reference 0.60.4 (ANativeActivity_onCreate @ 0x77c7734, Ghidra) installs 16
 * activity callbacks, allocates a state object, creates an event pipe and
 * starts a detached worker thread. The worker runs the native launcher UI
 * (folder browser: root /storage/emulated/0, "Choose the Skyrim folder",
 * validates Data/Skyrim.esm, "Cannot read this folder (grant full file
 * access).") and that UI starts SkyrimActivity with the "game" extra. The
 * game's SDL_main then runs on SkyrimActivity's SDLMain thread via SDL's
 * nativeRunMain("libmain.so", "SDL_main", [gameDir]) - never from this
 * callback. (analysis/NATIVE_ACTIVITY_STARTUP_FINDINGS.md)
 *
 * The interactive launcher UI (EGL/ALooper dispatcher, folder browser) is not
 * ported yet. This worker keeps the reference structure (detached thread from
 * onCreated) and performs the one thing the launcher UI ultimately does:
 * locate the Skyrim folder the same way the browser does (sub-folders of
 * /storage/emulated/0 containing Data/Skyrim.esm - no hard-coded folder name)
 * and start SkyrimActivity with it. Deviation documented in
 * analysis/D3D9_GLES_ROADMAP.md (F41/F42).
 */

#ifdef __ANDROID__
#  include <android/native_activity.h>
#  include <jni.h>
#  include <pthread.h>
#  include <dirent.h>
#  include <sys/stat.h>
#  include <unistd.h>
#  include <stdio.h>
#  include <string.h>
#  include <android/log.h>
#  define SKYRIM_LOG(...) __android_log_print(ANDROID_LOG_INFO, "SkyrimNative", __VA_ARGS__)
#else
#  define SKYRIM_LOG(...) do {} while (0)
#endif

extern "C" {

#ifdef __ANDROID__
/* Reference browser root (libmain.so string "/storage/emulated/0") and the
 * game-data marker check_game_dir validates ("Data/Skyrim.esm"). Scans the
 * root's sub-folders only - the reference browser lists sub-folders
 * ("No sub-folders here") and the rt_fatal message tells players to keep the
 * game files outside Android/data. */
static int launcher_find_game_dir(char *out, size_t out_sz) {
    DIR *d = opendir("/storage/emulated/0");
    if (!d) {
        SKYRIM_LOG("launcher: cannot open /storage/emulated/0 (grant full file access)");
        return 0;
    }
    int found = 0;
    struct dirent *de;
    while (!found && (de = readdir(d)) != nullptr) {
        if (de->d_name[0] == '.') continue;
        char dir[1024];
        snprintf(dir, sizeof dir, "/storage/emulated/0/%s", de->d_name);
        struct stat st;
        if (stat(dir, &st) != 0 || !S_ISDIR(st.st_mode)) continue;
        char esm[1100];
        snprintf(esm, sizeof esm, "%s/Data/Skyrim.esm", dir);
        if (access(esm, R_OK) == 0) {
            snprintf(out, out_sz, "%s", dir);
            found = 1;
        }
    }
    closedir(d);
    return found;
}

/* Detached worker: the ported equivalent of the reference launcher UI's
 * end result - start SkyrimActivity with the "game" extra. */
static void *launcher_worker(void *arg) {
    ANativeActivity *activity = (ANativeActivity *)arg;
    JavaVM *vm = activity->vm;
    JNIEnv *env = nullptr;
    if (!vm || vm->GetEnv((void **)&env, JNI_VERSION_1_6) != JNI_OK) {
        if (vm && vm->AttachCurrentThread(&env, nullptr) != JNI_OK) {
            SKYRIM_LOG("launcher worker: AttachCurrentThread failed");
            return nullptr;
        }
    }

    char gamedir[1024] = "";
    if (!launcher_find_game_dir(gamedir, sizeof gamedir)) {
        SKYRIM_LOG("launcher: no Skyrim folder under /storage/emulated/0 "
                   "(choose the Skyrim folder - picker UI not ported)");
        if (vm) vm->DetachCurrentThread();
        return nullptr;
    }
    SKYRIM_LOG("launcher: game folder = %s", gamedir);

    jclass intent_cls = env->FindClass("android/content/Intent");
    jclass skyrim_cls = env->FindClass("com/bestrim/skyrim/SkyrimActivity");
    if (!intent_cls || !skyrim_cls) {
        SKYRIM_LOG("launcher: FindClass failed");
        env->ExceptionClear();
        if (vm) vm->DetachCurrentThread();
        return nullptr;
    }
    jmethodID intent_ctor = env->GetMethodID(intent_cls, "<init>",
                                             "(Landroid/content/Context;Ljava/lang/Class;)V");
    jmethodID put_extra = env->GetMethodID(intent_cls, "putExtra",
                                           "(Ljava/lang/String;Ljava/lang/String;)"
                                           "Landroid/content/Intent;");
    jobject intent = env->NewObject(intent_cls, intent_ctor, activity->clazz, skyrim_cls);
    env->CallObjectMethod(intent, put_extra, env->NewStringUTF("game"),
                          env->NewStringUTF(gamedir));

    jclass act_cls = env->GetObjectClass(activity->clazz);
    jmethodID start_activity = env->GetMethodID(act_cls, "startActivity",
                                                "(Landroid/content/Intent;)V");
    env->CallVoidMethod(activity->clazz, start_activity, intent);
    if (env->ExceptionCheck()) {
        SKYRIM_LOG("launcher: startActivity raised an exception");
        env->ExceptionDescribe();
        env->ExceptionClear();
    } else {
        SKYRIM_LOG("launcher: started SkyrimActivity (game=%s)", gamedir);
    }

    env->DeleteLocalRef(intent);
    env->DeleteLocalRef(intent_cls);
    env->DeleteLocalRef(skyrim_cls);
    env->DeleteLocalRef(act_cls);
    if (vm) vm->DetachCurrentThread();
    return nullptr;
}
#endif /* __ANDROID__ */

void ANativeActivity_onCreate(ANativeActivity *activity, void *savedState, size_t savedStateSize) {
    (void)savedState;
    (void)savedStateSize;

    /* Reference stores its state object here (activity+0x38 in the Ghidra
     * decompile); the port stores the activity pointer until the state object
     * exists. Do NOT start the game here: SDL_main belongs to SkyrimActivity's
     * SDLMain thread (reference 0.60.4 never calls it from this callback). */
    activity->instance = activity;
    SKYRIM_LOG("ANativeActivity_onCreate: libmain.so loaded (launcher UI not ported)");

#ifdef __ANDROID__
    /* Reference starts its detached worker thread here; the ported worker
     * locates the Skyrim folder and starts SkyrimActivity (see above). */
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_t t;
    if (pthread_create(&t, &attr, launcher_worker, activity) != 0)
        SKYRIM_LOG("ANativeActivity_onCreate: pthread_create failed");
    pthread_attr_destroy(&attr);
#endif
}

} // extern "C"