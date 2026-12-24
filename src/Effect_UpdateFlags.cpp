#include "game/effect.h"
#include "game/effect_funcs.h"

void Effect_UpdateFlags(Effect *a0)
{
    if (!(a0->flags & 0x20)) {
        unsigned short v;
        v = ((-0.00001f < a0->position.x < 0.00001f) && (-0.00001f < a0->position.y < 0.00001f) &&
                (-0.00001f < a0->position.z < 0.00001f))
                ? 0
                : 1;
        v &= 1;
        a0->flags = (a0->flags & ~1) | v;
        v = ((-0.00001f < a0->rotation.x < 0.00001f) && (-0.00001f < a0->rotation.y < 0.00001f) &&
                (-0.00001f < a0->rotation.z < 0.00001f))
                ? 0
                : 1;
        v &= 1;
        a0->flags = (a0->flags & ~2) | (v << 1);
        v = ((-0.00001f < a0->scale.x < 0.00001f) && (-0.00001f < a0->scale.y < 0.00001f) &&
                (-0.00001f < a0->scale.z < 0.00001f))
                ? 0
                : 1;
        v &= 1;
        a0->flags = (a0->flags & ~4) | (v << 2);
    }
    {
        unsigned short v =
            (a0->color.x == 1.0f && a0->color.y == 1.0f && a0->color.z == 1.0f && a0->color.w == 1.0f) ? 0 : 1;
        v &= 1;
        a0->flags = (a0->flags & ~0x10) | (v << 4);
    }
}
