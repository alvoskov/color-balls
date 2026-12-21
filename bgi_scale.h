/**
 * @file bgi_scale.h
 * @brief Wrappers for some BGI functions that automatically rescale the imput
 * coordinates from the 640x350 resolution (EGA) to the 640x480 resolution
 * (VGA). It simplifies the adaptation for modern monitors that have square
 * pixels.
 */
#ifndef BGI_SCALE_H
#define BGI_SCALE_H

#ifdef _WIN32
#include "bgi_nt.h"
#elif defined(__WATCOMC__) && defined(__DOS__)
#include "bgi_wat.h"
#elif defined(USE_XBGI)
#include "bgi_xbgi.h"
#else
#include "bgi_sdl2_bgi.h"
#endif

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

/**
 * @brief EGA->VGA vertical scaling coefficient: 480 / 350 = 48 / 35
 */
#define SCALE_Y(y) (((y) * 48 + 17) / 35)

/* Wrappers for BGI functions with embedded scaling */
static inline void cb_bar(int left, int top, int right, int bottom)
{
    bar(left, SCALE_Y(top), right, SCALE_Y(bottom));
}

static inline void cb_rectangle(int left, int top, int right, int bottom)
{
    rectangle(left, SCALE_Y(top), right, SCALE_Y(bottom));
}

static inline void cb_line(int x1, int y1, int x2, int y2)
{
    line(x1, SCALE_Y(y1), x2, SCALE_Y(y2));
}

static inline void cb_outtextxy(int x, int y, const char *text)
{
    outtextxy(x, SCALE_Y(y), (char *) text);
}

static inline int cb_textwidth(const char *text)
{
    return textwidth((char *) text);
}

static inline void cb_fillellipse(int x, int y, int rx, int ry)
{
    fillellipse(x, SCALE_Y(y), rx, SCALE_Y(ry));
}

static inline void cb_ellipse(int x, int y, int stangle, int endangle, int rx, int ry)
{
    ellipse(x, SCALE_Y(y), stangle, endangle, rx, SCALE_Y(ry));
}

#endif /* BGI_SCALE_H */
