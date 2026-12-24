#include "game/save.h"
#include "game/funcs.h"

extern "C" {
extern void Inventory_SetCount(int, int, int);
extern int MasterParam_Copy(void *, int);
extern int CharaParam_FindIndex(int);
extern int Level_GetNextExp(int);

void Save_SetPlayer(int profile)
{
    if (profile == -1) {
        g_Save.playerId = 13;
    } else {
        g_Save.playerId = profile != 0;
    }
    Var_Set(0x62, g_Save.playerId);
    if (g_Save.playerId == 0) {
        Inventory_SetCount(0x1D, 0, 1);
        Inventory_SetCount(0x1E, 0, 0);
    } else if (g_Save.playerId == 1) {
        Inventory_SetCount(0x1D, 0, 0);
        Inventory_SetCount(0x1E, 0, 1);
    }
    int language = 0;
    if (profile != -1) {
        language = profile;
    }
    g_Save.playerProfile = language;
    int paramIndex = CharaParam_FindIndex(g_Save.playerId);
    MasterParam_Copy(&g_Save.masterId, paramIndex);
    if (g_Save.equip0Category != -1) {
        Inventory_SetCount(g_Save.equip0Category, g_Save.equip0Id, 1);
    }
    if (g_Save.equip1Category != -1) {
        Inventory_SetCount(g_Save.equip1Category, g_Save.equip1Id, 1);
    }
    g_Save.nextExp = Level_GetNextExp(1);
}
}
