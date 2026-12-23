typedef struct O { char pad[0xC94]; unsigned int fC94; char p2[0xCB0 - 0xC98]; char fCB0[0xDD8 - 0xCB0]; unsigned char fDD8; } O;
extern unsigned int D_089BB8A4;
extern char D_089BA3A0[1], D_089BA3A8[1];
int Shop_IsState(void *, void *);
void Shop_DrawItemConfirm(O *);
void Shop_DrawEquipConfirm(O *);
void Shop_DrawConfirm(O *o)
{
    o->fC94 |= D_089BB8A4;
    if (o->fDD8) {
        if (Shop_IsState(o->fCB0, D_089BA3A0))
            Shop_DrawItemConfirm(o);
        else if (Shop_IsState(o->fCB0, D_089BA3A8))
            Shop_DrawEquipConfirm(o);
    }
}
