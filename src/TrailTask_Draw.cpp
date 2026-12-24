#include "game/render_queue_funcs.h"
#include "game/trail_task_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int **g_RenderQueue;
extern int D_FF9B9B9B;
extern int TrailStrip_DrawNow;

void TrailTask_Draw(int arg0)
{
    int *temp_a0;
    int *temp_a2;

    RenderQueue_Select(1);
    temp_a2 = *g_RenderQueue;
    (*(int *)((char *)temp_a2 + 0)) = 0x1C;
    (*(int **)((char *)temp_a2 + 4)) = &D_FF9B9B9B;
    *g_RenderQueue += 2;
    **g_RenderQueue = 0;
    temp_a0 = *g_RenderQueue;
    (*(int *)((char *)temp_a0 + 0)) = 0x1B;
    (*(int **)((char *)temp_a0 + 4)) = &TrailStrip_DrawNow;
    (*(int *)((char *)temp_a0 + 8)) = (int)(arg0 + 0x50);
    *g_RenderQueue += 3;
    **g_RenderQueue = 0;
}

#ifdef __cplusplus
}
#endif
