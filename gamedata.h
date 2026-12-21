/**
 * @file gamedata.h
 * @brief Contains the global variables that keep the game state, some resources
 * such as intro, large digits for the current level indication. Also has some
 * functions that are not the part of the game engine core but are closely
 * related to these data.
 */
#ifndef GAMEDATA_H
#define GAMEDATA_H

/* Game field size */
#define BOARD_COLS 13
#define BOARD_ROWS 21

typedef struct {
    int fill_color;
    int border_color;
} ball_color_t;

typedef struct {
    int ega_colors;
    int show_next;
} game_options_t;

extern unsigned int score;
extern int board[BOARD_COLS][BOARD_ROWS];
extern ball_color_t ball_palette[8];
extern int trio_colors[3];
extern int trio_colors_next[3];
extern int current_level;
extern unsigned int score;
extern unsigned int balls_removed;

void generate_next_trio(void);
void set_game_options(const game_options_t *opts);
void enable_next(int enabled);
int is_next_enabled(void);
void draw_level_number(void);
void check_highscore(void);
void show_title_screen(void);
void save_highscores(void);
void load_highscores(void);

#endif
