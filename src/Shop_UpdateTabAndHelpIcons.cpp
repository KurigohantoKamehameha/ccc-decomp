#include "game/mob.h"
#include "game/shop.h"
#include "game/mob_funcs.h"
#include "game/selection_parts.h"
#include "game/shop_funcs.h"
#include "game/layout_funcs.h"
#include "game/dungeon_menu_globals.h"
extern int g_ShopBgParts[3], g_ShopMenuFontParts[3];

static inline void BindPart(Shop *s, const int *ids, int slot, int index)
{
    int id = ids[index];
    int a = Layout_FindPart(&s->layout, (const char *)ids[slot]);
    int b = Layout_FindPart(&s->layout, (const char *)id);
    Layout_BindSwapX(&s->layout, a, b);
}

extern "C" char D_089BBAF8[1];
extern "C" char D_089BBAFC[1];

void Shop_UpdateTabAndHelpIcons(Shop *shop)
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
