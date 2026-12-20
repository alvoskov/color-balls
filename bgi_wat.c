#include "bgi_wat.h"
#include <stddef.h>
#include <stdlib.h>
#include <math.h>
#include <conio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static int bgi_fg_color   = WHITE;
static int bgi_bk_color   = BLACK;
static int bgi_fill_color = WHITE;
static int bgi_fill_style = SOLID_FILL;
static int cb_line_thickness = NORM_WIDTH;
static int is_rgb_mode = 0;

/**
 * @brief Adds the given RGB color to the palette and returns
 * it index.
 */
short alloc_rgb(int r, int g, int b)
{
    static short cur_palette_pos = 16;
    const short index = cur_palette_pos;
    const long rgb_63 =
        ((((long) b & 0xFF) >> 2) << 16) |
        ((((long) g & 0xFF) >> 2) << 8) |
         (((long) r & 0xFF) >> 2);
    _remappalette(index, rgb_63);
    if (++cur_palette_pos >= 256) {
        cur_palette_pos = 16;
    }
    return index;
}


int cb_is_rgb_mode(void)
{
    return is_rgb_mode;
}


// Filling masks for the _setfillmask that have 8x8 sizes
static unsigned char fill_masks[12][8] = {
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, // EMPTY_FILL
    {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}, // SOLID_FILL
    {0xFF, 0xFF, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00}, // LINE_FILL
    {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80}, // LTSLASH_FILL
    {0xE0, 0xC1, 0x83, 0x07, 0x0E, 0x1C, 0x38, 0x70}, // SLASH_FILL
    {0xF0, 0x78, 0x3C, 0x1E, 0x0F, 0x87, 0xC3, 0xE1}, // BKSLASH_FILL
    {0xA5, 0xD2, 0x69, 0xB4, 0x5A, 0x2D, 0x96, 0x4B}, // LTBKSLASH_FILL
    {0xFF, 0x88, 0x88, 0x88, 0xFF, 0x88, 0x88, 0x88}, // HATCH_FILL
    {0x81, 0x42, 0x24, 0x18, 0x18, 0x24, 0x42, 0x81}, // XHATCH_FILL 
    {0xCC, 0x33, 0xCC, 0x33, 0xCC, 0x33, 0xCC, 0x33}, // INTERLEAVE_FILL
    {0x80, 0x00, 0x08, 0x00, 0x80, 0x00, 0x08, 0x00}, // WIDE_DOT_FILL
    {0x88, 0x00, 0x22, 0x00, 0x88, 0x00, 0x22, 0x00}  // CLOSE_DOT_FILL
};


graph_driver_t cb_initgraph(void)
{
    graph_driver_t drv = {.gdriver = VGA, .gmode = VGAHI, .exitcode = 0};
    if (_setvideomode(_VRES256COLOR)) {
        // 640x480x256 video mode (SVGA)
        is_rgb_mode = 1;
    } else if (_setvideomode(_VRES16COLOR)) {
        // 640x480x16 video mode (VGA)
        is_rgb_mode = 0;
    } else {
        drv.exitcode = -1;
        return drv;
    }

    // Initialize fonts for _outgtext / _getgtextextent.
    // It will use WATCOM *.fom files from the current or FONTS directory
    // Otherwise _registerfonts will return < 0 (but fallbacks are implemented)
    _registerfonts("*.fon");
    _setfont("t'helv'h14w8b");

    bgi_fg_color   = WHITE;
    bgi_bk_color   = BLACK;
    bgi_fill_color = WHITE;
    bgi_fill_style = SOLID_FILL;

    _setcolor(bgi_fg_color);
    _setbkcolor(bgi_bk_color);
    _clearscreen(_GCLEARSCREEN);

    return drv;
}

void cb_closegraph(graph_driver_t *drv)
{
    (void)drv;
    _unregisterfonts();
    _setvideomode(_DEFAULTMODE);
}

void setcolor(int color)
{
    bgi_fg_color = color & 0xFF;
    _setcolor(bgi_fg_color);
}

void setbkcolor(int color)
{
    bgi_bk_color = color & 0xFF;
    _setbkcolor(bgi_bk_color);
}

void setfillstyle(int pattern, int color)
{
    bgi_fill_style = pattern;
    bgi_fill_color = color & 0xFF;

    if (pattern >= EMPTY_FILL && pattern <= CLOSE_DOT_FILL) {
        _setfillmask(fill_masks[pattern]);
    } else {
        _setfillmask(NULL);
    }
}

void cleardevice(void)
{
    _clearscreen(_GCLEARSCREEN);
}


void line(int x1, int y1, int x2, int y2)
{
    if (cb_line_thickness == NORM_WIDTH) {
        // NORM_WIDTH: normal line width, 1 pixel
        _setcolor(bgi_fg_color);
        _moveto(x1, y1);
        _lineto(x2, y2);
        return;
    }
    // THICK_WIDTH: the line width is 3 pixels
    const int dx = abs(x2 - x1);
    const int dy = abs(y2 - y1);
    if (dx < dy) { // |dx| < |dy|: closer to vertical line
        // x coordinates are duplicated as (x - 1, x, x + 1)
        for (int off = -1; off <= 1; off++) {
            _moveto(x1 + off, y1);
            _lineto(x2 + off, y2);
        }
    } else { // |dx| >= |dy|: closer to horizontal line
        // y coordinates are duplicated as (y - 1, y, y + 1)
        for (int off = -1; off <= 1; off++) {
            _moveto(x1, y1 + off);
            _lineto(x2, y2 + off);
        }
    }
}


void rectangle(int left, int top, int right, int bottom)
{
    _setcolor(bgi_fg_color);
    _rectangle(_GBORDER, left, top, right, bottom);
}

void bar(int left, int top, int right, int bottom)
{
    const int draw_color = (bgi_fill_style == EMPTY_FILL) ? bgi_bk_color : bgi_fill_color;
    _setcolor(draw_color);
    _rectangle(_GFILLINTERIOR, left, top, right, bottom);
    _setcolor(bgi_fg_color);
}


void ellipse(int x, int y, int stangle, int endangle, int xradius, int yradius)
{
    const int x1 = x - xradius;
    const int y1 = y - yradius;
    const int x2 = x + xradius;
    const int y2 = y + yradius;

    _setcolor(bgi_fg_color);

    // Degenerate case
    if (xradius <= 0 || yradius <= 0) {
        _setpixel(x, y);
        return;
    }

    // Full ellipse
    if (stangle == 0 && endangle == 360) {
        _ellipse(_GBORDER, x1, y1, x2, y2);
        return;
    }
    // Normalize angles to the [0, 360) range */
    int sa = stangle % 360;
    int ea = endangle % 360;
    if (sa < 0) sa += 360;
    if (ea < 0) ea += 360;

    // Also full ellipse: it is equal to the 0--360 range
    if (sa == ea && stangle != endangle) {
        _ellipse(_GBORDER, x1, y1, x2, y2);
        return;
    }

    // (x3,y3) and (x4,x4) are directions of rays that limit the arc.
    // So we need a large radius (at least 1000 pixels) to minimize rounding
    // error.
    double scale = (xradius > yradius ? xradius : yradius);
    if (scale < 1000.0) scale = 1000.0;

    const double rad_start = sa * (M_PI / 180.0);
    const double rad_end   = ea * (M_PI / 180.0);

    const int x3 = x + (int)floor(cos(rad_start) * scale + 0.5);
    const int y3 = y - (int)floor(sin(rad_start) * scale + 0.5);
    const int x4 = x + (int)floor(cos(rad_end)   * scale + 0.5);
    const int y4 = y - (int)floor(sin(rad_end)   * scale + 0.5);

    _arc(x1, y1, x2, y2, x3, y3, x4, y4);
}


void fillellipse(int x, int y, int xradius, int yradius)
{
    int fill_c = (bgi_fill_style == EMPTY_FILL) ? bgi_bk_color : bgi_fill_color;

    _setcolor(fill_c);
    _ellipse(_GFILLINTERIOR, x - xradius, y - yradius, x + xradius, y + yradius);

    _setcolor(bgi_fg_color);
    _ellipse(_GBORDER, x - xradius, y - yradius, x + xradius, y + yradius);
}

void outtextxy(int x, int y, const char *textstring)
{
    if (!textstring) return;

    _setcolor(bgi_fg_color);
    _moveto(x, y);

    if (_getgtextextent((char *) textstring) >= 0) {
        _outgtext((char *) textstring);
    } else {
        // If .fon fonts are not loaded and _getgtextextent returned -1
        // Then use the _outtext function with the 8x8 grid
        int row = (y / 8) + 1;
        int col = (x / 8) + 1;
        if (row < 1) row = 1;
        if (row > 60) row = 60;
        if (col < 1) col = 1;
        if (col > 80) col = 80;
        _settextposition((short)row, (short)col);
        _outtext((char *) textstring);
    }
}

int textwidth(const char *textstring)
{
    int w;
    if (!textstring) return 0;

    w = _getgtextextent((char *) textstring);
    if (w >= 0) {
        return w;
    }

    // Fallback: standard VGA font with 8x8 pixels size
    int len = 0;
    while (textstring[len] != '\0') len++;
    return len * 8;
}

int textheight(const char *textstring)
{
    struct _fontinfo fi;
    (void)textstring;

    if (_getfontinfo(&fi) == 0) {
        return fi.pixheight;
    }
    return 8;
}


void setlinestyle(int linestyle, unsigned upattern, int thickness)
{
    unsigned short mask = 0xFFFF;

    switch (linestyle) {
        case SOLID_LINE:   mask = 0xFFFF; break;
        case DOTTED_LINE:  mask = 0xCCCC; break;
        case CENTER_LINE:  mask = 0xF878; break;
        case DASHED_LINE:  mask = 0xF0F0; break;
        case USERBIT_LINE: mask = (unsigned short)upattern; break;
        default:           mask = 0xFFFF; break;
    }

    _setlinestyle(mask);
    cb_line_thickness = (thickness == THICK_WIDTH) ? THICK_WIDTH : NORM_WIDTH;
}
