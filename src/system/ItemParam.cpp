#include "game/ref.h"
#include "game/unsized.h"
#include "game/item_param.h"
#include "game/equip_globals.h"
#include "game/file_funcs.h"
#include "game/item_globals.h"
#include "game/item_param_funcs.h"

extern "C" {
extern char s_cmn_item_param_01_bin[UNSIZED], s_cmn_item_param_04_bin[UNSIZED];
}

void ItemParam_Load(void)
{
    REF(char) names[2];
    names[0] = s_cmn_item_param_01_bin;
    names[1] = s_cmn_item_param_04_bin;
    g_ItemTable = (ItemTable *)(EquipTable *)File_Load(names[0], 0, 0, -1, 0, 0);
    if (g_ItemTable)
        g_ItemTable->items = (ItemParam *)(g_ItemTable + 1);
    g_EquipTable = (EquipTable *)File_Load(names[1], 0, 0, -1, 0, 0);
    if (g_EquipTable)
        g_EquipTable->items = (EquipParam *)(g_EquipTable + 1);
}

int ItemParam_IndexOf(int kind, int id)
{
    int index = 0;
    {
        ItemTable *table = g_ItemTable;
        int i;
        for (i = 0; i < table->count; i++) {
            if (table->items[i].category == kind && table->items[i].id == id)
                return index;
            index++;
        }
    }
    {
        EquipTable *table = g_EquipTable;
        int i;
        for (i = 0; i < table->count; i++) {
            if (table->items[i].category == kind && table->items[i].id == id)
                return index;
            index++;
        }
    }
    return -1;
}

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
