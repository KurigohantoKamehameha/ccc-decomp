#include "game/item_param.h"
#include "game/equip_funcs.h"

extern "C" EquipTable *g_EquipTable;

EquipParam *Equip_Find(int a, int b)
{
    for (int i = 0; i < g_EquipTable->count; i++) {
        if (g_EquipTable->items[i].category == a && g_EquipTable->items[i].id == b)
            return &g_EquipTable->items[i];
    }
    return 0;
}
