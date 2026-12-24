#include "game/battle_effect_paths_funcs.h"

struct S {
    char pad[0x40];
    char v[4];
};

const char *BattleEffectPaths_GetCommonPak(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
