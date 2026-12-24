#include "game/dungeon_select_funcs.h"

extern "C" {
int DungeonSelect_GetFloor(...);

int DungeonSelect_CountOpenFloors(int param_1)
{
    int iVar3;
    int iVar1;
    int iVar2;

    iVar3 = 0;
    iVar2 = 0;
    if (iVar2 < *(int *)(param_1 + 0x308)) {
        do {
            iVar1 = DungeonSelect_GetFloor(param_1, iVar2);
            if (iVar1 != 0) {
                iVar3 = iVar3 + 1;
            }
            iVar2 = iVar2 + 1;
        } while (iVar2 < *(int *)(param_1 + 0x308));
    }
    return iVar3;
}
}
