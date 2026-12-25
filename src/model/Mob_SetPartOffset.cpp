#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_SetPartOffset(MobLayout *g, int idx, const float *v)
{
    if (g && ((RenderTask *)g->parts) && idx >= 0) {
        RenderTask *e = &((RenderTask *)g->parts)[idx];
        e->position[0].offset = v[0];
        e->position[1].offset = v[1];
        e->flags |= 0x2000;
    }
}
