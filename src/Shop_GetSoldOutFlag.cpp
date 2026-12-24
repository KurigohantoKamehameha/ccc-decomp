#include "game/shop_funcs.h"

struct E {
    int val;
    int key;
};
extern "C" struct E g_SoldOutFlags[1];

int Shop_GetSoldOutFlag(int a, int b)
{
    int k = (a << 16) | b;
    for (unsigned i = 0; i < 22; i++)
        if (k == g_SoldOutFlags[i].key)
            return g_SoldOutFlags[i].val;
    return -1;
}
