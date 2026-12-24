#include "game/battle_effect_paths.h"
#include "game/battle_effect_loader_funcs.h"
#include "game/battle_effect_paths_funcs.h"
#include "game/battle_mem_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
void BattleEffectLoader_ReopenPacks(BattleEffectLoader *loader)
{
    int iVar1;
    int iVar2;

    iVar2 = 0;
    do {
        iVar1 = (int)BattleEffectPaths_GetUnit(&loader->paths, iVar2);
        if (iVar1 != 0) {
            Pak_Open((const char *)iVar1, 0x40000, 0xffffffff, (int)BattleMem_New, (int)BattleMem_Free);
        }
        iVar2 = iVar2 + 1;
    } while (iVar2 < 4);
    return;
}
}
