typedef struct O { char pad[0xC94]; unsigned int fC94; char p2[0xCB0 - 0xC98]; char fCB0[0xDD8 - 0xCB0]; unsigned char fDD8; } O;
extern unsigned int g_SurfaceHidden;
extern char Shop_UpdateItemList_method[1], Shop_UpdateEquipList_method[1];
int Shop_IsState(void *, void *);
void Shop_DrawItemConfirm(O *);
void Shop_DrawEquipConfirm(O *);
void Shop_DrawConfirm(O *o)
{
    o->fC94 |= g_SurfaceHidden;
    if (o->fDD8) {
        if (Shop_IsState(o->fCB0, Shop_UpdateItemList_method))
            Shop_DrawItemConfirm(o);
        else if (Shop_IsState(o->fCB0, Shop_UpdateEquipList_method))
            Shop_DrawEquipConfirm(o);
    }
}
