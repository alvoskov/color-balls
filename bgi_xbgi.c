#include "bgi_xbgi.h"
#include <X11/Xlib.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

extern Display *dpy;
extern GC fill_gc;

static const uint32_t cb_ega_palette[16] = {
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

static int pending_scancode = 0;

graph_driver_t cb_initgraph(void)
{
    graph_driver_t drv = {.gdriver = VGA, .gmode = VGAHI, .exitcode = 0};
    initgraph(&drv.gdriver, &drv.gmode, "");
    if (drv.exitcode == grOk) {
        // Load "canonical" EGA colors to the 0..15 slots of the rgb_palette table
        for (int i = 0; i < 16; i++) {
            const uint32_t rgb = cb_ega_palette[i];
            setrgbpalette(i, (rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
        }
    }
    drv.exitcode = graphresult();
    return drv;
}

void cb_closegraph(graph_driver_t *drv)
{
    (void) drv;
    closegraph();
}

int cb_is_rgb_mode(void)
{
    return 1;
}

/**
 * @brief Convert X11 KeySym to classical scancodes (or -1 if the key should
 * be ignored)
 */
static int translate_keysym(KeySym ks)
{
    switch (ks) {
        /* Arrow and NumPad without NumLock -> DOS extended scan codes */
        case XK_Left:
        case XK_KP_Left:
            pending_scancode = 0x4B;
            return 0;

        case XK_Right:
        case XK_KP_Right:
            pending_scancode = 0x4D;
            return 0;

        case XK_Up:
        case XK_KP_Up:
            pending_scancode = 0x48;
            return 0;

        case XK_Down:
        case XK_KP_Down:
            pending_scancode = 0x50;
            return 0;

        /* NumPad with enabled NumLock or '5' central button */
        case XK_KP_0: return '0';
        case XK_KP_1: return '1';
        case XK_KP_2: return '2';
        case XK_KP_3: return '3';
        case XK_KP_4: return '4';
        case XK_KP_5:
        case XK_KP_Begin:
            return '5';
        case XK_KP_6: return '6';
        case XK_KP_7: return '7';
        case XK_KP_8: return '8';
        case XK_KP_9: return '9';
        case XK_KP_Add: return '+';

        /* Control keys */
        case XK_Escape:
            return 0x1B;
        case XK_Return:
        case XK_KP_Enter:
            return 0x0D;
        case XK_Tab:
        case XK_KP_Tab:
            return 0x09;
        case XK_BackSpace:
            return 0x08;
        case XK_space:
        case XK_KP_Space:
            return ' ';

        default:
            /* Ordinary typed ASCI symbols (letters, number from the upper row, '+', etc.) */
            if (ks >= 0x20 && ks <= 0x7E) {
                return (int)ks;
            }
            /* All other control keys (Shift, Ctrl, Alt, NumLock, CapsLock etc.) are ignored */
            return -1;
    }
}


int cb_anykeypressed(void)
{
    if (pending_scancode != 0) {
        return 1;
    }

    XEvent ev;
    while (XCheckTypedWindowEvent(dpy, window, KeyPress, &ev)) {
        KeySym ks = XLookupKeysym(&ev.xkey, 0);
        int code = translate_keysym(ks);
        if (code >= 0) {
            /* Кладём валидное нажатие обратно, чтобы его забрал cb_readkey() */
            XPutBackEvent(dpy, &ev);
            pending_scancode = 0; /* сбросим, так как translate_keysym выставит его заново в cb_readkey */
            return 1;
        }
        /* Невалидные/служебные клавиши (NumLock, Shift и т.д.) просто съедаем и не оставляем в очереди! */
    }
    return 0;
}

int cb_readkey(void)
{
    if (pending_scancode != 0) {
        int sc = pending_scancode;
        pending_scancode = 0;
        return sc;
    }

    XEvent ev;
    while (1) {
        XNextEvent(dpy, &ev);
        if (ev.type == KeyPress) {
            KeySym ks = XLookupKeysym(&ev.xkey, 0);
            int code = translate_keysym(ks);
            if (code >= 0) {
                return code;
            }
        }
    }
}

#undef setcolor
#undef setfillstyle

int cb_rgb(int r, int g, int b)
{
    static int cur_rgb_slot = 16; /* 0..15 is reserved for EGA pallete */
    const int slot = cur_rgb_slot;

    setrgbpalette(slot, r & 0xFF, g & 0xFF, b & 0xFF);

    if (++cur_rgb_slot >= MAXRGBCOLORS) {
        cur_rgb_slot = 16;
    }
    return slot;
}

void cb_bgi_setcolor(int c)
{
    if (c >= 0 && c < MAXRGBCOLORS) {
        unsigned long px = rgb_palette[c].pixel_value;
        current_rgb_colour = px;
        fg_rgb_colour = px;
        rgb_mode = 1;
        setrgbcolor(c);
    } else {
        rgb_mode = 0;
        setcolor(c);
    }
}

void cb_bgi_setfillstyle(int pattern, int c)
{
    if (c >= 0 && c < MAXRGBCOLORS) {
        unsigned long px = rgb_palette[c].pixel_value;
        // Reset the fill pattern (SOLID_FILL etc.)
        setfillstyle(pattern, WHITE);
        // Then write the required RGB pixel to the all fill variables of libXbgi
        current_rgb_colour = px;
        rgb_mode = 1;
        XSetForeground(dpy, fill_gc, px);
    } else {
        rgb_mode = 0;
        setfillstyle(pattern, c);
    }
}

#undef ellipse

void cb_bgi_ellipse(int x, int y, int stangle, int endangle, int xradius, int yradius)
{
    const int X = x - xradius + VPorigin.x;
    const int Y = y - yradius + VPorigin.y;

    // Normalize angles to the BGI standard: the arc always goes counterclockwise
    int span = endangle - stangle;
    if (span < 0) {
        span += 360;
    }

    const int angle1 = stangle * 64;
    int angle2 = span * 64;

    const double radian1 = (double)stangle * (M_PI / 180.0);
    const double radian2 = (double)(stangle + span) * (M_PI / 180.0);

    const unsigned int major = (unsigned int)(2 * xradius);
    const unsigned int minor = (unsigned int)(2 * yradius);

    XDrawArc(dpy, drawable, gc, X, Y, major, minor, angle1, angle2);
    if (visual_page == active_page) {
        XDrawArc(dpy, window, gc, X, Y, major, minor, angle1, angle2);
    }

    last_arc.x = x;
    last_arc.y = y;
    last_arc.xstart = x + (int)(xradius * cos(radian1));
    last_arc.ystart = y - (int)(yradius * sin(radian1));
    last_arc.xend   = x + (int)(xradius * cos(radian2));
    last_arc.yend   = y - (int)(yradius * sin(radian2));

    CP.x = last_arc.xend;
    CP.y = last_arc.yend;
}
