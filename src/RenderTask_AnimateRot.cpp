#include "game/mob_layout.h"
#include "game/render_task.h"
#include "game/script_state.h"

extern "C" {
void RenderTask_AnimateRot(Script *o, int i, int j, int t, int arg, int bit)
{
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].rotation[j].from =
        ((RenderTask *)((MobLayout *)o->owner)->parts)[i].rotation[j].current;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].rotation[j].to = t;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].rotation[j].duration = arg;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].rotation[j].time = 0;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].rotation[j].flags &= ~0xF;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].rotation[j].flags |= (1 << bit) | 0x80000000;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].flags |= 1;
}
}
