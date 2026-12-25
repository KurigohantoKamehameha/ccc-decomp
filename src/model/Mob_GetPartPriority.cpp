#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" int Mob_GetPartPriority(MobLayout *g, int i)
{
    if (!g || !((RenderTask *)g->parts) || i < 0)
        return -1;
    return ((RenderTask *)g->parts)[i].priority;
}
