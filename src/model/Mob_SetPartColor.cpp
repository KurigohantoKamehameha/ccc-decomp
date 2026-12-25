#include "game/mob.h"
#include "game/mob_layout.h"
#include "game/render_task.h"

extern "C" void Mob_SetPartColor(MobLayout *layout, int idx, LayoutColor color)
{
    if (layout && layout->parts && idx >= 0 && idx < layout->count) {
        RenderTask *task = &((RenderTask *)layout->parts)[idx];
        *(LayoutColor *)&task->color = color;
    }
}
