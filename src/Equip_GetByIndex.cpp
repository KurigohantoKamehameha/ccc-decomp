#include "game/item_param.h"

extern "C" EquipTable *g_EquipTable;

extern "C" EquipParam *Equip_GetByIndex(unsigned int id)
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
