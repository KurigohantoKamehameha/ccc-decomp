#include "game/gfx_funcs.h"
#include "game/render_queue_funcs.h"

extern "C" int g_MainDrawBuffer[], g_OverlayDrawBuffer[];
extern "C" int *g_MainDrawQueue;
extern "C" int *g_OverlayDrawQueue;

void Gfx_FlushDisplayLists(void)
{
    int *a = g_MainDrawBuffer;
    int *b;
    RenderQueue_Run(a);
    b = g_OverlayDrawBuffer;
    RenderQueue_Run(b);
    g_MainDrawQueue = a;
    a[0] = 0;
    g_OverlayDrawQueue = b;
    b[0] = 0;
}
