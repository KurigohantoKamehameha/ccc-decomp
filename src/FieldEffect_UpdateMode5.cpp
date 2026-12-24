#include "game/field_effect_funcs.h"

extern "C" int EffectBone_Place(int, int);

int FieldEffect_UpdateMode5(int x, float *p)
{
    int b = 1;
    int a = EffectBone_Place(x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade((void *)x, 5, *p);
    return a != 0 && b != 0;
}
