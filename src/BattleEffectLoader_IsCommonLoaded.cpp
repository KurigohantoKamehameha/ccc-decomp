#include "game/battle_effect_loader_funcs.h"

struct S {
    char pad[0x3AC];
    unsigned char v;
};

unsigned char BattleEffectLoader_IsCommonLoaded(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
