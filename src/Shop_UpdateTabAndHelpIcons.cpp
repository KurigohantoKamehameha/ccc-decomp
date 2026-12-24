#include "game/mob.h"
#include "game/shop.h"
extern int g_ShopBgParts[3], g_ShopMenuFontParts[3];
extern int Layout_FindPart(void *, int);
extern void Layout_ResetParts(void *);
extern void Layout_BindSwapX(void *, int, int);

static inline void BindPart(Shop *s, const int *ids, int slot, int index)
{
    int id = ids[index];
    int a = Layout_FindPart(((char *)&s->layout), ids[slot]);
    int b = Layout_FindPart(((char *)&s->layout), id);
    Layout_BindSwapX(((char *)&s->layout), a, b);
}

extern "C" char D_089BBAF8[1];
extern "C" char D_089BBAFC[1];
extern "C" char D_089BBAB0[1];
extern "C" int Mob_FindPart(void *, const char *);
extern "C" void Mob_SetPartImage(void *, int, int, int);

extern "C" void Shop_UpdateTabAndHelpIcons(Shop *shop)
{
    int icon = -1;
    int frame = -1;
    int isNew = 0;
    switch ((*(int *)&shop->fade.bottom)) {
    case 1:
        icon = 0x19009C;
        frame = 0x1900A8;
        isNew = shop->fade.frame;
        break;
    case 2:
        icon = 0x19009D;
        frame = 0x1900A9;
        isNew = shop->dialog.text.flags;
        break;
    }
    int part = Mob_FindPart(((Mob *)shop->mob)->layout, D_089BBAF8);
    if (part != -1)
        Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, icon);
    part = Mob_FindPart(((Mob *)shop->mob)->layout, D_089BBAFC);
    if (part != -1)
        Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, frame);
    part = Mob_FindPart(((Mob *)shop->mob)->layout, D_089BBAB0);
    if (part != -1) {
        if (isNew)
            Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, 0x1340011);
        else
            Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, -1);
    }
}
