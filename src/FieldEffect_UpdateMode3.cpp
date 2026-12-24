#include "game/field_effect_funcs.h"

extern "C" int EffectBone_FollowActor(int, int);

int FieldEffect_UpdateMode3(int x, float *p)
{
    int b = 1;
    int a = EffectBone_FollowActor(x, 0);
    if (p)
        b = FieldEffect_UpdateDistanceFade((void *)x, 3, *p);
    return a != 0 && b != 0;
}
