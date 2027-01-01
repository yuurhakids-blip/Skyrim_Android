#ifndef INPUT_H
#define INPUT_H

/* Input: XInput 1.3 shims backed by SDL game controllers, plus a virtual
 * pad fed by the keyboard (desktop) and the touch overlay (Android). */
#include "rt.h"
#include <SDL2/SDL.h>

extern int g_pad_keys[512];

static inline int pad_key_state(int keycode) {
    unsigned k = (unsigned)keycode;
    if (k >= 512u) return 0;
    return g_pad_keys[k];
}

extern SDL_GameController *g_pads[4];

typedef struct {
    uint16_t buttons;
    uint8_t lt, rt;
    int16_t lx, ly, rx, ry;
} VirtPad;

extern VirtPad g_virt;
extern uint32_t g_packet;
extern int g_nintendo;  /* swap A/B and X/Y on physical controllers */

void input_set_nintendo(int on);
void input_set_skip_cutscenes(int on);
int in_cutscene_level(void);
uint16_t skip_tap(void);

/* Pad map */
extern int g_padmap[24];
extern int g_padmap_loaded;
extern char g_game_dir[1024];

void input_load_padmap(void);
void padmap_apply(uint16_t *b, uint8_t *lt, uint8_t *rt,
                  int16_t *lx, int16_t *ly, int16_t *rx, int16_t *ry);
void input_set_virtual(uint16_t buttons, int16_t lx, int16_t ly, int16_t rx, int16_t ry, uint8_t lt, uint8_t rt);
void input_handle_event(const SDL_Event *e);

int input_pad_count(void);
void input_init(void);

/* F65: direct touch */
void input_set_direct_touch(int on);
int input_get_direct_touch(void);
void input_load_direct_touch(void);

#endif /* INPUT_H */