#include "game/battle_effect_paths.h"

extern "C" void *BattleEffectPath_Clear(BattleEffectPath *);

extern "C" BattleEffectPath *BattleEffectPath_Ctor(BattleEffectPath *entry)
{
    BattleEffectPath_Clear(entry);
    return entry;
}
