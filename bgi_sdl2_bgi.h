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

static inline void cb_sdl_setcolor(int c)
{
    if (c & CB_RGB_FLAG) {
        setcolor(COLOR((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF));
    } else {
        setcolor(c);
    }
}

static inline void cb_sdl_setfillstyle(int pattern, int c)
{
    if (c & CB_RGB_FLAG) {
        setfillstyle(pattern, COLOR((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF));
    } else {
        setfillstyle(pattern, c);
    }
}

#undef setcolor
#define setcolor(c) cb_sdl_setcolor(c)

#undef setfillstyle
#define setfillstyle(p, c) cb_sdl_setfillstyle((p), (c))

#endif /* BGI_SDL2_BGI_H */
