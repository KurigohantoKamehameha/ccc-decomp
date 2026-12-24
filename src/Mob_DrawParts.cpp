#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" {
int Layout_DrawFrame(struct MobLayout *, float, float, struct RenderTask *, int, int);

void Mob_DrawParts(struct MobLayout *o, float x, float y, int c, int d)
{
    int i;
    for (i = 0; i < o->count; i++) {
        struct RenderTask *e = &((struct RenderTask *)o->parts)[i];
        if ((e->flags & 1) && Layout_DrawFrame(o, x, y, e, c, d) == 2)
            return;
    }
}
}
