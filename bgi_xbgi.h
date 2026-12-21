/**
 * @file bgi_sdl2_bgi.h
 * @brief An implementation of BGI graphic API based on Xbgi library.
 */
#ifndef BGI_XBGI_H
#define BGI_XBGI_H
#include <graphics.h>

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
void cb_bgi_setcolor(int c);
void cb_bgi_setfillstyle(int pattern, int c);
void cb_bgi_ellipse(int x, int y, int stangle, int endangle, int xradius, int yradius);

#undef setcolor
#define setcolor(c) cb_bgi_setcolor(c)

#undef setfillstyle
#define setfillstyle(p, c) cb_bgi_setfillstyle((p), (c))

#undef ellipse
#define ellipse(x, y, st, end, xr, yr) cb_bgi_ellipse((x), (y), (st), (end), (xr), (yr))

#endif /* BGI_XBGI_H */
