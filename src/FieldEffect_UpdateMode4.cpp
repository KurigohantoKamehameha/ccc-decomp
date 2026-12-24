#include "game/field_effect_funcs.h"

extern "C" int EffectBone_Follow(int, int);

int FieldEffect_UpdateMode4(int x, float *p)
{
    int b = 1;
    int a = EffectBone_Follow(x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade((void *)x, 4, *p);
    return a != 0 && b != 0;
}
