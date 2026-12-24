#include "game/item_funcs.h"

extern "C" int g_Flag42Items[1];

int Item_IsInFlag42List(int a, int b)
{
    int k = (a << 16) | b;
    for (unsigned i = 0; i < 23; i++)
        if (g_Flag42Items[i] == k)
            return 1;
    return 0;
}
