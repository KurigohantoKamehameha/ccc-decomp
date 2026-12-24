#include "game/effect.h"
#include "game/field_effect_funcs.h"

struct S1;

struct S1 {
    float value;
};

int FieldEffect_UpdateTimeScale(Effect *p0, void *p1Arg)
{
    S1 *p1 = (S1 *)p1Arg;
    p0->timeScale = p1->value;
    return 0x1;
}
