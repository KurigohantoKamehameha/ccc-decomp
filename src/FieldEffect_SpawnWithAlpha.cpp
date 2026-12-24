#include "game/effect.h"
#include "game/effect_system_funcs.h"

extern "C" {
extern char FieldEffect_Add[];

void FieldEffect_SpawnWithAlpha(int n)
{
    struct Effect *o = (Effect *)EffectSystem_CreateWithCallback(0x22C3001, 1, (unsigned char *)FieldEffect_Add);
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
