#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"

extern "C" {
int *RenderQueue_RunTexMapMode(int *p)
{
    sceGuTexMapMode(p[1], p[2], p[3]);
    return p + 4;
}
}
