#include "game/mob_layout.h"
#include "game/render_task.h"
#include "game/script_state.h"

extern "C" {
void RenderTask_StartWave(Script *o, int i, int j, int to, int t, int a, int b, int bit)
{
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].wave[j].amplitude = to;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].wave[j].damping = t / 100.0f;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].wave[j].speed = a;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].wave[j].angle = b;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].wave[j].flags &= ~0x7;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].wave[j].flags |= (1 << bit) | 0x80000000;
    ((RenderTask *)((MobLayout *)o->owner)->parts)[i].flags |= 1;
}
}
