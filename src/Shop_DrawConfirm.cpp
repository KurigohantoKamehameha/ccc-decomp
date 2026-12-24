#include "game/screen_state.h"
#include "game/shop.h"
#include "game/shop_funcs.h"
#include "game/surface_globals.h"

extern "C" {
extern const ScreenStateFunc Shop_UpdateItemList_method;
extern const ScreenStateFunc Shop_UpdateEquipList_method;

void Shop_DrawConfirm(Shop *shop)
{
    shop->confirmIcon.flags |= g_SurfaceHidden;
    if (shop->confirmOpen) {
        if (Shop_IsState(&shop->state, Shop_UpdateItemList_method))
            Shop_DrawItemConfirm((ShopMenu *)shop);
        else if (Shop_IsState(&shop->state, Shop_UpdateEquipList_method))
            Shop_DrawEquipConfirm((ShopMenu *)shop);
    }
}
}
