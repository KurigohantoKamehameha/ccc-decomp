#include "game/field_effect_funcs.h"

int FieldEffect_UpdateMode7(int x, float *p)
{
    int b = 1;
    int a = FieldEffect_MoveParticles((void *)x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade((void *)x, 7, *p);
    return a != 0 && b != 0;
}
