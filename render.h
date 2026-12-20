#ifndef RENDER_H
#define RENDER_H

void draw_ball(int x, int y, int color, int border_color);
void erase_ball(int x, int y);
void draw_trio_ext(const int *colors, int x, int y, int rot_phase);
void draw_trio(int col, int y, int rot_phase);
void erase_trio(int col, int y);
void draw_game_hud(void);
void draw_updated_score(void);

#endif
