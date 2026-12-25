#include "game/pak_funcs.h"
#include "game/shop_funcs.h"
#include "game/shop_globals.h"

extern "C" {
extern char s_pack_shop[1];

int Shop_RequestPack(void)
{
    g_ShopFiles.text.data = 0;
    g_ShopFiles.text.size = 0;
    g_ShopFiles.stockFile = 0;
    g_ShopFiles.stock = 0;
    g_ShopFiles.stockCount = 0;
    Pak_Request(s_pack_shop, 0, -1, 0, 0);
    return 1;
}
}
