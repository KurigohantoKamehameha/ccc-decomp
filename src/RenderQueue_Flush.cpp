#include "game/render_queue_funcs.h"

extern "C" int g_MainDrawBuffer[];
extern "C" int *g_MainDrawQueue;

void RenderQueue_Flush(void)
{
    int *b = g_MainDrawBuffer;
    RenderQueue_Run(b);
    g_MainDrawQueue = b;
    b[0] = 0;
}
