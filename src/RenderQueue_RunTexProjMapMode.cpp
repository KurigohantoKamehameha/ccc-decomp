#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"

extern "C" {
int *RenderQueue_RunTexProjMapMode(int *p)
{
    sceGuTexProjMapMode(p[1]);
    return p + 2;
}
}
