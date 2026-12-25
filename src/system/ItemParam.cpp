#include "game/item_param.h"
#include "game/equip_globals.h"
#include "game/file_funcs.h"
#include "game/item_globals.h"
#include "game/item_param_funcs.h"

extern "C" {
extern char s_cmn_item_param_01_bin[1], s_cmn_item_param_04_bin[1];
}

void ItemParam_Load(void)
{
    char *names[2];
    names[0] = s_cmn_item_param_01_bin;
    names[1] = s_cmn_item_param_04_bin;
    g_ItemTable = (ItemTable *)(EquipTable *)File_Load(names[0], 0, 0, -1, 0, 0);
    if (g_ItemTable)
        g_ItemTable->items = (ItemParam *)(EquipParam *)((char *)g_ItemTable + 8);
    g_EquipTable = (EquipTable *)File_Load(names[1], 0, 0, -1, 0, 0);
    if (g_EquipTable)
        g_EquipTable->items = (EquipParam *)((char *)g_EquipTable + 8);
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
