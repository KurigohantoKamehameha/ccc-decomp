#include "game/render_task.h"
#include "game/render_task_funcs.h"

int RenderTask_GetMobId(RenderTask *task)
{
    return *(int *)task->data;
}
