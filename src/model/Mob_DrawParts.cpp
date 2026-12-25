#include "game/mob_layout.h"
#include "game/layout_funcs.h"
#include "game/render_task.h"
#include "game/mob_funcs.h"

extern "C" {
void Mob_DrawParts(MobLayout *mobLayout, float x, float y, int c, int d)
{
    int i;
    for (i = 0; i < mobLayout->count; i++) {
        struct RenderTask *task = &((struct RenderTask *)mobLayout->parts)[i];
        if ((task->flags & 1) && Layout_DrawFrame(mobLayout, (MobPart *)task, c, d, x, y) == 2)
            return;
    }
}
}
