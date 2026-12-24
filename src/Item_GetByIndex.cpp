#include "game/item_param.h"
#include "game/item_funcs.h"
#include "game/item_globals.h"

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
