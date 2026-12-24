#include "game/battle_effect_paths.h"
#include "game/battle_effect_path_funcs.h"

BattleEffectPath *BattleEffectPath_Ctor(BattleEffectPath *entry)
{
    BattleEffectPath_Clear(entry);
    return entry;
}
