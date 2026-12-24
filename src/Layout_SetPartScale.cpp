#include "game/layout_funcs.h"

extern "C" Vec2A *func_08998730(Vec2A *, const Vec2A *, float);
static inline Vec2A Scaled(const Vec2A &v, float factor) { Vec2A r; func_08998730(&r, &v, factor); return r; }
void Layout_SetPartScale(Layout *layout, int part, const Vec2A *scale)
{
    if (layout->mob) {
        Script *script = layout->mob->layout;
        Vec2A v = Scaled(*scale, 100.0f);
        Mob_SetPartScale(script, part, &v);
    }
}
