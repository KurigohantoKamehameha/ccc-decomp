#include "game/dungeon_select_funcs.h"

extern "C" {
int Flag_Get();
int DungeonSelect_GetFloor();

unsigned int DungeonSelect_IsFloorCleared(void *arg0, int arg1)
{
    int iVar1;

    iVar1 = DungeonSelect_GetFloor();
    if (iVar1 != 0) {
        if (*(int *)(iVar1 + 0x80) < 0) {
            return 1;
        }
        iVar1 = Flag_Get();
        if (iVar1 != 0) {
            return 1;
        }
    }
    return 0;
}
}
