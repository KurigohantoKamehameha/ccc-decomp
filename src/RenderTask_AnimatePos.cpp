#include "game/mob_layout.h"
#include "game/render_task.h"
#include "game/script_state.h"
#include "game/render_task_funcs.h"

extern "C" {
void RenderTask_AnimatePos(Script *script, int i, int j, int t, int arg, int bit)
{
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].position[j].from =
        ((RenderTask *)((MobLayout *)script->owner)->parts)[i].position[j].current;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].position[j].to = t;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].position[j].duration = arg;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].position[j].time = 0;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].position[j].flags &= ~0x3F;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].position[j].flags |= (1 << bit) | 0x80000000;
    ((RenderTask *)((MobLayout *)script->owner)->parts)[i].flags |= 1;
}
}
