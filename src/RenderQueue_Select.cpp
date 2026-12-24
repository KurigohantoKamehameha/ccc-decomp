#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"

extern "C" char D_08ABF17F[], D_08ADF17F[];

void RenderQueue_Select(int which)
{
    if (which == 0) {
        g_RenderQueue = &g_MainDrawQueue;
        D_08B672D4 = D_08ABF17F;
    } else if (which == 1) {
        g_RenderQueue = &g_OverlayDrawQueue;
        D_08B672D4 = D_08ADF17F;
    }
}
