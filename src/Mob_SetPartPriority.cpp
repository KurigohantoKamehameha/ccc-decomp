#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_SetPartPriority(MobLayout *g, int i, int v)
{
    if (g && ((RenderTask *)g->parts) && i >= 0)
        ((RenderTask *)g->parts)[i].priority = v;
}
