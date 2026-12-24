#include "game/item_funcs.h"

struct S1 {
    int count;
};

extern "C" S1 *g_ItemTable;

int Item_Count(void)
{
    return g_ItemTable->count;
}
