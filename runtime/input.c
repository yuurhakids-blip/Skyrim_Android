/* Input: XInput 1.3 shims backed by SDL game controllers, plus a virtual
 * pad fed by the keyboard (desktop) and the touch overlay (Android). */
#include "rt.h"
#include "input.h"
#include <SDL2/SDL.h>

/* SDL game controllers (pad 0-3) */
SDL_GameController *g_pads[4];

/* Virtual pad state (keyboard/touch input) */
VirtPad g_virt;

/* Packet counter (incremented on any input change) */
uint32_t g_packet;

/* Nintendo button layout swap (A/B and X/Y) */
int g_nintendo;

void input_set_nintendo(int on) { g_nintendo = on; g_packet++; }

/* Pad key states (0x81d57e0, 512 entries) — defined here (not in
 * gen/jni.c) so both lbgen OBJECT library and main SHARED library can see
 * the symbol. gen/jni.c declares it extern for Pad_nKey writes. */
int g_pad_keys[512];

/* F65: direct touch state — when enabled, SDL touch events are forwarded
 * to the game as mouse/touch input instead of being consumed by the UI. */
int g_direct_touch = 0;

void input_set_direct_touch(int on) {
    g_direct_touch = on ? 1 : 0;
}

int input_get_direct_touch(void) {
    return g_direct_touch;
}

/* F68: direct touch is persisted by the launcher as "direct_touch <0|1>" in
 * <game>/launcher.cfg. The launcher process cannot call input_set_direct_touch
 * (libmain.so is not loaded until SkyrimActivity runs), so the runtime reads
 * the setting here at startup and the game honors the launcher's choice. */
void input_load_direct_touch(void) {
    char path[1100];
    snprintf(path, sizeof path, "%s/launcher.cfg", g_game_dir);
    FILE *f = fopen(path, "r");
    if (!f) return;
    char line[1200];
    while (fgets(line, sizeof line, f)) {
        if (!strncmp(line, "direct_touch ", 13)) {
            g_direct_touch = atoi(line + 13) ? 1 : 0;
            break;
        }
    }
    fclose(f);
}

/* Skip Cutscenes: story cutscenes are levels of their own. While one is
 * playing or starting, pad 0 taps Start, which skips it, and A, which also
 * gets past the "press any key" screen of the level loading next. */
static int g_skip_cutscenes;
void input_set_skip_cutscenes(int on) { g_skip_cutscenes = on; }
/* The level being played: world (0x960894) +0x12C; level +0x64 flags, where
 * 0x20 intro, 0x40 cutscene/midtro and 0x80 outro mark cutscene levels. */
int in_cutscene_level(void) {
#ifndef GAME_BATMAN
    return 0;  /* no cutscene skip for Marvel */
#endif
    uint32_t w = M32(0x960894), lv = w >= 0x10000 ? M32(w + 0x12C) : 0;
    if (lv < 0x10000) lv = M32(0xACA89C);  /* none yet: the one being started */
    return lv >= 0x10000 && (M8(lv + 0x64) & 0xE0);
}
uint16_t skip_tap(void) {
    if (!g_skip_cutscenes || !in_cutscene_level()) return 0;
    uint32_t t = SDL_GetTicks() % 300;  /* Start at 0-60 ms, A at 150-210 ms */
    return t < 60 ? 0x10 : (t >= 150 && t < 210) ? 0x1000 : 0;
}

static const struct { SDL_Keycode key; uint16_t bit; } k_keymap[] = {
    {SDLK_UP, 0x1}, {SDLK_DOWN, 0x2}, {SDLK_LEFT, 0x4}, {SDLK_RIGHT, 0x8},
    {SDLK_RETURN, 0x10}, {SDLK_ESCAPE, 0x20}, {SDLK_SPACE, 0x1000}, {SDLK_LCTRL, 0x2000},
    {SDLK_LSHIFT, 0x4000}, {SDLK_TAB, 0x8000}, {SDLK_q, 0x100}, {SDLK_e, 0x200},
};

/* ---- F55: padmap.cfg controller remap ----
 * The launcher writes <game>/port/save/padmap.cfg, lines
 * "<action> <android-keycode>" (ref FUN_077b8aa8). SkyrimActivity's
 * dispatchKeyEvent -> Pad.d -> native Pad_nKey stores raw keycode states
 * (g_pad_keys in gen/jni.c, ref global 0x81d57e0); this module maps
 * physical keycodes onto the virtual XInput state per the mapping.
 *
 * Action order = ref row-label table (relative pointers @R2 0x2d2788):
 *   0 B, 1 A, 2 Y, 3 X, 4 Right bumper, 5 Left bumper, 6 Right trigger,
 *   7 Left trigger, 8 Back, 9 Start, 10 Right stick press,
 *   11 Left stick press, 12 D-Pad down, 13 D-Pad up, 14 D-Pad right,
 *   15 D-Pad left, 16 LS-down, 17 LS-up, 18 LS-right, 19 LS-left,
 *   20 RS-down, 21 RS-up, 22 RS-right, 23 RS-left.
 * Keycodes: 19-23 D-pad Up/Down/Left/Right/Center, 96-110 gamepad
 * buttons (A=96 B=97 X=99 Y=100 L1=102 R1=103 L2=104 R2=105 L3=106
 * R3=107 Start=108 Select=109 Mode=110).
 *
 * Precedence in fill_state: SDL controller < touch/keyboard virtual
 * < padmap remap (the user's explicit mapping wins). Pad 0 only (the
 * Pad.java key state is one global device). Mappings load once at
 * startup (input_load_padmap after check_game_dir); changes need a
 * game restart, like the reference. */
int g_padmap[24];
int g_padmap_loaded;

void input_load_padmap(void) {
    for (int i = 0; i < 24; i++) g_padmap[i] = 0;
    g_padmap_loaded = 0;
    char path[1100];
    snprintf(path, sizeof path, "%s/port/save/padmap.cfg", g_game_dir);
    FILE *f = fopen(path, "r");
    if (!f) return;
    char line[64];
    while (fgets(line, sizeof line, f)) {
        int action = -1, key = 0;
        if (sscanf(line, "%d %d", &action, &key) == 2 &&
            action >= 0 && action < 24) {
            g_padmap[action] = key;
        }
    }
    fclose(f);
    g_padmap_loaded = 1;
}

static const uint16_t k_padmap_bits[24] = {
    0x2000, 0x1000, 0x8000, 0x4000, 0x200, 0x100, 0, 0,
    0x20, 0x10, 0x80, 0x40, 0x2, 0x1, 0x8, 0x4,
    0, 0, 0, 0, 0, 0, 0, 0,
};

void padmap_apply(uint16_t *b, uint8_t *lt, uint8_t *rt,
                         int16_t *lx, int16_t *ly, int16_t *rx, int16_t *ry) {
    if (!g_padmap_loaded) return;
    for (int a = 0; a < 24; a++) {
        int k = g_padmap[a];
        if (k <= 0 || !pad_key_state(k)) continue;
        if (a < 16) {
            *b |= k_padmap_bits[a];
        } else if (a == 6) {
            if (*rt < 255) *rt = 255; /* Right trigger */
        } else if (a == 7) {
            if (*lt < 255) *lt = 255; /* Left trigger */
        } else {
            switch (a) {
            case 16: *ly = 32767; break;  /* LS down */
            case 17: *ly = -32767; break; /* LS up */
            case 18: *lx = 32767; break;  /* LS right */
            case 19: *lx = -32767; break; /* LS left */
            case 20: *ry = 32767; break;  /* RS down */
            case 21: *ry = -32767; break; /* RS up */
            case 22: *rx = 32767; break;  /* RS right */
            case 23: *rx = -32767; break; /* RS left */
            default: break;
            }
        }
    }
}

void input_set_virtual(uint16_t buttons, int16_t lx, int16_t ly, int16_t rx, int16_t ry, uint8_t lt, uint8_t rt) {
    g_virt.buttons = buttons;
    g_virt.lx = lx; g_virt.ly = ly; g_virt.rx = rx; g_virt.ry = ry;
    g_virt.lt = lt; g_virt.rt = rt;
    g_packet++;
}

void input_handle_event(const SDL_Event *e) {
    switch (e->type) {
    case SDL_CONTROLLERDEVICEADDED:
        for (int i = 0; i < 4; i++)
            if (!g_pads[i]) { g_pads[i] = SDL_GameControllerOpen(e->cdevice.which); break; }
        break;
    case SDL_CONTROLLERDEVICEREMOVED:
        for (int i = 0; i < 4; i++)
            if (g_pads[i] && SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(g_pads[i])) == e->cdevice.which) {
                SDL_GameControllerClose(g_pads[i]);
                g_pads[i] = NULL;
            }
        break;
    case SDL_KEYDOWN:
    case SDL_KEYUP:
        for (unsigned i = 0; i < sizeof k_keymap / sizeof k_keymap[0]; i++)
            if (k_keymap[i].key == e->key.keysym.sym) {
                if (e->type == SDL_KEYDOWN) g_virt.buttons |= k_keymap[i].bit;
                else g_virt.buttons &= (uint16_t)~k_keymap[i].bit;
                g_packet++;
            }
        {
            /* WASD = left stick; tracked from events so scripted keys work too */
            static int held[4];
            static const SDL_Keycode wasd[4] = {SDLK_w, SDLK_a, SDLK_s, SDLK_d};
            for (int i = 0; i < 4; i++)
                if (e->key.keysym.sym == wasd[i]) held[i] = e->type == SDL_KEYDOWN;
            g_virt.lx = (int16_t)((held[3] ? 32767 : 0) - (held[1] ? 32767 : 0));
            g_virt.ly = (int16_t)((held[0] ? 32767 : 0) - (held[2] ? 32767 : 0));
            g_packet++;
        }
        break;
    }
}

static void fill_state(int idx, uint32_t g) {
    uint16_t b = 0;
    uint8_t lt = 0, rt = 0;
    int16_t lx = 0, ly = 0, rx = 0, ry = 0;
    SDL_GameController *p = g_pads[idx];
    if (p) {
        static const struct { SDL_GameControllerButton b; uint16_t bit; } map[] = {
            {SDL_CONTROLLER_BUTTON_DPAD_UP, 0x1}, {SDL_CONTROLLER_BUTTON_DPAD_DOWN, 0x2},
            {SDL_CONTROLLER_BUTTON_DPAD_LEFT, 0x4}, {SDL_CONTROLLER_BUTTON_DPAD_RIGHT, 0x8},
            {SDL_CONTROLLER_BUTTON_START, 0x10}, {SDL_CONTROLLER_BUTTON_BACK, 0x20},
            {SDL_CONTROLLER_BUTTON_LEFTSTICK, 0x40}, {SDL_CONTROLLER_BUTTON_RIGHTSTICK, 0x80},
            {SDL_CONTROLLER_BUTTON_LEFTSHOULDER, 0x100}, {SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, 0x200},
            {SDL_CONTROLLER_BUTTON_A, 0x1000}, {SDL_CONTROLLER_BUTTON_B, 0x2000},
            {SDL_CONTROLLER_BUTTON_X, 0x4000}, {SDL_CONTROLLER_BUTTON_Y, 0x8000},
        };
        for (unsigned i = 0; i < sizeof map / sizeof map[0]; i++)
            if (SDL_GameControllerGetButton(p, map[i].b)) b |= map[i].bit;
        if (g_nintendo)
            b = (uint16_t)((b & 0x0FFF) | ((b & 0x1000) << 1) | ((b & 0x2000) >> 1) |
                           ((b & 0x4000) << 1) | ((b & 0x8000) >> 1));
        lt = (uint8_t)(SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_TRIGGERLEFT) >> 7);
        rt = (uint8_t)(SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) >> 7);
        lx = SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_LEFTX);
        ly = (int16_t)~SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_LEFTY);
        rx = SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_RIGHTX);
        ry = (int16_t)~SDL_GameControllerGetAxis(p, SDL_CONTROLLER_AXIS_RIGHTY);
    }
    if (idx == 0) {
        b |= g_virt.buttons | skip_tap();
        if (g_virt.lt) lt = g_virt.lt;
        if (g_virt.rt) rt = g_virt.rt;
        if (g_virt.lx || g_virt.ly) { lx = g_virt.lx; ly = g_virt.ly; }
        if (g_virt.rx || g_virt.ry) { rx = g_virt.rx; ry = g_virt.ry; }
        /* F55: padmap.cfg remap wins over touch/keyboard virtuals */
        padmap_apply(&b, &lt, &rt, &lx, &ly, &rx, &ry);
    }
    { /* a new packet number whenever the reported state changes */
        static uint16_t last_b[4];
        if (b != last_b[idx & 3]) { last_b[idx & 3] = b; g_packet++; }
    }
    M32(g) = g_packet;
    M16(g + 4) = b;
    M8(g + 6) = lt;
    M8(g + 7) = rt;
    M16(g + 8) = (uint16_t)lx;
    M16(g + 10) = (uint16_t)ly;
    M16(g + 12) = (uint16_t)rx;
    M16(g + 14) = (uint16_t)ry;
}

static int connected(uint32_t i) { return i == 0 || (i < 4 && g_pads[i]); }

SHIM(XInputGetState) {
    uint32_t i = ARG(0);
    if (!connected(i)) RET(1167, 2);
    fill_state((int)i, ARG(1));
    RET(0, 2);
}
SHIM(XInputSetState) {
    uint32_t i = ARG(0);
    if (!connected(i)) RET(1167, 2);
    if (i < 4 && g_pads[i])
        SDL_GameControllerRumble(g_pads[i], M16(ARG(1)), M16(ARG(1) + 2), 200);
    RET(0, 2);
}
SHIM(XInputGetCapabilities) {
    uint32_t i = ARG(0);
    if (!connected(i)) RET(1167, 3);
    uint32_t g = ARG(2);
    memset(MEM + g, 0, 20);
    M8(g) = 1;       /* XINPUT_DEVTYPE_GAMEPAD */
    M8(g + 1) = 1;   /* XINPUT_DEVSUBTYPE_GAMEPAD */
    M16(g + 4) = 0xF3FF;
    M8(g + 6) = 0xFF; M8(g + 7) = 0xFF;
    M16(g + 8) = 0xFFC0; M16(g + 10) = 0xFFC0; M16(g + 12) = 0xFFC0; M16(g + 14) = 0xFFC0;
    M16(g + 16) = 0xFF; M16(g + 18) = 0xFF;
    RET(0, 3);
}

/* Pads the game is told about: pad 0 (touch overlay, keyboard, first SDL
 * controller) always, plus any further SDL controllers. */
int input_pad_count(void) {
    int n = 1;
    while (n < 4 && g_pads[n]) n++;
    return n;
}

/* Replaces the game's IsXInputDevice (0x51E280, cdecl, GUID *guidProduct),
 * which asks WMI for "IG_" device ids. Our pads use the 360 pad's product id. */
#ifdef GAME_BATMAN
void f_51E280(CPU *c) {
    RETC(M32(ARG(0)) == 0x028E045Eu);
}
#endif

static const ShimDef defs[] = {
    {"XINPUT1_3.dll", "#2", shim_XInputGetState},
    {"XINPUT1_3.dll", "#3", shim_XInputSetState},
    {"XINPUT1_3.dll", "#4", shim_XInputGetCapabilities},
    {"XINPUT1_3.dll", "XInputGetState", shim_XInputGetState},
    {"XINPUT1_3.dll", "XInputSetState", shim_XInputSetState},
    {"XINPUT1_3.dll", "XInputGetCapabilities", shim_XInputGetCapabilities},
    {NULL, NULL, NULL}
};

void input_init(void) { rt_register_shims(defs); }