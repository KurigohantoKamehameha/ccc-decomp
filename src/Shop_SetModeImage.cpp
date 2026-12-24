#include "game/layout_funcs.h"
#include "game/shop.h"
extern "C" const char *g_ShopEqpHelp01Part;
extern "C" void Shop_SetModeImage(Shop *s)
{
    Layout *l = &s->listLayout;
    if (s->helpTab == 0) {
        Layout_SetPartNamed(l, g_ShopEqpHelp01Part, 0x1300007);
        return;
    }
    Layout_SetPartNamed(l, g_ShopEqpHelp01Part, 0x1300008);
}
