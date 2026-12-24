#include "game/gfx_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/gfx_globals.h"
#include "game/render_queue_globals.h"

void Gfx_FlushDisplayLists(void)
{
    int *a = (int *)g_MainDrawBuffer;
    int *b;
    RenderQueue_Run(a);
    b = (int *)g_OverlayDrawBuffer;
    RenderQueue_Run(b);
    g_MainDrawQueue = (char *)a;
    a[0] = 0;
    g_OverlayDrawQueue = (char *)b;
    b[0] = 0;
}
