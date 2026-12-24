#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_SetPartImage(MobLayout *g, int idx, int k, int v)
{
    if (g && ((RenderTask *)g->parts) && idx >= 0 && idx < g->count) {
        RenderTask *e = &((RenderTask *)g->parts)[idx];
        if (e->flags & 1) {
            int n = k * 3 + 2;
            ((int *)e->data)[n] = v;
        }
    }
}
