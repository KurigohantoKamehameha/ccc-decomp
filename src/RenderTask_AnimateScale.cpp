#include "game/mob_layout.h"
#include "game/render_task.h"
#include "game/script_state.h"
#include "game/render_task_funcs.h"

extern "C" {
void RenderTask_AnimateScale(Script *script, int i, int j, int to, int t, int arg, int bit)
{
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].scale[j].from = to;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].scale[j].to = t;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].scale[j].duration = arg;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].scale[j].time = 0;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].scale[j].flags &= ~0x7;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].scale[j].flags |= (1 << bit) | 0x80000000;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].flags |= 1;
}
}
