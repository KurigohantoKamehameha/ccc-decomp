#include "game/effect.h"

extern "C" {
extern char FieldEffect_Add[];
struct Effect *EffectSystem_CreateWithCallback(int, int, void *);

void FieldEffect_SpawnWithAlpha(int n)
{
    struct Effect *o = EffectSystem_CreateWithCallback(0x22C3001, 1, FieldEffect_Add);
    if (o) {
        Vec4 c;
        c.x = 1.0f;
        c.y = 1.0f;
        c.z = 1.0f;
        c.w = (float)n * 0.25f;
        o->color = c;
    }
}
}
