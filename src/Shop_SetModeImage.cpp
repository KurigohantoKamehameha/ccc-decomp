#include "game/layout_funcs.h"
#include "game/shop.h"
#include "game/shop_funcs.h"
extern "C" const char *g_ShopEqpHelp01Part;

void Shop_SetModeImage(Shop *shop)
{
    Layout *l = &shop->listLayout;
    if (shop->helpTab == 0) {
        Layout_SetPartNamed(l, g_ShopEqpHelp01Part, 0x1300007);
        return;
    }
    Layout_SetPartNamed(l, g_ShopEqpHelp01Part, 0x1300008);
}
