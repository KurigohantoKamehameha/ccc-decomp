#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_SetPartPos(MobLayout *g, int idx, const float *v)
{
    if (g && ((RenderTask *)g->parts) && idx >= 0 && v) {
        RenderTask *e = &((RenderTask *)g->parts)[idx];
        e->matrix.m[12] = v[0];
        e->matrix.m[13] = v[1];
        e->matrix.m[14] = v[2];
    }
}
