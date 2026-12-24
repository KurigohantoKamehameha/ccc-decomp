#include "game/battle_effect_paths_funcs.h"

struct S {
    char pad[0xC0];
    char v[4];
};

void *BattleEffectPaths_GetVsPak(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
