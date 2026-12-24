#include "game/field_effect_funcs.h"

int FieldEffect_UpdateMode6(int x, float *p)
{
    int b = 1;
    int a = FieldEffect_PlaceOnBone((Effect *)x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade((void *)x, 6, *p);
    return a != 0 && b != 0;
}
