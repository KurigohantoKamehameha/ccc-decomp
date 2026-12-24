#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_ClearPartFlags(MobLayout *g, int m)
{
    int i;
    for (i = 0; i < g->count; i++)
        ((RenderTask *)g->parts)[i].flags &= ~m;
}
