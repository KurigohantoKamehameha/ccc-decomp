#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_SetPriority(MobLayout *g, int v)
{
    int i;
    for (i = 0; i < g->count; i++)
        ((RenderTask *)g->parts)[i].priority = v;
}
