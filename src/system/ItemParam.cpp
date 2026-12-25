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

typedef struct ItemEnt {
    int kind;
    int id;
    char p[0xE4 - 8];
} ItemEnt;

typedef struct EquipEnt {
    int kind;
    int id;
    char p[0xB8 - 8];
} EquipEnt;

typedef struct ItemTbl {
    int n;
    ItemEnt *e;
} ItemTbl;

typedef struct EquipTbl {
    int n;
    EquipEnt *e;
} EquipTbl;

int ItemParam_IndexOf(int kind, int id)
{
    int index = 0;
    {
        ItemTbl *table = (ItemTbl *)g_ItemTable;
        int i;
        for (i = 0; i < table->n; i++) {
            if (table->e[i].kind == kind && table->e[i].id == id)
                return index;
            index++;
        }
    }
    {
        EquipTbl *table = (EquipTbl *)g_EquipTable;
        int i;
        for (i = 0; i < table->n; i++) {
            if (table->e[i].kind == kind && table->e[i].id == id)
                return index;
            index++;
        }
    }
    return -1;
}
