#include "game/mob.h"
#include "game/select.h"
#include "game/string_list_funcs.h"
#include "game/mob_funcs.h"
#include "game/select_funcs.h"
#include "game/layout_funcs.h"
#include "game/select_globals.h"
#include "game/menu_indicator_funcs.h"

extern "C" {
extern int D_08A29528[5];
extern int D_08A2953C[5];

void Select_UpdateItemColors(Select *select)
{
    unsigned int col[5];
    unsigned int i, j, k;
    for (i = 0; i < 5; i++)
        col[i] = Select_GetItemColor(select, i);
    for (j = 0; j < 5; j++) {
        LayoutColor c;
        LayoutColor t;
        c.word = col[j];
        t = LayoutMob_GetPartColorNamed(((Mob *)select->mob), (const char *)D_08A29528[j]);
        c.rgba[3] = t.rgba[3];
        if (c.rgba[0] == 0xFF && c.rgba[1] == 0xFF && c.rgba[2] == 0xFF) {
            c.rgba[0] = t.rgba[0];
            c.rgba[1] = t.rgba[1];
            c.rgba[2] = t.rgba[2];
        }
        LayoutMob_SetPartColorNamed(((Mob *)select->mob), (const char *)D_08A29528[j], c);
    }
    Mob_Draw(((Mob *)select->mob)->layout, 0, 0.0f, 0.0f);
    for (k = 0; k < 5; k++)
        Select_DrawTextAtPart(select, ((Mob *)select->mob), 0, 0, (const char *)D_08A2953C[k],
            (const char *)(int)StringList_Get((StringList *)D_08A29520, k), col[k]);
    MenuIndicator_Draw((Layout *)((char *)select + 0x50));
}
}
