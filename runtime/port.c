/* port.c — port_opt / port_flag implementation matching 0.60.4 reference.
 * Reference: libmain.so 0.60.4, FUN_077c83d4 (port_flag) -> FUN_077c9440 (port_opt init)
 * and FUN_077c9440 reads launcher_ini.txt at <save>/launcher_ini.txt.
 * Format: section\tkey\tvalue (also key=value fallback), max 160 entries (0x9f),
 * key 32 bytes, value 96 bytes, stride 0x80. Case-insensitive strcasecmp on key.
 */
#define _GNU_SOURCE
#include "game.h"
#include "rt.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>

#define PORT_MAX_ENTRIES 160
#define PORT_KEY_SIZE 32
#define PORT_VAL_SIZE 96
#define PORT_STRIDE 0x80

static char port_table[PORT_MAX_ENTRIES][PORT_STRIDE];
static int port_count = 0;
static int port_inited = 0;

static void port_init_once(void) {
    if (port_inited) return;
    port_inited = 1;

    char path[1100];
    snprintf(path, sizeof path, "%s/launcher_ini.txt", g_save_dir);
    FILE *f = fopen(path, "r");
    if (!f) return;

    char line[256];
    while (fgets(line, sizeof line, f) && port_count < PORT_MAX_ENTRIES) {
        /* Strip CR/LF and trailing spaces */
        char *p = line + strlen(line) - 1;
        while (p >= line && (*p == '\r' || *p == '\n' || *p == ' ' || *p == '\t')) *p-- = '\0';
        if (!line[0] || line[0] == '#' || line[0] == ';') continue;

        /* Parse: section\tkey\tvalue OR key=value */
        char *section = NULL, *key = NULL, *value = NULL;
        char *tab1 = strchr(line, '\t');
        if (tab1) {
            *tab1 = '\0';
            section = line;
            char *tab2 = strchr(tab1 + 1, '\t');
            if (tab2) {
                *tab2 = '\0';
                key = tab1 + 1;
                value = tab2 + 1;
            }
        } else {
            char *eq = strchr(line, '=');
            if (eq) {
                *eq = '\0';
                key = line;
                value = eq + 1;
            }
        }
        if (!key || !value) continue;

        /* Store in table: key at offset 0, value at offset 0x20 (32) */
        strncpy(port_table[port_count], key, PORT_KEY_SIZE - 1);
        port_table[port_count][PORT_KEY_SIZE - 1] = '\0';
        strncpy(port_table[port_count] + 0x20, value, PORT_VAL_SIZE - 1);
        port_table[port_count][0x20 + PORT_VAL_SIZE - 1] = '\0';
        port_count++;
    }
    fclose(f);
}

/* port_opt(key, filename, buf, buflen)
 * If key found in table, copies value to buf, returns 1.
 * If not found and filename != NULL, reads first line of <g_save_dir>/filename
 * (or just filename if absolute) and stores it, returns 1 if successful.
 * Returns 0 if not found.
 */
int port_opt(const char *key, const char *filename, char *buf, size_t buflen) {
    port_init_once();
    if (!key) return 0;

    for (int i = 0; i < port_count; i++) {
        if (strcasecmp(port_table[i], key) == 0) {
            if (buf && buflen > 0) {
                strncpy(buf, port_table[i] + 0x20, buflen - 1);
                buf[buflen - 1] = '\0';
            }
            return 1;
        }
    }

    if (filename) {
        char fpath[1100];
        if (filename[0] == '/') {
            snprintf(fpath, sizeof fpath, "%s", filename);
        } else {
            snprintf(fpath, sizeof fpath, "%s/%s", g_save_dir, filename);
        }
        FILE *f = fopen(fpath, "r");
        if (f) {
            if (fgets(buf, buflen, f)) {
                char *p = buf + strlen(buf) - 1;
                while (p >= buf && (*p == '\r' || *p == '\n' || *p == ' ' || *p == '\t')) *p-- = '\0';
            }
            fclose(f);
            if (buf[0]) return 1;
        }
    }
    return 0;
}

/* port_flag(key, def)
 * Calls port_opt(key, NULL, buf, 16); returns true if present and first char != '0'.
 * If not present, returns def.
 */
int port_flag(const char *key, int def) {
    char buf[16];
    if (port_opt(key, NULL, buf, sizeof buf)) {
        return (buf[0] != '0') ? 1 : 0;
    }
    return def;
}
/* plus_guards_init — stub for reference 0.60.4 parity.
 * Called after all DllMain invocations and before SKSE handling.
 * Reference: FUN_07766f9c (likely). No 0.60.4 decompile available.
 * Purpose: likely sets up guard pages or memory protection.
 */
void plus_guards_init(void) {
    /* TODO: implement guard page initialization if needed.
     * For now, no-op to satisfy linker. */
}
