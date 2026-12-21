/**
 * @file bgi_nt.h
 * @brief Some extra functions that allow to compile the game for Windows NT
 * using the patched OpenBGI library.
 */
#ifndef BGI_NT_H
#define BGI_NT_H
#include "graphics.h"

typedef struct {
    int gdriver;
    int gmode;
    int exitcode;
} graph_driver_t;

graph_driver_t cb_initgraph();
void cb_closegraph(graph_driver_t *drv);
int cb_is_rgb_mode(void);

static inline int cb_rgb(int r, int g, int b)
{
    return rgb(r, g, b);
}

static inline int cb_readkey(void)
{
    return readkey();
}

static inline int cb_anykeypressed(void)
{
    return anykeypressed();
}

#endif /* BGI_NT_H */
