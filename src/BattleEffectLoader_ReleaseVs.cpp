#include "game/battle_effect_paths.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/pak_funcs.h"

void BattleEffectLoader_ReleaseVs(BattleEffectLoader *loader)
{
    int r0 = (int)BattleEffectPaths_GetVsPak(((char *)&loader->paths));
    Pak_Release(r0);
}
