#include "game/item_param.h"
#include "game/equip_funcs.h"

extern "C" EquipTable *g_EquipTable;

EquipParam *Equip_GetByIndex(unsigned int id)
{
    unsigned int n = 0;
    int i;
    for (i = 0; i < g_EquipTable->count; i++) {
        if (n == id)
            return &g_EquipTable->items[i];
        n++;
    }
    return 0;
}
