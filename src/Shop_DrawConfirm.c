#include "game/shop.h"

extern unsigned int g_SurfaceHidden;
extern char Shop_UpdateItemList_method[1], Shop_UpdateEquipList_method[1];
int Shop_IsState(void *, void *);
void Shop_DrawItemConfirm(Shop *);
void Shop_DrawEquipConfirm(Shop *);
void Shop_DrawConfirm(Shop *o)
{
    o->confirmIcon.flags |= g_SurfaceHidden;
    if (o->confirmOpen) {
        if (Shop_IsState(((char *)&o->state), Shop_UpdateItemList_method))
            Shop_DrawItemConfirm(o);
        else if (Shop_IsState(((char *)&o->state), Shop_UpdateEquipList_method))
            Shop_DrawEquipConfirm(o);
    }
}
