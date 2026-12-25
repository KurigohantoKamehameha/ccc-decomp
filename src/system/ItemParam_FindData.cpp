#include "game/equip_globals.h"
#include "game/item_globals.h"
#include "game/item_param.h"
#include "game/item_param_funcs.h"

char *ItemParam_FindData(int kind, int id)
{
    for (int i = 0; i < g_ItemTable->count; i++)
        if (g_ItemTable->items[i].category == kind && g_ItemTable->items[i].id == id)
            return g_ItemTable->items[i].name;
    for (int i = 0; i < g_EquipTable->count; i++)
        if (g_EquipTable->items[i].category == kind && g_EquipTable->items[i].id == id)
            return g_EquipTable->items[i].name;
    return 0;
}
