#include "game/battle_effect_paths.h"

extern BattleEffectPath *func_0883C604(BattleEffectPath *);
extern void __vec_new(void *, int, int, BattleEffectPath *(*)(BattleEffectPath *));

BattleEffectPaths *func_0883C750(BattleEffectPaths *paths)
{
    func_0883C604(&paths->first);
    func_0883C604(&paths->second);
    __vec_new(paths->entries, 4, sizeof(BattleEffectPath), func_0883C604);
    return paths;
}
