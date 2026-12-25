#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_GetPartPos(MobLayout *g, int i, float *out)
{
    RenderTask *e = &((RenderTask *)g->parts)[i];
    out[0] = e->matrix.m[12];
    out[1] = e->matrix.m[13];
    out[2] = e->matrix.m[14];
}
