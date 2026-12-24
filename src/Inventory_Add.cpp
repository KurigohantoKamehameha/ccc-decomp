#include "game/save.h"
#include "game/inventory_funcs.h"
#include "game/item_param_funcs.h"

extern "C" {
int Inventory_Add(int kind, int item, int delta)
{
    int index = ItemParam_IndexOf(kind, item);
    if (index != -1) {
        g_Save.inv[index].count = (int)((unsigned int)g_Save.inv[index].count + delta);
        int count = 0;
        if (g_Save.inv[index].count >= 0)
            count = g_Save.inv[index].count;
        g_Save.inv[index].count = count;
        if (count >= 100) {
            g_Save.inv[index].count = 99;
            if (delta)
                g_Save.inv[index].flags |= 1;
            return 2;
        }
        return 1;
    }
    return -1;
}
}
