#include "game/vec.h"
#include "game/effect.h"

extern "C" {
Effect *EffectSystem_CreateWithCallback(int, int, void (*)());
void FieldEffect_Add();
void FieldEffect_FadeByRange();
void FieldEffect_FadeByRangeOnce();
void Effect_ApplySpawnParams(Effect *);

Effect *Effect_CreateWithRange(int kind, int mode, Vec2 *v)
{
    Effect *o = EffectSystem_CreateWithCallback(kind, 1, FieldEffect_Add);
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
