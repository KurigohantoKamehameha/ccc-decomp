#include "game/battle_effect_path_funcs.h"
#include "game/battle_effect_paths_funcs.h"

extern "C" char s_pak[];

void BattleEffectPaths_SetUnit(BattleEffectPaths *battleEffectPaths, int p1, int p2)
{
    int p0 = (int)battleEffectPaths;
    if (p2 < 0) {
        return;
    }
    if ((p2 < 4) == 0) {
        return;
    }
    BattleEffectPath_Set((BattleEffectPath *)((p0 + (p2 << 7)) + 256), p1, (int)(&s_pak));
}
