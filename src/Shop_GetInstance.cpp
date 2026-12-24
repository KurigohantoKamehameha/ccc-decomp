#include "game/shop_funcs.h"

extern "C" int g_Shop;

int Shop_GetInstance(void)
{
    return g_Shop;
}
