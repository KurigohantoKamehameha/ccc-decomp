#include "game/inventory_funcs.h"
#include "game/item_param_funcs.h"
#include "game/save.h"

struct E8 {
    int a;
    int b;
};

struct G {
    char pad[0xC8];
    E8 e[16];
};

int Inventory_GetFreeSpace(int arg0, int arg1)
{
    int i = ItemParam_IndexOf(arg0, arg1);
    if (i != -1)
        return 0x63 - ((G *)&g_Save)->e[i].a;
    return 0;
}
