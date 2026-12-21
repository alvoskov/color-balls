/**
 * @file bgi_wat.h
 * @brief An implementation of BGI graphic API based on Open Watcom graphic
 * library (graph.lib and graph.h), also contains wrappers for some conio.h
 * functions for keybord. Allows to compile the game as a DOS protected mode
 * application.
 */
#ifndef BGI_WATCOM_H
#define BGI_WATCOM_H

#include <graph.h>
#include <conio.h>

/* Constants for BGI mode (just stubs for compatibility) */
enum graphics_drivers {
    DETECT = 0,
    VGA    = 9
};

enum graphics_modes {
    VGAHI  = 2   /* 640x480, 16 colors */
};

/* Standard 16-color BGI palette */
enum colors {
    BLACK        = 0,
    BLUE         = 1,
    GREEN        = 2,
    CYAN         = 3,
    RED          = 4,
    MAGENTA      = 5,
    BROWN        = 6,
    LIGHTGRAY    = 7,
    DARKGRAY     = 8,
    LIGHTBLUE    = 9,
    LIGHTGREEN   = 10,
    LIGHTCYAN    = 11,
    LIGHTRED     = 12,
    LIGHTMAGENTA = 13,
    YELLOW       = 14,
    WHITE        = 15
};

/* BGI filling styles */
enum fill_patterns {
    EMPTY_FILL      = 0,
    SOLID_FILL      = 1,
    LINE_FILL       = 2,
    LTSLASH_FILL    = 3,
    SLASH_FILL      = 4,
    BKSLASH_FILL    = 5,
    LTBKSLASH_FILL  = 6,
    HATCH_FILL      = 7,
    XHATCH_FILL     = 8,
    INTERLEAVE_FILL = 9,
    WIDE_DOT_FILL   = 10,
    CLOSE_DOT_FILL  = 11,
    USER_FILL       = 12
};

enum line_styles {
    SOLID_LINE      = 0,
    DOTTED_LINE     = 1,
    CENTER_LINE     = 2,
    DASHED_LINE     = 3,
    USERBIT_LINE    = 4,

    NORM_WIDTH      = 1,
    THICK_WIDTH     = 3
};

/* Graphical mode initialization results */
typedef struct {
    int gdriver;
    int gmode;
    int exitcode;
} graph_driver_t;

/* BGI core initialization/closing functions */
graph_driver_t cb_initgraph(void);
void cb_closegraph(graph_driver_t *drv);

/* BGI basic functions */
void setcolor(int color);
void setbkcolor(int color);
void setfillstyle(int pattern, int color);
void setlinestyle(int linestyle, unsigned upattern, int thickness);
void cleardevice(void);

void line(int x1, int y1, int x2, int y2);
void rectangle(int left, int top, int right, int bottom);
void bar(int left, int top, int right, int bottom);
void ellipse(int x, int y, int stangle, int endangle, int xradius, int yradius);
void fillellipse(int x, int y, int xradius, int yradius);

void outtextxy(int x, int y, const char *textstring);
int  textwidth(const char *textstring);
int  textheight(const char *textstring);

/* Functions for RGB colors */
int cb_is_rgb_mode(void);
short alloc_rgb(int r, int g, int b);
static inline int cb_rgb(int r, int g, int b)
{
    return alloc_rgb(r, g, b);
}

/* Functions for interaction with keyboard */
static inline int cb_readkey(void)
{
    return getch();
}

static inline int cb_anykeypressed(void)
{
    return kbhit();
}

#endif /* BGI_WAT_H */
