#include "game/effect_ref_funcs.h"

struct S1;

struct S1 {
    int f0;
    int f4;
    int f8;
};

void EffectRef_Clear(void *effectArg)
{
    S1 *effect = (S1 *)effectArg;
    effect->f0 = 0;
    effect->f4 = 0;
    effect->f8 = 0;
}
