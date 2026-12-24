#include "game/battle_effect_paths.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/pak_funcs.h"

void BattleEffectLoader_RequestCommon(BattleEffectLoader *loader)
{
    int r0 = (int)BattleEffectPaths_GetCommon(&loader->paths);
    Pak_Request((const char *)r0, 0, -1, 0, 0);
}
