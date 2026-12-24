#include "game/mob_layout.h"
#include "game/render_task.h"
#include "game/script_state.h"

extern "C" {
void RenderTask_AnimatePos(Script *o, int i, int j, int t, int arg, int bit)
{
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].position[j].from =
        ((RenderTask *)((MobLayout *)o->owner)->parts)[i].position[j].current;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].position[j].to = t;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].position[j].duration = arg;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].position[j].time = 0;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].position[j].flags &= ~0x3F;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].position[j].flags |= (1 << bit) | 0x80000000;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].flags |= 1;
}
}
