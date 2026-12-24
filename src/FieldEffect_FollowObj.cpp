#include "game/vec.h"
#include "game/effect.h"
#include "game/field_effect_funcs.h"

extern "C" {
typedef struct Src {
    char pad00[0xEC];
    int flags;
    char padF0[0x80];
    Vec3 pos1;
    char pad17C[0x14];
    Vec3 pos2;
    char pad19C[0x10];
    float alpha;
} Src;

static inline void SetWhite(Vec4 *out, const Src *s)
{
    Vec4 c;
    c.x = 1.0f;
    c.y = 1.0f;
    c.z = 1.0f;
    c.w = s->alpha;
    *out = c;
}

int FieldEffect_FollowObj(Effect *d, void *sArg)
{
    Src *s = (Src *)sArg;
    d->position = s->pos1;
    d->rotation = s->pos2;
    SetWhite(&d->color, s);
    if (s->flags & 0x10000) {
        d->drawCallback = FieldEffect_IsVisible;
        return 0;
    }
    d->drawCallback = 0;
    return 1;
}
}
