#include "game/battle_effect_loader_funcs.h"

struct S {
    char pad[0x3A0];
    int v;
};

int BattleEffectLoader_GetBaseFieldSlot(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
