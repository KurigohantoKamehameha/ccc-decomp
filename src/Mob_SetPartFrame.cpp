#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_SetPartFrame(MobLayout *g, int idx, int v)
{
    if (g && ((RenderTask *)g->parts) && idx >= 0 && idx < g->count) {
        RenderTask *e = &((RenderTask *)g->parts)[idx];
        e->frame = v << 16;
    }
}
