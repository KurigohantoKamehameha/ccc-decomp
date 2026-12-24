#include "game/mob_layout.h"
#include "game/render_task.h"
#include "game/mob_funcs.h"

extern "C" {
int Layout_DrawFrame(struct MobLayout *, float, float, struct RenderTask *, int, int);

void Mob_DrawParts(MobLayout *mobLayout, float x, float y, int c, int d)
{
    int i;
    for (i = 0; i < mobLayout->count; i++) {
        struct RenderTask *e = &((struct RenderTask *)mobLayout->parts)[i];
        if ((e->flags & 1) && Layout_DrawFrame(mobLayout, x, y, e, c, d) == 2)
            return;
    }
}
}
