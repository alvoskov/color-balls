#ifdef _WIN32
#include <windows.h>
#elif defined(__WATCOMC__) && defined(__DOS__)
#include <i86.h>
#include <dos.h>
#else
#include <unistd.h>
#endif
#include <stdint.h>
#include "osintf.h"
#include "bgi_scale.h"

static uint64_t rand_st = 0x12345678;

/**
 * @brief A pseudorandom number generator based on the MWC64X algorithm.
 * @details Its quality is much higher than quality of built-in generators
 * in almost all C standard libraries.
 */
uint32_t cb_rand(void)
{
    const uint32_t x = rand_st & 0xFFFFFFFFU, c = rand_st >> 32;
    rand_st = (uint64_t)4027340273U * (uint64_t)x + c;
    return x ^ c;
}

/**
 * @brief Seed a pseudorandom number generator implemented in the `cb_rand`
 * function.
 */
void cb_srand(uint32_t seed)
{
    rand_st = seed | 0x1234567800000000U;
    for (int i = 0; i < 16; i++) {
        (void) cb_rand();
    }
}

/**
 * @brief An exact delay in microseconds.
 */
void cb_delay_us(unsigned long microseconds)
{
    if (microseconds == 0) return;
#ifdef __EMSCRIPTEN__
    static double next_frame_time = 0.0;
    double now = emscripten_get_now(); // An exact timestamp in milliseconds (double)

    if (next_frame_time == 0.0 || now - next_frame_time > 100.0) {
        next_frame_time = now;
    }

    next_frame_time += (double)microseconds / 1000.0;
    // Sleep only if we forward the real time at least to 16 ms (1 frame in the case of 60 Hz)
    if (next_frame_time > now + 16.0) {
        cb_sdl_refresh();
        unsigned int sleep_ms = (unsigned int)(next_frame_time - now - 8.0);
        emscripten_sleep(sleep_ms);
    }
#elif defined(_WIN32)
    static LARGE_INTEGER freq = {0};
    if (freq.QuadPart == 0) {
        QueryPerformanceFrequency(&freq);
    }

    LARGE_INTEGER start, now;
    QueryPerformanceCounter(&start);
    unsigned long long target_ticks = start.QuadPart + (
        (unsigned long long) microseconds * freq.QuadPart) / 1000000ULL;

    /* 1. It the delay is longer than 2 ms and we use Windows 10 and higher
          then sleep the thread using the high resolution timer */
#ifdef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
    if (microseconds > 2000) {
        HANDLE timer = CreateWaitableTimerExW(NULL,
            NULL,
            CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
            TIMER_ALL_ACCESS);
        if (timer) {
            /* Relative time in 100 ns intervals (negative value means relative time).
             * Leave 1.5 ms for overhead: QPC will wait for the rest of the interval */
            LARGE_INTEGER due_time;
            due_time.QuadPart = -((LONGLONG)(microseconds - 1500) * 10LL);

            if (SetWaitableTimer(timer, &due_time, 0, NULL, NULL, FALSE)) {
                WaitForSingleObject(timer, INFINITE);
            }
            CloseHandle(timer);
        }
    }
#endif
    /* 2. The final wait of the last 1.5 ms using QueryPerformanceCounter */
    do {
        #ifdef YieldProcessor
        YieldProcessor();
        #endif
        QueryPerformanceCounter(&now);
    } while ((unsigned long long)now.QuadPart < target_ticks);
#elif defined(__WATCOMC__) && defined(__DOS__)
    union REGS r;
    r.h.ah = 0x86;
    r.w.cx = (uint16_t)(microseconds >> 16);
    r.w.dx = (uint16_t)(microseconds & 0xFFFF);
    #ifdef __386__
        int386(0x15, &r, &r);
    #else
        int86(0x15, &r, &r);
    #endif
#else
    #ifdef BGI_SDL2_BGI_H
        cb_sdl_refresh();
        unsigned long elapsed = 0;
        while (elapsed < microseconds) {
            if (cb_anykeypressed()) {
                break;
            }
            unsigned long step = (microseconds - elapsed > 2000) ? 2000 : (microseconds - elapsed);
            usleep(step);
            elapsed += step;
        }
    #else
        usleep(microseconds);
    #endif
#endif
}

/**
 * @brief High-resolution delay function.
 * @param ms Delay, milliseconds.
 */
void cb_delay(unsigned int ms)
{
    cb_delay_us((unsigned long)ms * 1000ULL);
}
