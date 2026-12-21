#include "gamedata.h"
#include "render.h"
#include "bgi_scale.h"
#include "osintf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned int score;
int board[BOARD_COLS][BOARD_ROWS];
ball_color_t ball_palette[8];
int trio_is_empty = 1;
int trio_colors[3];
int trio_colors_next[3];
int current_level = 1;
unsigned int score = 0;
unsigned int balls_removed = 0;
static game_options_t game_options = {0, 1};

unsigned int top_scores[5];
char top_names[5][10];

/**
 * @brief Keeps the 0..9 digits 6x4 images made of balls
 */
const int level_patterns[10][6][4] = {
    { // 0: current_level == 1, Skill Level '0'
        { 0, 1, 1, 0 },
        { 1, 0, 0, 1 },
        { 1, 0, 0, 1 },
        { 1, 0, 0, 1 },
        { 1, 0, 0, 1 },
        { 0, 1, 1, 0 }
    },
    { // 1: current_level == 2, Skill Level '1'
        { 0, 1, 1, 0 },
        { 0, 0, 1, 0 },
        { 0, 0, 1, 0 },
        { 0, 0, 1, 0 },
        { 0, 0, 1, 0 },
        { 0, 1, 1, 1 }
    },
    { // 2: current_level == 3, Skill Level '2'
        { 0, 1, 1, 0 },
        { 1, 0, 0, 1 },
        { 0, 0, 0, 1 },
        { 0, 0, 1, 0 },
        { 0, 1, 0, 0 },
        { 1, 1, 1, 1 }
    },
    { // 3: current_level = 4, Skill Level '3'
        { 1, 1, 1, 1 },
        { 0, 0, 1, 0 },
        { 0, 1, 1, 0 },
        { 0, 0, 0, 1 },
        { 1, 0, 0, 1 },
        { 0, 1, 1, 0 }
    },
    { // 4: current_level == 5, Skill Level '4'
        { 1, 0, 0, 1 },
        { 1, 0, 0, 1 },
        { 1, 0, 0, 1 },
        { 1, 1, 1, 1 },
        { 0, 0, 0, 1 },
        { 0, 0, 0, 1 }
    },
    { // 5: current_level == 6, Skill Level '5'
        { 1, 1, 1, 1 },
        { 1, 0, 0, 0 },
        { 1, 1, 1, 0 },
        { 0, 0, 0, 1 },
        { 1, 0, 0, 1 },
        { 0, 1, 1, 0 }
    },
    { // 6: current_level == 7, Skill Level '6'
        { 0, 1, 1, 0 },
        { 1, 0, 0, 0 },
        { 1, 1, 1, 0 },
        { 1, 0, 0, 1 },
        { 1, 0, 0, 1 },
        { 0, 1, 1, 0 }
    },
    { // 7: current_level == 8, Skill Level '7'
        { 1, 1, 1, 1 },
        { 0, 0, 0, 1 },
        { 0, 0, 1, 0 },
        { 0, 1, 0, 0 },
        { 1, 0, 0, 0 },
        { 1, 0, 0, 0 }
    },
    { // 8: current_level == 9, Skill Level '8'
        { 0, 1, 1, 0 },
        { 1, 0, 0, 1 },
        { 0, 1, 1, 0 },
        { 1, 0, 0, 1 },
        { 1, 0, 0, 1 },
        { 0, 1, 1, 0 }
    },
    { // 9: current_level == 10, Skill Level '9'
        { 0, 1, 1, 0 },
        { 1, 0, 0, 1 },
        { 1, 0, 0, 1 },
        { 0, 1, 1, 1 },
        { 0, 0, 0, 1 },
        { 0, 1, 1, 0 }
    }
};


static void draw_next_trio(void)
{
    setcolor(CYAN);
    cb_rectangle(20, 120, 115, 215);
    cb_rectangle(23, 122, 112, 213);
    cb_outtextxy(42, 130, "N E X T");
    draw_trio_ext(trio_colors_next, 68, 195, 0);
}


static void erase_next_trio(void)
{
    setfillstyle(SOLID_FILL, BLACK);
    cb_bar(20, 120, 115, 215);
}


void generate_next_trio(void)
{
    if (trio_is_empty) {
        trio_is_empty = 0;
        for (int i = 0; i < 3; i++) {
            trio_colors_next[i] = 1 + cb_rand() % 7;
        }
    }
    for (int i = 0; i < 3; i++) {
        trio_colors[i] = trio_colors_next[i];
    }
    for (int i = 0; i < 3; i++) {
        trio_colors_next[i] = 1 + cb_rand() % 7;
    }
    if (game_options.show_next) {
        draw_next_trio();
    }
}


void enable_next(int enabled)
{
    game_options.show_next = enabled;
    if (enabled) {
        draw_next_trio();
    } else {
        erase_next_trio();
    }
}


int is_next_enabled(void)
{
    return game_options.show_next;
}


/**
 * @brief Draw the level number: a large digit consisting from blue balls.
 */
void draw_level_number(void)
{
    // Clear the area
    setfillstyle(SOLID_FILL, BLACK);
    cb_bar(487, 40, 630, 190);
    // Draw the LEVEL caption
    setcolor(LIGHTRED);
    cb_outtextxy(515, 20, "L E V E L");
    // Draw the large digit consisting from balls using
    // the 6x4 matrix
    const int lvl_idx = current_level - 1;
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 4; c++) {
            const int val = level_patterns[lvl_idx][r][c];
            if (val > 0) {
                const int px_x = 520 + c * 20;
                const int px_y = 50 + r * 15;
                draw_ball(px_x, px_y, BLUE, LIGHTGRAY);
                cb_delay(5);
            }
        }
    }
}

/**
 * @brief Load the high scores table from the `cballsi.tf` file.
 */
void load_highscores(void)
{
    FILE *f = fopen("cballsi.tf", "r");
    if (!f) {
        for (int i = 0; i < 5; i++) {
            strcpy(top_names[i], "Unknown");
            top_scores[i] = 0;
        }
    } else {
        for (int i = 0; i < 5; i++) {
            fscanf(f, "%7s %u\n", top_names[i], &top_scores[i]);
        }
        fclose(f);
    }
}

/**
 * @brief Save the high scores table to the `cballsi.tf` file.
 */
void save_highscores(void)
{
    FILE *f = fopen("cballsi.tf", "w");
    if (f) {
        for (int i = 0; i < 5; i++) {
            fprintf(f, "%7s %u\n", top_names[i], top_scores[i]);
        }
        fclose(f);
    }
}

/**
 * @brief Initialize the ball palette, it consists of filling colors and
 * line colors. It contains two palletes: a classical one taken from
 * the original Color Balls and a new version designed for RGB mode and
 * that is friendly for color blind.
 * @details The next references are used to design the color blind friendly
 * palette:
 *
 * 1. Paul Tol. Introduction to colour schemes.
 *    https://sronpersonalpages.nl/~pault/
 * 2. https://scifig.ai/blog/okabe-ito-color-palette-hex-codes
 * 3. Wong, B. Points of view: Color blindness. Nat Methods 8, 441 (2011).
 *    https://doi.org/10.1038/nmeth.1618
 * 4. Machado G.M., Oliveira M.M., Fernandes L.A.F. A Physiologically-based
 *    Model for Simulation of Color Vision Deficiency. IEEE Transactions on
 *    Visualization and Computer Graphics, 15(6), 2009, P. 1291-1298
 * 5. Sharma G., Wu W., Dalal E.N. The CIEDE2000 color-difference formula:
 *    Implementation notes, supplementary test data, and mathematical
 *    observations. Color Research & Application, 30(1), 2005, с. 21-30
 * 6. colorspacious или colour-science for Python.
 *
 * The palette is partially based on Paul Tol's "Vibrant qualitative colour
 * scheme". It was adapted to the black background of the game: white was
 * adde and yellow was made brighter. It was tested by a person with
 * deuteranopia and was found playable. The lower contrast pairs are
 *
 * - Teal - Magenta
 * - Blue - Cyan
 *
 * The original teal cb_rgb(0, 153, 136) was replaced to a darker one
 * and the original magenta cb_rgb(238, 51, 119) to the lighter one.
 *
 * For that pairs the decorative lines were made darker to slightly
 * improve contrast.
 */
void init_ball_pallete(void)
{
    if (cb_is_rgb_mode() && !game_options.ega_colors) {
        // Color blind friendly palette
        ball_palette[0].fill_color = BLACK;
        ball_palette[1].fill_color = WHITE;
        ball_palette[2].fill_color = cb_rgb(240, 228, 66); // Yellow
        ball_palette[3].fill_color = cb_rgb(0, 68, 187);   // Blue
        ball_palette[4].fill_color = cb_rgb(51, 187, 238); // Cyan
        ball_palette[5].fill_color = cb_rgb(204, 51, 17);  // Red
        ball_palette[6].fill_color = cb_rgb(0, 120, 105);  // Teal
        ball_palette[7].fill_color = cb_rgb(255, 90, 150); // Magenta

        ball_palette[0].border_color = DARKGRAY;
        ball_palette[1].border_color = DARKGRAY;
        ball_palette[2].border_color = DARKGRAY;
        ball_palette[3].border_color = cb_rgb(30, 30, 30);
        ball_palette[4].border_color = DARKGRAY;
        ball_palette[5].border_color = cb_rgb(30, 30, 30);
        ball_palette[6].border_color = cb_rgb(30, 30, 30);
        ball_palette[7].border_color = DARKGRAY;
    } else {
        // EGA palette from the original game
        ball_palette[0].fill_color = BLACK;
        ball_palette[1].fill_color = GREEN;
        ball_palette[2].fill_color = YELLOW;
        ball_palette[3].fill_color = LIGHTRED;
        ball_palette[4].fill_color = LIGHTBLUE;
        ball_palette[5].fill_color = LIGHTCYAN;
        ball_palette[6].fill_color = MAGENTA;
        ball_palette[7].fill_color = LIGHTGRAY;
        for (int i = 0; i < 8; i++) {
            ball_palette[i].border_color = DARKGRAY;
        }
    }
}

void set_game_options(const game_options_t *opts)
{
    game_options = *opts;
    init_ball_pallete();
}

/**
 * @brief Show the high score table with top five results.
 */
void show_top_five(void)
{
    char buf[64];

    setcolor(YELLOW);
    cb_rectangle(100, 250, 540, 320);
    cb_rectangle(103, 252, 537, 318);

    cb_outtextxy((640 - cb_textwidth("Color Balls' Top Five")) / 2, 260, "Color Balls' Top Five");

    sprintf(buf, "1. %7s  %5u", top_names[0], top_scores[0]);
    cb_outtextxy((640 - cb_textwidth(buf)) / 2, 280, buf);

    sprintf(buf, "2. %7s  %5u          3. %7s  %5u ", top_names[1], top_scores[1], top_names[2], top_scores[2]);
    cb_outtextxy((640 - cb_textwidth(buf)) / 2, 290, buf);

    sprintf(buf, "4. %7s  %5u          5. %7s  %5u ", top_names[3], top_scores[3], top_names[4], top_scores[4]);
    cb_outtextxy((640 - cb_textwidth(buf)) / 2, 300, buf);
}

/**
 * @brief Show the game logo.
 */
static void show_color_balls_logo(void)
{
    const int title_logo_top[6][25] = { // COLOR
        { 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 0 },
        { 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0 },
        { 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0 },
        { 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 1, 1, 0, 0 },
        { 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0 },
        { 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1, 0, 0, 1, 0 }
    };

    const int title_logo_bottom[6][25] = { // BALLS
        { 1, 1, 1, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0 },
        { 1, 0, 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0 },
        { 1, 1, 1, 0, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 0 },
        { 1, 0, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0 },
        { 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0 },
        { 1, 1, 1, 0, 0, 1, 0, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 1, 1, 0, 0 }
    };
    /* COLOR BALLS logo made from balls */
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 25; c++) {
            if (title_logo_top[r][c] > 0)
                draw_ball(90 + c * 20, 50 + r * 15, BLUE, LIGHTGRAY);
            if (title_logo_bottom[r][c] > 0)
                draw_ball(90 + c * 20, 155 + r * 15, BLUE, LIGHTGRAY);
        }
    }
    /* The red I for the logo */
    setcolor(RED);
    setlinestyle(SOLID_LINE, 0, THICK_WIDTH);
    line(550, 200, 530, 280);
    line(552, 200, 532, 280);
    line(554, 200, 534, 280);
    line(530, 200, 570, 195);
    line(510, 285, 550, 280);
    setlinestyle(SOLID_LINE, 0, NORM_WIDTH);
}

/**
 * @brief Draw the title screen with logo, top five and "enter the skill
 * level" prompt.
 */
void show_title_screen(void)
{
    // Clear the screen
    setfillstyle(SOLID_FILL, BLACK);
    cb_bar(0, 0, 639, 349);
    // The main content
    setcolor(WHITE);
    outtextxy(80, 20, "                 The Elite Crew Present");
    setcolor(DARKGRAY);
    outtextxy(380, 465, "Remastered by Alexey L. Voskov");
    show_color_balls_logo();
    show_top_five();
    setcolor(CYAN);
    const char *prompt = "Enter your Skill Level (0..9) or  Esc to Quit";
    cb_outtextxy((640 - cb_textwidth(prompt)) / 2, 330, prompt);
    // Title screen frame
    setcolor(LIGHTGREEN);
    rectangle(0, 0, SCREEN_WIDTH-1, SCREEN_HEIGHT-1);
    rectangle(1, 1, SCREEN_WIDTH-2, SCREEN_HEIGHT-2);
    rectangle(2, 2, SCREEN_WIDTH-3, SCREEN_HEIGHT-3);
    rectangle(3, 2, SCREEN_WIDTH-4, SCREEN_HEIGHT-4);
}

/**
 * @brief Request the player name to add it into the top-5 high score table.
 * @param rank  The player rank in the high score table (0..4)
 */
static void input_player_name(int rank)
{
    int len = 0;
    strcpy(top_names[rank], "       "); // 7 spaces + '\0'

    // The filling is also BLUE (was set in the `check_highscore` function
    // earlier, the text is YELLOW
    setfillstyle(SOLID_FILL, BLUE);
    setcolor(YELLOW);

    while (1) {
        // Clear an redraw the input field (x: 280..400, y: 170..185)
        cb_bar(280, 170, 400, 185);
        cb_outtextxy(280, 170, top_names[rank]);

        int ch = cb_readkey();
        if (ch == 0 || ch == 0xE0) {
            cb_readkey(); // Skip scan codes of arrows/functional keys
            continue;
        }

        if (ch == 0x1B) { // Esc - cancels the input, "Unknown" name will be used
            strcpy(top_names[rank], "Unknown");
            return;
        }
        if (ch == 0x0D) { // Enter - the input is confirmed
            return;
        }
        if (ch == 0x08) { // Backspace
            if (len > 0) {
                len--;
                top_names[rank][len] = ' ';
            }
        } else if (ch >= 32 && ch < 127) {
            // Just ordinary typed symbol (no more than 7 symbols)
            if (len < 7) {
                top_names[rank][len] = (char)ch;
                len++;
            }
        }
    }
}

/**
 * @brief Checks if the player's score is enough to be added to the top-5
 * high score table. If score is high enough - the name is requested and
 * the player is added.
 */
void check_highscore(void)
{
    // Check if score is enough
    if (score <= top_scores[4]) {
        return;
    }
    // Draw popup with the prompt in the center (x: 200..439, y: 150..190)
    setfillstyle(SOLID_FILL, BLUE); // Backgroud
    setcolor(YELLOW);               // Frame and text

    cb_bar(200, 150, 439, 190);
    cb_rectangle(203, 152, 436, 188);
    cb_rectangle(206, 154, 433, 186);

    cb_outtextxy(260, 160, "Enter Your Name");

    // Prepare the place in the table by insertion to the proper
    // place and removal of the lowest result in the table.
    int rank = 4;
    for (int i = 3; i >= 0; i--) {
        if (top_scores[i] < score) {
            strcpy(top_names[i + 1], top_names[i]);
            top_scores[i + 1] = top_scores[i];
            rank = i;
        }
    }

    input_player_name(rank);
    top_scores[rank] = score;
}
