#include "game/vec.h"

typedef struct Color4 { float r, g, b, a; } Color4;
typedef struct Dst {
    char pad00[0xE0];
    int (*update)(void);
    char padE4[0x24];
    Vec3 pos1, pos2;
    char pad120[0x10];
    Color4 color;
} Dst;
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
int FieldEffect_IsVisible(void);
static inline void SetWhite(Color4 *out, const Src *s)
{
    Color4 c;
    c.r = 1.0f;
    c.g = 1.0f;
    c.b = 1.0f;
    c.a = s->alpha;
    *out = c;
}
int FieldEffect_FollowObj(Dst *d, Src *s)
{
    d->pos1 = s->pos1;
    d->pos2 = s->pos2;
    SetWhite(&d->color, s);
    if (s->flags & 0x10000) {
        d->update = FieldEffect_IsVisible;
        return 0;
    }
    d->update = 0;
    return 1;
}
