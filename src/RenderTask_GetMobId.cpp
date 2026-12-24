#include "game/render_task.h"

extern "C" int RenderTask_GetMobId(RenderTask *task)
{
    return *(int *)task->data;
}
