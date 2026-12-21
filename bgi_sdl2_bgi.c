#include "bgi_sdl2_bgi.h"
#include <stddef.h>
#include <stdbool.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#undef setcolor
#undef setfillstyle

static int pending_scancode = 0;
static int queued_key = -1;

void cb_sdl_refresh(void)
{
    refresh();
}

graph_driver_t cb_initgraph(void)
{
    graph_driver_t drv = {.gdriver = VGA, .gmode = VGAHI, .exitcode = 0};

    // The scalable window withput conflicts with the internal viewport SDL2_bgi
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
#ifndef __EMSCRIPTEN__
    setwinoptions("Color Balls I Remastered", -1, -1, SDL_WINDOW_RESIZABLE);
#endif

    initgraph(&drv.gdriver, &drv.gmode, "");
    drv.exitcode = graphresult();

    if (drv.exitcode == grOk) {
        // Disable slow refresh after each graphic primitive call
        sdlbgifast();
    }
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

int cb_rgb(int r, int g, int b)
{
    return CB_RGB_FLAG | ((r & 0xFF) << 16) | ((g & 0xFF) << 8) | (b & 0xFF);
}


/**
 * @brief Returns the key code (or 0 + scancode for arrows) or -1 if it
 * should be ignored.
 */
static int translate_sdl_key(SDL_Keysym keysym, int *scancode_out)
{
    *scancode_out = 0;
    SDL_Keycode sym = keysym.sym;

    switch (sym) {
        case SDLK_LEFT:
            *scancode_out = 0x4B;
            return 0;
        case SDLK_RIGHT:
            *scancode_out = 0x4D;
            return 0;
        case SDLK_UP:
            *scancode_out = 0x48;
            return 0;
        case SDLK_DOWN:
            *scancode_out = 0x50;
            return 0;

        case SDLK_KP_0: return '0';
        case SDLK_KP_1: return '1';
        case SDLK_KP_2: return '2';
        case SDLK_KP_3: return '3';
        case SDLK_KP_4: return '4';
        case SDLK_KP_5: return '5';
        case SDLK_KP_6: return '6';
        case SDLK_KP_7: return '7';
        case SDLK_KP_8: return '8';
        case SDLK_KP_9: return '9';
        case SDLK_KP_PLUS: return '+';
        case SDLK_KP_MINUS: return '-';
        case SDLK_KP_ENTER:
        case SDLK_RETURN:
            return 0x0D;
        case SDLK_ESCAPE:
            return 0x1B;
        case SDLK_TAB:
        case SDLK_KP_TAB:
            return 0x09;
        case SDLK_BACKSPACE:
            return 0x08;
        case SDLK_SPACE:
            return ' ';

        default: {
            /* Обычные печатные ASCII-символы */
            if (sym >= 0x20 && sym <= 0x7E) {
                int ch = (int)sym;
                /* Учитываем Shift и CapsLock для латинских букв при вводе имени */
                if (ch >= 'a' && ch <= 'z') {
                    bool shift = (keysym.mod & KMOD_SHIFT) != 0;
                    bool caps  = (keysym.mod & KMOD_CAPS) != 0;
                    if (shift ^ caps) {
                        ch = ch - 'a' + 'A';
                    }
                } else if (keysym.mod & KMOD_SHIFT) {
                    /* Полезные символы с Shift для имени игрока и '+' */
                    if (ch == '=') return '+';
                    if (ch == '-') return '_';
                    if (ch == '1') return '!';
                }
                return ch;
            }
            return -1;
        }
    }
}


int cb_anykeypressed(void)
{
    if (queued_key >= 0 || pending_scancode != 0) {
        return 1;
    }

    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            queued_key = 0x1B;
            return 1;
        }
        if (ev.type == SDL_WINDOWEVENT) {
            if (ev.window.event == SDL_WINDOWEVENT_EXPOSED ||
                ev.window.event == SDL_WINDOWEVENT_RESIZED) {
                refresh();
            }
            continue;
        }
        if (ev.type == SDL_KEYDOWN) {
            if (ev.key.repeat && (ev.key.keysym.sym == SDLK_SPACE ||
                                  ev.key.keysym.sym == SDLK_DOWN ||
                                  ev.key.keysym.sym == SDLK_KP_2 ||
                                  ev.key.keysym.sym == SDLK_RETURN)) {
                continue;
            }
            int sc = 0;
            const int code = translate_sdl_key(ev.key.keysym, &sc);
            if (code >= 0) {
                // Begin with queued_key (0 for arrows), then pending_scancode (0x4B etc.)
                queued_key = code;
                pending_scancode = sc;
                return 1;
            }
        }
    }
    return 0;
}


int cb_readkey(void)
{
    // Return the first byte STRICTLY FROM THE BEGINNING (queued_key == 0),
    // scancode should be returned only in subsequent calls
    if (queued_key >= 0) {
        int k = queued_key;
        queued_key = -1;
        return k;
    }
    if (pending_scancode != 0) {
        int sc = pending_scancode;
        pending_scancode = 0;
        return sc;
    }

    refresh();

#ifdef __EMSCRIPTEN__
    while (1) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_WINDOWEVENT) {
                if (ev.window.event == SDL_WINDOWEVENT_EXPOSED ||
                    ev.window.event == SDL_WINDOWEVENT_RESIZED ||
                    ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                    refresh();
                }
                continue;
            }
            if (ev.type == SDL_KEYDOWN) {
                int sc = 0;
                int code = translate_sdl_key(ev.key.keysym, &sc);
                if (code >= 0) {
                    pending_scancode = sc;
                    return code;
                }
            }
        }
        emscripten_sleep(10);
    }
#else
    SDL_Event ev;
    while (SDL_WaitEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            return 0x1B;
        }
        if (ev.type == SDL_WINDOWEVENT) {
            if (ev.window.event == SDL_WINDOWEVENT_EXPOSED ||
                ev.window.event == SDL_WINDOWEVENT_RESIZED) {
                refresh();
            }
            continue;
        }
        if (ev.type == SDL_KEYDOWN) {
            int sc = 0;
            int code = translate_sdl_key(ev.key.keysym, &sc);
            if (code >= 0) {
                pending_scancode = sc;
                return code;
            }
        }
    }
#endif
    return 0x1B;
}
