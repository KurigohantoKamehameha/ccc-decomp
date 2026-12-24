#include "game/render_queue_funcs.h"

extern "C" {
extern int g_RenderQueue;
extern int D_08B672D4;
extern char g_MainDrawBuffer[];
extern char g_OverlayDrawBuffer[];
extern char *g_MainDrawQueue;
extern char *g_OverlayDrawQueue;

void RenderQueue_Init(void)
{
    g_RenderQueue = 0;
    D_08B672D4 = 0;
    g_MainDrawQueue = g_MainDrawBuffer;
    g_OverlayDrawQueue = g_OverlayDrawBuffer;
}
}
