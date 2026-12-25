#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

extern "C" Vec2A *Vfpu_Vec2Scale(Vec2A *, const Vec2A *, float);

static inline Vec2A Scaled(const Vec2A &v, float factor)
{
    Vec2A r;
    Vfpu_Vec2Scale(&r, &v, factor);
    return r;
}

void Layout_SetPartScale(Layout *layout, int part, const Vec2A *scale)
{
    if (layout->mob) {
        Script *script = layout->mob->layout;
        Vec2A v = Scaled(*scale, 100.0f);
        Mob_SetPartScale(script, part, &v);
    }
}
