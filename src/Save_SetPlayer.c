#include "game/save.h"
#include "game/funcs.h"

extern void Inventory_SetCount(int, int, int);
extern int MasterParam_Copy(void *, int);
extern int CharaParam_FindIndex(int);
extern int Level_GetNextExp(int);

void Save_SetPlayer(int profile)
{
    if (profile == -1) {
        g_Save.f8 = 13;
    } else {
        g_Save.f8 = profile != 0;
    }
    Var_Set(0x62, g_Save.f8);
    if (g_Save.f8 == 0) {
        Inventory_SetCount(0x1D, 0, 1);
        Inventory_SetCount(0x1E, 0, 0);
    } else if (g_Save.f8 == 1) {
        Inventory_SetCount(0x1D, 0, 0);
        Inventory_SetCount(0x1E, 0, 1);
    }
    int language = 0;
    if (profile != -1) {
        language = profile;
    }
    g_Save.lang = language;
    int paramIndex = CharaParam_FindIndex(g_Save.f8);
    MasterParam_Copy(&g_Save.fCC4, paramIndex);
    if (g_Save.fCCE != -1) {
        Inventory_SetCount(g_Save.fCCE, g_Save.fCD0, 1);
    }
    if (g_Save.fCD2 != -1) {
        Inventory_SetCount(g_Save.fCD2, g_Save.fCD4, 1);
    }
    g_Save.fCE0 = Level_GetNextExp(1);
}
