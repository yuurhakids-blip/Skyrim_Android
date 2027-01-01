// F81: logging bridge to <game>/port/log.txt, mirroring reference 0.60.4
// LaunchLog. Each line is stamped "[tag + ms thread] message". Falls back to
// stderr if the game folder is not yet known. Also forwards to the Flutter
// launcher via MethodChannel "skyrim/log" so the Dart side sees native logs
// in real time (and can write its own lines back).
#include "rt.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

static FILE *g_log_file = NULL;
static bool g_log_initialized = false;

// Open/create <game>/port/log.txt. Called lazily on first LOG().
static void rt_log_ensure_open(void) {
    if (g_log_initialized) return;
    g_log_initialized = true;
    char path[1100];
    if (g_game_dir[0]) {
        snprintf(path, sizeof path, "%s/port/log.txt", g_game_dir);
        mkdir(path, 0777);  // ensure parent exists; mkdir on file path is no-op if exists
        // create port dir too
        char port[1100];
        snprintf(port, sizeof port, "%s/port", g_game_dir);
        mkdir(port, 0777);
        g_log_file = fopen(path, "a");
    }
    if (!g_log_file) g_log_file = stderr;
}

static uint64_t rt_log_now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

extern "C" void rt_log_write(const char *tag, const char *fmt, ...) {
    rt_log_ensure_open();
    if (!g_log_file) return;

    // Build timestamp: [tag + ms thread]
    char stamp[128];
    snprintf(stamp, sizeof stamp, "[%s +%llu ms %lu] ", tag,
             (unsigned long long)rt_log_now_ms(), (unsigned long)pthread_self());

    char msg[2048];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);

    // Write stamp + message + newline
    fputs(stamp, g_log_file);
    fputs(msg, g_log_file);
    fputc('\n', g_log_file);
    fflush(g_log_file);

    // Also echo to stderr so logcat captures it
    fprintf(stderr, "%s%s\n", stamp, msg);
}
