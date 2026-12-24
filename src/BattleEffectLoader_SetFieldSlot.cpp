#include "game/battle_effect_loader_funcs.h"

struct S {
    char pad[0x39C];
    int v;
};

void BattleEffectLoader_SetFieldSlot(void *sArg, int x, int arg2)
{
    S *s = (S *)sArg;
    s->v = x;
}
