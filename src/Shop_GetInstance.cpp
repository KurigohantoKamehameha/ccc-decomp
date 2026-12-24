#include "game/shop_funcs.h"
#include "game/shop_globals.h"

int Shop_GetInstance(void)
{
    return (int)g_Shop;
}
