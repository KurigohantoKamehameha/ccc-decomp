#include "game/shop.h"
#include "game/shop_funcs.h"

extern "C" {
extern unsigned int g_SurfaceHidden;
extern char Shop_UpdateItemList_method[1], Shop_UpdateEquipList_method[1];
int Shop_IsState(void *, void *);

void Shop_DrawConfirm(Shop *shop)
{
    shop->confirmIcon.flags |= g_SurfaceHidden;
    if (shop->confirmOpen) {
        if (Shop_IsState(((char *)&shop->state), Shop_UpdateItemList_method))
            Shop_DrawItemConfirm((ShopMenu *)shop);
        else if (Shop_IsState(((char *)&shop->state), Shop_UpdateEquipList_method))
            Shop_DrawEquipConfirm((ShopMenu *)shop);
    }
}
}
