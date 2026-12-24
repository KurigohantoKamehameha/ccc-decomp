#include "game/item_param.h"
#include "game/item_funcs.h"

extern "C" ItemTable *g_ItemTable;

ItemParam *Item_GetByIndex(unsigned int id)
{
    unsigned int n = 0;
    int i;
    for (i = 0; i < g_ItemTable->count; i++) {
        if (n == id)
            return &g_ItemTable->items[i];
        n++;
    }
    return 0;
}
