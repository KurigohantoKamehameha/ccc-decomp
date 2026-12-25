#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_SetFrame(MobLayout *g, int v)
{
    int i;
    for (i = 0; i < g->count; i++) {
        if (((RenderTask *)g->parts)[i].flags & 1)
            ((RenderTask *)g->parts)[i].frame = v << 16;
    }
}
