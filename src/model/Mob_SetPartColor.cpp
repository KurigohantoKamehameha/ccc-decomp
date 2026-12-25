#include "game/mob_layout.h"
#include "game/render_task.h"

struct S4 {
    int v;
};

extern "C" void Mob_SetPartColor(MobLayout *g, int idx, S4 v)
{
    if (g && ((RenderTask *)g->parts) && idx >= 0 && idx < g->count) {
        RenderTask *e = &((RenderTask *)g->parts)[idx];
        (*(S4 *)&e->color) = v;
    }
}
