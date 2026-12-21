/**
 * @file engine.c
 * @brief Color Balls I Remastered game engine core.
 */
#include "gamedata.h"
#include "render.h"
#include "bgi_scale.h"
#include "osintf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <conio.h>
#include <time.h>

/**
 * @brie Used for the left/right/bottom borders of the game board
 */
#define BORDER_VAL 0x0100
#define FALL_Y_SHIFT 4
#define FALL_DELAY_MKS 12000
#define ROLL_DELAY_MKS 20000

/**
 * @brief Moving directions for the falling balls trio
 * for the `can_move` function.
 */
typedef enum {
    DIR_LEFT,  ///< Move to the left
    DIR_RIGHT, ///< Move to the right
    DIR_DOWN,  ///< Move to the bottom
    DIR_ROLL_LEFT, ///< Rolling down to the left
    DIR_ROLL_RIGHT ///< Rolling down to the right
} move_direct_t;

/**
 * @brief ASCII codes for some keys.
 */
enum {
    CB_KEY_ESC    = 0x1B,
    CB_KEY_SPACE  = 0x20,
    CB_KEY_PLUS   = 0x2B,
    CB_KEY_TAB    = 0x09,
    CB_KEY_ENTER  = 0x0D
};

/**
 * @brief Game actions.
 */
typedef enum {
    CB_ACTION_NONE,
    CB_ACTION_EXIT,
    CB_ACTION_DROP,
    CB_ACTION_INCLEVEL,
    CB_ACTION_LEFT,
    CB_ACTION_ROTATE,
    CB_ACTION_RIGHT,
    CB_ACTION_TICK,
    CB_ACTION_NEXT,
    CB_ACTION_PAUSE
} cb_action_t;

/**
 * @brief Initialize the left/right/bottom barriers of the game board
 */
void init_board(void)
{
    // Cleanup the game board
    for (int c = 0; c < BOARD_COLS; c++) {
        for (int r = 0; r < BOARD_ROWS; r++) {
            board[c][r] = 0;
        }
    }
    // The bottom
    for (int c = 0; c < BOARD_COLS; c++) {
        board[c][0] = BORDER_VAL;
        board[c][1] = BORDER_VAL;
    }
    // Left and right walls
    for (int r = 2; r < BOARD_ROWS; r++) {
        board[0][r]  = BORDER_VAL;
        board[1][r]  = BORDER_VAL;
        board[2][r]  = (r % 2 == 0) ? BORDER_VAL : 0;
        board[10][r] = BORDER_VAL;
        board[11][r] = BORDER_VAL;
        board[12][r] = BORDER_VAL;
    }
}

/**
 * @brief Checks if the ball can move in the given direction by means of
 * collision and rolling prediction.
 * @param dir  Direction of the movement.
 * @param col  Column (logical coordinate).
 * @param y    Screen coordinate
 * @return 0/1 - the movement is blocked/the movement is possible.
 */
int can_move(move_direct_t dir, int col, int y)
{
    switch (dir) {
        case DIR_LEFT:
            col--;
            break;
        case DIR_RIGHT:
            col++;
            break;
        case DIR_DOWN:
            y += 4;
            break;
        case DIR_ROLL_LEFT:
            y += 4;
            col--;
            break;
        case DIR_ROLL_RIGHT:
            y += 4;
            col++;
            break;
        default:
            break;
    }

    const int parity = col % 2;
    const int grid_x = (col / 2) + 2;
    // The first pass
    for (int i = 0; i < 10; i++) {
        const int level_idx = i * 2 + 1 - parity;
        const int x1 = grid_x + parity - 1;
        const int x2 = grid_x + parity;

        bool occupied = false;
        if (x1 >= 0 && x1 < BOARD_COLS && level_idx >= 0 && level_idx < BOARD_ROWS) {
            if (board[x1][level_idx] > 0) occupied = true;
        }
        if (x2 >= 0 && x2 < BOARD_COLS && level_idx >= 0 && level_idx < BOARD_ROWS) {
            if (board[x2][level_idx] > 0) occupied = true;
        }

        if (occupied) {
            int cell_y = 300 - ((i * 2 - 1 - parity) << 4);
            if (y > cell_y - 16 && y < cell_y + 16) {
                return 0;
            }
        }
    }
    // The second pass
    for (int i = 0; i < 10; i++) {
        const int level_idx = i * 2 + parity;
        if (grid_x >= 0 && grid_x < BOARD_COLS && level_idx >= 0 && level_idx < BOARD_ROWS) {
            if (board[grid_x][level_idx] > 0) {
                const int cell_y = 300 - ((i * 2 + parity - 2) << 4);
                if (y > cell_y - 20 && y < cell_y + 20) {
                    return 0;
                }
            }
        }
    }

    return 1;
}

/**
 * @brief Used to check if the ball triple can be moved to the left
 * or to the right when left/right arrows are pressed.
 */
static inline int can_move_trio(move_direct_t dir, int col, int y)
{
    return (can_move(dir, col, y) +
            can_move(dir, col, y - 20) +
            can_move(dir, col, y - 40) == 3);
}

/**
 * @brief Apply gravity to just one ball, only falling and rolling are
 * simulated, no removal of balls or cascade fallings of other balls are
 * implemented here.
 * @param col        The x logical (grid) coordinate.
 * @param y          The y screen (physical) coordinate.
 * @param color_idx  The ball color index.
 * @return 0 - the ball has not moved, 1 - the ball has moved.
 */
int drop_and_roll(int col, int y, int color_idx)
{
    int moved = 0;
    int falling = 1;

    while (falling) {
        // 1. Check if the vertical free fall is possible
        if (can_move(DIR_DOWN, col, y)) {
            cb_delay_us(ROLL_DELAY_MKS);
            erase_ball(200 + col * 13, y);
            y += 4;
            draw_ball(200 + col * 13, y,
                ball_palette[color_idx].fill_color,
                ball_palette[color_idx].border_color
            );
            moved = 1;
            continue;
        }
        // 2. The obstacle is below the ball: try to roll it down
        // to the left or to the right
        int can_left  = can_move(DIR_ROLL_LEFT, col, y);
        const int can_right = can_move(DIR_ROLL_RIGHT, col, y);
        int sum = can_left + can_right;

        if (sum == 0) {
            const int grid_x = (col / 2) + 2;
            const int grid_y = ((300 - y + 8) / 16) + 2;
            if (grid_x >= 2 && grid_x < 10 && grid_y >= 2 && grid_y < 20) {
                board[grid_x][grid_y] = color_idx;
            }
            falling = 0;
        } else {
            // If we can roll down to the both directions then the direction
            // will be selected randomly
            if (sum == 2) {
                can_left = cb_rand() % 2;
            }

            cb_delay_us(ROLL_DELAY_MKS);
            erase_ball(200 + col * 13, y);
            y += 4;
            if (can_left == 1) {
                col--; // Rolling down to the left
            } else {
                col++; // Rolling down to the right
            }
            draw_ball(200 + col * 13, y,
                ball_palette[color_idx].fill_color,
                ball_palette[color_idx].border_color
            );
            moved = 1;
        }
    }

    return moved;
}

/**
 * @brief The balls triples finished free falling: add it to the board
 * and apply the gravity (rolling and falling) to the added balls from the
 * bottom to the top.
 */
void lock_trio(int col, int y, int rot_phase)
{
    for (int i = 0; i < 3; i++) {
        const int ball_y = y - i * 20;
        const int idx = (rot_phase + i) % 3;
        drop_and_roll(col, ball_y, trio_colors[idx]);
    }
}

/**
 * @brief Updates the game level after changing the score, the threshold
 * formula is `level^2 * 1000 + 500`.
 */
static void update_level(void)
{
    if (current_level < 10) {
        const unsigned int threshold = (unsigned int)current_level * current_level * 1000 + 500;
        if (score > threshold) {
            current_level++;
            draw_level_number();
        }
    }
}

/**
 * @brief Finds lines and triangle made of 3+ balls that have same colors
 * and removes it. Even if just one ball was removed - then we need to
 * reapply gravity/rolling simulation subroutines.
 * @return 0 - no balls were removed, 1 - at least one ball was removed.
 */
static int find_matches(void)
{
    // Phase 1: detection and labelling of five different patters
    for (int gy = 2; gy < 20; gy++) {
        const int parity = gy % 2;
        for (int gx = 2; gx < 10; gx++) {
            const int val = board[gx][gy];
            const int color = abs(val);

            if (val < 200 && color != 0) {
                // 1. Horizontal line (0 deg)
                if (abs(board[gx + 1][gy]) == color &&
                    abs(board[gx - 1][gy]) == color) {
                    board[gx - 1][gy] = -color;
                    board[gx][gy]     = -color;
                    board[gx + 1][gy] = -color;
                }

                // 2. Triangle ^ (3 balls in contact)
                if (abs(board[gx + parity][gy + 1]) == color &&
                    abs(board[gx + 1][gy]) == color) {
                    board[gx + parity][gy + 1] = -color;
                    board[gx][gy]              = -color;
                    board[gx + 1][gy]          = -color;
                }

                // 3. Triangle V (3 balls in contact)
                if (abs(board[gx + parity][gy - 1]) == color &&
                    abs(board[gx + 1][gy]) == color) {
                    board[gx + parity][gy - 1] = -color;
                    board[gx][gy]              = -color;
                    board[gx + 1][gy]          = -color;
                }

                // 4. Diagonal that goes up-right (+60 deg)
                if (abs(board[gx + 1][gy + 2]) == color &&
                    abs(board[gx + parity][gy + 1]) == color) {
                    board[gx + parity][gy + 1] = -color;
                    board[gx][gy]              = -color;
                    board[gx + 1][gy + 2]      = -color;
                }

                // 5. Diagonal that goes down-right(-60 deg)
                if (abs(board[gx + 1][gy - 2]) == color &&
                    abs(board[gx + parity][gy - 1]) == color) {
                    board[gx + parity][gy - 1] = -color;
                    board[gx][gy]              = -color;
                    board[gx + 1][gy - 2]      = -color;
                }
            }
        }
    }
    // Phase 2: remove labelled (-200 < cell < 0) balls, update the score
    // and the current level
    int any_removed = 0;
    for (int r = 2; r < 20; r++) {
        const int parity = r % 2;
        for (int c = 2; c < 10; c++) {
            if (board[c][r] > -200 && board[c][r] < 0) {
                const int px_x = 200 + ((c - 2) * 2 + parity) * 13;
                const int px_y = 300 - ((r - 2) << 4);
                erase_ball(px_x, px_y);
                board[c][r] = 0;
                score += current_level * 3;
                balls_removed++;
                any_removed = 1;
                update_level();
            }
        }
    }
    return any_removed;
}

/**
 * @brief Simulate gravity, i.e. upper balls falling/rolling down). Can be called
 * either after removal of balls that have the same colors or after the previous
 * call of settle_board (multiple calls may be needed to launch the rolling chain
 * reaction)
 * @return 0 - no ball was moved, 1 - at least one ball was moved.
 */
static int settle_board(void)
{
    int any_settled = 0;
    for (int c = 2; c < 20; c++) {
        for (int pass = 0; pass < 2; pass++) {
            const int parity = c % 2;
            for (int r = 2; r < 10; r++) {
                const int color_idx = board[r][c];
                if (color_idx > 0 && color_idx < 200) {
                    // Temporary free the cell and run falling or rolling
                    board[r][c] = 0;
                    const int px_col = (r - 2) * 2 + parity;
                    const int px_y   = 300 - ((c - 2) << 4);
                    if (drop_and_roll(px_col, px_y, color_idx)) {
                        any_settled = 1;
                    }
                }
            }
        }
    }
    return any_settled;
}

/**
 * @brief Obtain the game action using the keyboard scan loop. The loop
 * duration is limited by a built-in timer.
 */
cb_action_t get_action(void)
{
    unsigned long drop_timer = 0;
    while (1) {
        if (cb_anykeypressed()) {
            int ch = cb_readkey();
            if (ch == 0 || ch == 0xE0) { /* Read scan code */
                ch = cb_readkey() << 8;
            }
            switch (ch) {
                case CB_KEY_TAB:
                case 'N':
                case 'n':
                    return CB_ACTION_NEXT;
                case CB_KEY_ENTER:
                    return CB_ACTION_PAUSE;
                case CB_KEY_ESC:
                    return CB_ACTION_EXIT;
                case '+':
                    return CB_ACTION_INCLEVEL;
                case 0x4B00: /* Left arrow */
                case '4':
                    return CB_ACTION_LEFT;
                case 0x4D00: /* Right arrow */
                case '6':
                    return CB_ACTION_RIGHT;
                case 0x4800: /* Up arrow */
                case '5':
                    return CB_ACTION_ROTATE;
                case 0x5000: /* Down arrow: drop the figure */
                case ' ':
                    return CB_ACTION_DROP;
            }
        }
        cb_delay_us(FALL_DELAY_MKS);
        drop_timer++;
        if (drop_timer >= (50UL / current_level)) {
            return CB_ACTION_TICK;
            break;
        }
    }
    return CB_ACTION_TICK;
}

/**
 * @brief Obtain game options by processing the command line arguments.
 */
static int fill_game_options(game_options_t *opts, int ac, char *av[])
{
    const char help[] =
        "Color Balls Remastered: a remake of classic cballs.exe DOS game\n"
        "  The original cballs.exe was released by I. Karpukhin / The Elite Crew\n"
        "  The remastering for Win32/DOS32 was made by Alexey L. Voskov\n"
        "Usage: cballs [arguments]\n"
        "  --vga      Use VGA palette friendly to color blindness (default)\n"
        "  --ega      Use EGA palette just as in the original cballs.exe\n"
        "  --next=on  Enable the next figure preview (default)\n"
        "  --next=off Disable the next figure preview\n"
        "  --help     Show this help\n\n";
    int video_mode_set = 0, next_mode_set = 0;
    opts->ega_colors = 0;
    opts->show_next = 1;
    for (int i = 1; i < ac; i++) {
        if (!strcmp(av[i], "--vga")) {
            opts->ega_colors = 0;
            if (video_mode_set) {
                fprintf(stderr, "Conflicting video modes keys\n");
                return 0;
            } else {
                video_mode_set = 1;
            }
        } else if (!strcmp(av[i], "--ega")) {
            opts->ega_colors = 1;
            if (video_mode_set) {
                fprintf(stderr, "Conflicting video modes keys\n");
                return 0;
            } else {
                video_mode_set = 1;
            }
        } else if (!strcmp(av[i], "--next=on")) {
            opts->show_next = 1;
            if (next_mode_set) {
                fprintf(stderr, "Conflicting next on/off keys\n");
                return 0;
            } else {
                next_mode_set = 1;
            }
        } else if (!strcmp(av[i], "--next=off")) {
            opts->show_next = 0;
            if (next_mode_set) {
                fprintf(stderr, "Conflicting next on/off keys\n");
                return 0;
            } else {
                next_mode_set = 1;
            }
        } else if (!strcmp(av[i], "--help")) {
            printf(help);
            return 0;
        } else {
            fprintf(stderr, "Unknown argument %s", av[i]);
            return 0;
        }
    }
    return 1;
}

static void pause_game(void)
{
    while (cb_anykeypressed()) {
        cb_readkey();
    }
    cb_readkey();
}

/**
 * @brief Request the level ('0'..'9' that correspond to the 1-10 current_level
 * values) from keyboard. If ESC is pressed then -1 is returned.
 */
static int select_level(void)
{
    const int key = cb_readkey();
    if (key == CB_KEY_ESC) {
        return -1;
    } else if (key >= '0' && key < '9') {
        return (key - '0') + 1; // '0' -> 1, 9 -> 10
    } else {
        return 1;
    }
}


static int game_cycle_body(void)
{
    int col = 8; // An initial trio x coordinate: the board center
    int y = 60;  // An initial trio y coordinate
    int rot_phase = 0; // The current colors rotation phase inside the trio
    // Create a new trio of balls
    generate_next_trio();
    draw_trio(col, y, rot_phase);
    // Check if the triple can fall; if it cannot: it is already blocked
    // and Game Over is activated.
    if (!can_move(DIR_DOWN, col, y)) {
        check_highscore();
        return 0; // Exit to the main menu
    }
    // TODO: possible optimization, use getimage for triple animation
    // getimage(col*13 + 188, y - 49, col*13 + 212, y + 9, buf1)
    // Balls triple controlled falling cycle
    while (1) {
        // Falling Animation 
        erase_trio(col, y - FALL_Y_SHIFT);
        draw_trio(col, y, rot_phase);
        // Obtain and process the action: either some key pressed or the timer that
        // controls the falling was incremented
        const cb_action_t action = get_action();
        switch (action) {
            case CB_ACTION_PAUSE:
                pause_game();
                break;

            case CB_ACTION_INCLEVEL: // Increase the level if '+' is pressed
                if (current_level < 10) {
                    current_level++;
                    draw_level_number();
                }
                break;

            case CB_ACTION_NEXT: // Enable/disable next preview
                enable_next(!is_next_enabled());
                break;

            case CB_ACTION_EXIT: // Finish the game by ESC pressing
                check_highscore();
                return 0; // Exit to the main main
                break;

            case CB_ACTION_LEFT: // Move the trio left if possible
                if (can_move_trio(DIR_LEFT, col, y)) {
                    erase_trio(col, y);
                    col--;
                }
                break;

            case CB_ACTION_ROTATE: // Swap the balls inside the trio
                rot_phase = (rot_phase == 2) ? 0 : (rot_phase + 1);
                draw_trio(col, y, rot_phase); // Note: balls order is changed!
                //need_redraw = 0;
                break;

            case CB_ACTION_RIGHT: // Move the trio right if possible
                if (can_move_trio(DIR_RIGHT, col, y)) {
                    erase_trio(col, y);
                    col++;
                }
                break;

            case CB_ACTION_DROP: // Drop the trio to the bottom instantly
                {
                    int steps = 0;
                    while (can_move(DIR_DOWN, col, y + steps * FALL_Y_SHIFT)) {
                        steps++;
                    }
                    erase_trio(col, y);
                    y += steps * FALL_Y_SHIFT;
                    score += steps / FALL_Y_SHIFT; // Bonus for a fast drop
                    draw_trio(col, y, rot_phase);
                    // Fall to the CB_ACTION_TICK to add the triple to the
                    // existing balls, run balls cleanup, collisions etc.
                }
                /* fallthrough */
            case CB_ACTION_TICK: // Step down by timer or fixing the triple
                if (can_move(DIR_DOWN, col, y)) {
                    erase_trio(col, y);
                    y += FALL_Y_SHIFT;
                } else {
                    // Triple have touched the bottom or other balls
                    draw_trio(col, y, rot_phase);
                    lock_trio(col, y, rot_phase);
                    // Chain reaction: removing lines and balls falling
                    while (find_matches()) {
                        if (!settle_board()) {
                            break;
                        }
                    }
                    // Update Score and Balls counters on the screen
                    draw_updated_score();
                    // Clean the keyboard buffer
                    while (cb_anykeypressed()) {
                        cb_readkey();
                    }
                    return 1; // Go to the spawn of the next triple
                }
                break;

            case CB_ACTION_NONE:
                break;
        }
    }
    return 1; // Continue the game cycle
}

/**
 * @brief Program entry point
 */
int main(int argc, char *argv[])
{
    game_options_t opts;
    if (!fill_game_options(&opts, argc, argv)) {
        return 1;
    }
    cb_srand(time(NULL));
    load_highscores();
    graph_driver_t gdriver = cb_initgraph();
    if (gdriver.exitcode < 0) {
        fprintf(stderr, "At least VGA is required for this program\n");
        return 1;
    }
    set_game_options(&opts); // Works only in graphic mode
    // An external cycle: title screen -> game -> title screen
    while (1) {
        init_board();
        show_title_screen();
        if ((current_level = select_level()) < 0) {
            break;  // ESC was pressed
        }
        draw_game_hud();
        draw_level_number();
        while (game_cycle_body()) {}
    }
    // Finish the work
    cb_closegraph(&gdriver);
    save_highscores();
    return 0;
}
