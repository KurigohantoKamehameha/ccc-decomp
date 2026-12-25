#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_NegatePriorities(MobLayout *g)
{
    int i;
    for (i = 0; i < g->count; i++) {
        RenderTask *e = &((RenderTask *)g->parts)[i];
        e->priority++;
        e->priority = -e->priority;
    }
}
