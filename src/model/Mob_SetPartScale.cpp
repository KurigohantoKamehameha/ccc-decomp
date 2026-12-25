#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_SetPartScale(MobLayout *g, int idx, const float *v)
{
    if (g && ((RenderTask *)g->parts) && idx >= 0 && idx < g->count) {
        RenderTask *e = &((RenderTask *)g->parts)[idx];
        e->scale[0].current = v[0];
        e->scale[1].current = v[1];
    }
}
