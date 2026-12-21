#include "render.h"
#include "gamedata.h"
#include "bgi_scale.h"
#include "osintf.h"
#include <stdio.h>
#include <stdlib.h>


void draw_ball(int x, int y, int color, int border_color)
{
    const int sy = SCALE_Y(y);
    // 1. The main filling: (12x12, because 9 * 48 / 35 = 12.34)
    setcolor(border_color);
    setfillstyle(SOLID_FILL, color);
    fillellipse(x, sy, 12, 12);
    // 2. Decorative ball seams (equator and meridian arcs) 
    setcolor(border_color);
    ellipse(x, sy, 180, 0, 12, 4);   // Horizontal arc: (3 * 48 / 35 = 4.1)
    ellipse(x, sy, 279, 90, 3, 12);  // Vertical arc: (9 * 48 / 35 = 12.3)
    //ellipse(x, sy,  90, 261,  3, 12); // Mirrored vectical arc
}


void erase_ball(int x, int y)
{
    const int sy = SCALE_Y(y);
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(x, sy, 12, 12);
}

/**
 * @brief Draw the balls trio: either the falling one or for the
 * "NEXT" preview.
 * @param colors  Pointer to the array of colors.
 * @param x       Screen x absolute coordinate.
 * @param y       Screen y absolute coordinate.
 * @param rot     Rotation phase (0, 1 or 2).
 */
void draw_trio_ext(const int *colors, int x, int y, int rot_phase)
{
    int idx = rot_phase;
    for (int i = 0; i < 3; i++) {
        const int px_x = x;
        const int px_y = y - i * 20;
        const int color_idx = colors[idx];
        draw_ball(px_x, px_y,
            ball_palette[color_idx].fill_color,
            ball_palette[color_idx].border_color
        );
        idx = (idx == 2) ? 0 : (idx + 1);
    }
}

/**
 * @brief Draw the falling balls trio.
 */
void draw_trio(int col, int y, int rot_phase)
{
    draw_trio_ext(trio_colors, 200 + col * 13, y, rot_phase);
}

/**
 * @brief Erase the falling balls trio.
 */
void erase_trio(int col, int y)
{
    for (int i = 0; i < 3; i++) {
        int px_x = 200 + col * 13;
        int px_y = y - i * 20;
        erase_ball(px_x, px_y);
    }
}

/**
 * @brief Draw the game screen elements such as game board walls, game
 * controls help, statitics/score etc.
 */
void draw_game_hud(void)
{
    char buf[32];
    // Clean up the screen
    setfillstyle(SOLID_FILL, BLACK);
    bar(4, 4, SCREEN_WIDTH-5, SCREEN_HEIGHT-5);
    // Draw the game board boundaries consisting of the gray balls
    for (int r = 0; r < 20; r++) {
        const int parity = r % 2;
        for (int c = 0; c < 13 - parity; c++) {
            if (board[c][r] != 0) {
                const int px_x = 200 + (c - 2) * 26 + parity * 13;
                const int px_y = 300 - ((r - 2) << 4);
                draw_ball(px_x, px_y, DARKGRAY, LIGHTGRAY);
                cb_delay(5);
            }
        }
    }
    // Show the right panel with the game controls help
    int panel_y = 200;
    setcolor(CYAN);
    cb_rectangle(490, 200, 613, 314);
    cb_rectangle(487, 198, 616, 316);

    cb_outtextxy(500, panel_y + 10,  "Color Balls'");
    cb_outtextxy(500, panel_y + 20,  "    Keys    ");
    cb_outtextxy(500, panel_y + 40,  "<4>      LEFT");
    cb_outtextxy(500, panel_y + 50,  "<5>    Rotate");
    cb_outtextxy(500, panel_y + 60,  "       COLORS");
    cb_outtextxy(500, panel_y + 70,  "<6>     RIGHT");
    cb_outtextxy(500, panel_y + 80,  "<Space>  Drop");
    cb_outtextxy(500, panel_y + 90,  "<+>     Level");
    cb_outtextxy(500, panel_y + 100, "<Esc>    Quit");
    // Show the left panel with statistics: Score è Balls
    score = 0;
    balls_removed = 0;

    cb_rectangle(20, 20, 115, 60);
    cb_rectangle(23, 22, 112, 58);
    cb_outtextxy(48, 30, "Score");
    sprintf(buf, "%5u", score);
    cb_outtextxy(48, 45, buf);

    cb_rectangle(20, 70, 115, 110);
    cb_rectangle(23, 72, 112, 108);
    cb_outtextxy(48, 80, "Balls");
    sprintf(buf, "%5u", balls_removed);
    cb_outtextxy(48, 95, buf);
}

void draw_updated_score(void)
{
    char buf[8];
    setfillstyle(SOLID_FILL, BLACK);
    cb_bar(48, 45, 110, 55);
    sprintf(buf, "%5u", score);
    setcolor(CYAN);
    cb_outtextxy(48, 45, buf);
    cb_bar(48, 95, 110, 105);
    sprintf(buf, "%5u", balls_removed);
    setcolor(CYAN);
    cb_outtextxy(48, 95, buf);
}
