#include "game/vec.h"

typedef struct Obj { char p[0xDC]; void (*fn)(); int pE0; Vec2 *arg; } Obj;
Obj *EffectSystem_CreateWithCallback(int, int, void (*)());
void FieldEffect_Add();
void FieldEffect_FadeByRange();
void FieldEffect_FadeByRangeOnce();
void Effect_ApplySpawnParams(Obj *);
Obj *Effect_CreateWithRange(int kind, int mode, Vec2 *v)
{
    Obj *o = EffectSystem_CreateWithCallback(kind, 1, FieldEffect_Add);
    if (o) {
        Effect_ApplySpawnParams(o);
        if (v->x != 0.0f || v->y != 0.0f) {
            switch (mode) {
            case 0:
                o->fn = FieldEffect_FadeByRange;
                o->arg = v;
                break;
            case 1:
                o->fn = FieldEffect_FadeByRangeOnce;
                o->arg = v;
                break;
            }
        }
    }
    return o;
}
