#include "game/battle_effect_loader_funcs.h"

struct S {
    char pad[0x39C];
    int v;
};

int BattleEffectLoader_GetFieldSlot(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
