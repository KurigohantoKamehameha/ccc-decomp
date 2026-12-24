#include "game/battle_effect_paths.h"

extern "C" {
extern BattleEffectPath *BattleEffectPath_Ctor(BattleEffectPath *);
extern void __vec_new(void *, int, int, BattleEffectPath *(*)(BattleEffectPath *));

BattleEffectPaths *BattleEffectPaths_Ctor(BattleEffectPaths *paths)
{
    BattleEffectPath_Ctor(&paths->first);
    BattleEffectPath_Ctor(&paths->second);
    __vec_new(paths->entries, 4, sizeof(BattleEffectPath), BattleEffectPath_Ctor);
    return paths;
}
}
