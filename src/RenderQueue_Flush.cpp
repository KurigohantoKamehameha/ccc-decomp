#include "game/render_queue_funcs.h"
#include "game/render_queue_globals.h"

void RenderQueue_Flush(void)
{
    int *b = (int *)g_MainDrawBuffer;
    RenderQueue_Run(b);
    g_MainDrawQueue = (char *)b;
    b[0] = 0;
}
