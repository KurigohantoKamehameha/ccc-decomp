#include "game/file_funcs.h"
#include "game/item_param_funcs.h"

extern "C" {
struct Tb {
    int n;
    void *data;
};
extern struct Tb *g_ItemTable, *g_EquipTable;
extern char s_cmn_item_param_01_bin[1], s_cmn_item_param_04_bin[1];

void ItemParam_Load(void)
{
    char *names[2];
    names[0] = s_cmn_item_param_01_bin;
    names[1] = s_cmn_item_param_04_bin;
    g_ItemTable = (Tb *)File_Load(names[0], 0, 0, -1, 0, 0);
    if (g_ItemTable)
        g_ItemTable->data = (char *)g_ItemTable + 8;
    g_EquipTable = (Tb *)File_Load(names[1], 0, 0, -1, 0, 0);
    if (g_EquipTable)
        g_EquipTable->data = (char *)g_EquipTable + 8;
}
}
