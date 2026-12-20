#include "bgi_nt.h"
#include "graphics.h"
#include <stddef.h>

/**
 * @brief Initializes the 640x480 graphic mode.
 * @details `DISABLE_DEBUG` is required for correct OpenBGI work under
 * OpenWatcom and probably just for the x86-32 architecture.
 */
graph_driver_t cb_initgraph()
{
    graph_driver_t drv = {.gdriver = DETECT, .gmode = VGAHI, .exitcode = 0};
    initgraph(&drv.gdriver, &drv.gmode, "RGB|FULL_SCREEN|DISABLE_DEBUG");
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
