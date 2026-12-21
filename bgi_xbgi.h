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

#undef setcolor
#define setcolor(c) cb_bgi_setcolor(c)

#undef setfillstyle
#define setfillstyle(p, c) cb_bgi_setfillstyle((p), (c))

#endif /* BGI_XBGI_H */