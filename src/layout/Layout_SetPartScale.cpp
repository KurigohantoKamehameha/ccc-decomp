#include "game/vfpu_funcs.h"
#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

static inline Pos2W Scaled(const Vec2A &v, float factor)
{
    return Vfpu_Vec2Scale(&v, factor);
}

void Layout_SetPartScale(Layout *layout, int part, const Vec2A *scale)
{
    if (layout->mob) {
        Script *script = layout->mob->layout;
        Pos2W v = Scaled(*scale, 100.0f);
        Mob_SetPartScale(script, part, (Vec2A *)&v);
    }
}
