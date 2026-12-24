#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" int Mob_GetPartImage(MobLayout *g, int idx, int k)
{
    RenderTask *e;
    int n;
    if (!g || !((RenderTask *)g->parts) || idx < 0 || k < 0)
        return -1;
    e = &((RenderTask *)g->parts)[idx];
    if (!(e->flags & 1))
        return -1;
    n = k * 3 + 2;
    return ((int *)e->data)[n];
}
