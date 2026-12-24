#include "game/item_param.h"
#include "game/item_funcs.h"
#include "game/item_globals.h"

ItemParam *Item_Find(int a, int b)
{
    for (int i = 0; i < g_ItemTable->count; i++) {
        if (g_ItemTable->items[i].category == a && g_ItemTable->items[i].id == b)
            return &g_ItemTable->items[i];
    }
    return 0;
}
