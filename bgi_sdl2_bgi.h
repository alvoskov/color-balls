/**
 * @file bgi_sdl2_bgi.h
 * @brief An implementation of BGI graphic API based on SDL2_bgi library.
 */
#ifndef BGI_SDL2_BGI_H
#define BGI_SDL2_BGI_H
#include "SDL2_bgi/SDL2_bgi.h"

typedef struct {
    int gdriver;
    int gmode;
    int exitcode;
} graph_driver_t;

graph_driver_t cb_initgraph(void);
void cb_closegraph(graph_driver_t *drv);
int cb_is_rgb_mode(void);
int cb_rgb(int r, int g, int b);
int cb_readkey(void);
int cb_anykeypressed(void);
void cb_sdl_refresh(void);

#define CB_RGB_FLAG 0x01000000

static const Uint32 cb_ega_palette[16] = {
    0x000000, //  0: BLACK
    0x0000AA, //  1: BLUE
    0x00AA00, //  2: GREEN
    0x00AAAA, //  3: CYAN
    0xAA0000, //  4: RED
    0xAA00AA, //  5: MAGENTA
    0xAA5500, //  6: BROWN
    0xAAAAAA, //  7: LIGHTGRAY
    0x555555, //  8: DARKGRAY
    0x5555FF, //  9: LIGHTBLUE
    0x55FF55, // 10: LIGHTGREEN
    0x55FFFF, // 11: LIGHTCYAN
    0xFF5555, // 12: LIGHTRED
    0xFF55FF, // 13: LIGHTMAGENTA
    0xFFFF55, // 14: YELLOW
    0xFFFFFF  // 15: WHITE
};

static inline void cb_sdl_setcolor(int c)
{
    if (c & CB_RGB_FLAG) {
        setcolor(COLOR((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF));
    } else if (c >= 0 && c < 16) {
        const Uint32 rgb = cb_ega_palette[c];
        setcolor(COLOR((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF));
    } else {
        setcolor(c);
    }
}

static inline void cb_sdl_setfillstyle(int pattern, int c)
{
    if (c & CB_RGB_FLAG) {
        setfillstyle(pattern, COLOR((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF));
    } else if (c >= 0 && c < 16) {
        Uint32 rgb = cb_ega_palette[c];
        setfillstyle(pattern, COLOR((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF));
    } else {
        setfillstyle(pattern, c);
    }
}

#undef setcolor
#define setcolor(c) cb_sdl_setcolor(c)

#undef setfillstyle
#define setfillstyle(p, c) cb_sdl_setfillstyle((p), (c))

#endif /* BGI_SDL2_BGI_H */
