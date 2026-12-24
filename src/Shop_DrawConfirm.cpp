#include "game/shop.h"

extern "C" {
extern unsigned int g_SurfaceHidden;
extern char Shop_UpdateItemList_method[1], Shop_UpdateEquipList_method[1];
int Shop_IsState(void *, void *);
void Shop_DrawItemConfirm(Shop *);
void Shop_DrawEquipConfirm(Shop *);

void Shop_DrawConfirm(Shop *shop)
{
    shop->confirmIcon.flags |= g_SurfaceHidden;
    if (shop->confirmOpen) {
        if (Shop_IsState(((char *)&shop->state), Shop_UpdateItemList_method))
            Shop_DrawItemConfirm(shop);
        else if (Shop_IsState(((char *)&shop->state), Shop_UpdateEquipList_method))
            Shop_DrawEquipConfirm(shop);
    }
}
}
