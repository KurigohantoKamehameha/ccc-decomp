#include "game/vec.h"
#include "game/effect.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/field_effect_funcs.h"

extern "C" {
Effect *Effect_CreateWithRange(int kind, int mode, Vec2 *v)
{
    Effect *o = (Effect *)EffectSystem_CreateWithCallback(kind, 1, (unsigned char *)FieldEffect_Add);
    if (o) {
        Effect_ApplySpawnParams(o);
        if (v->x != 0.0f || v->y != 0.0f) {
            switch (mode) {
            case 0:
                o->updateCallback = FieldEffect_FadeByRange;
                o->updateArg = v;
                break;
            case 1:
                o->updateCallback = FieldEffect_FadeByRangeOnce;
                o->updateArg = v;
                break;
            }
        }
    }
    return o;
}
}
