#include "game/render_queue_funcs.h"
#include "game/gfx_globals.h"
#include "game/render_queue_globals.h"

extern "C" {

void RenderQueue_Init(void)
{
    g_RenderQueue = 0;
    D_08B672D4 = 0;
    g_MainDrawQueue = g_MainDrawBuffer;
    g_OverlayDrawQueue = g_OverlayDrawBuffer;
}
}
