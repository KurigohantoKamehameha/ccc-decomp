#include "game/mob_layout.h"
#include "game/render_task.h"
#include "game/script_state.h"

extern "C" {
void RenderTask_AnimateScale(Script *o, int i, int j, int to, int t, int arg, int bit)
{
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].scale[j].from = to;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].scale[j].to = t;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].scale[j].duration = arg;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].scale[j].time = 0;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].scale[j].flags &= ~0x7;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].scale[j].flags |= (1 << bit) | 0x80000000;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].flags |= 1;
}
}
