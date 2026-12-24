#include "game/battle_effect_paths.h"

extern "C" {
int BattleEffectPaths_GetUnit(...);
int BattleMem_New(...);
int BattleMem_Free(...);
int Pak_Open(...);

void BattleEffectLoader_ReopenPacks(BattleEffectLoader *loader)
{
    int iVar1;
    int iVar2;

    iVar2 = 0;
    do {
        iVar1 = BattleEffectPaths_GetUnit((char *)&loader->paths, iVar2);
        if (iVar1 != 0) {
            Pak_Open(iVar1, 0x40000, 0xffffffff, BattleMem_New, BattleMem_Free);
        }
        iVar2 = iVar2 + 1;
    } while (iVar2 < 4);
    return;
}
}
