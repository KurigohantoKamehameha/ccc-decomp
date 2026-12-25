#include "game/mode_select.h"
#include "game/mode_select_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/mob.h"

struct Lay {
    int f0;
    void *mob;
};

extern "C" {
extern int g_ModeEasyParts[2], g_ModeNormalParts[2], g_ModeManiacParts[2];
void MenuIndicator_Draw(void *);
void PopupDialog_Draw(void *);

void ModeSelect_Draw(ModeSelect *select)
{
    if (select->state != 30) {
        LayoutColor xc;
        int *tbl = 0;
        int n = 0, i;
        switch (select->difficulty) {
        case 0:
            tbl = g_ModeEasyParts;
            n = 2;
            break;
        case 1:
            tbl = g_ModeNormalParts;
            n = 2;
            break;
        case 2:
            tbl = g_ModeManiacParts;
            n = 2;
            break;
        }
        if (tbl) {
            for (i = 0; i < n; i++) {
                int part = Mob_FindPart((Script *)(((Lay *)select->mob)->mob), (const char *)tbl[i]);
                if (part != -1) {
                    xc = LayoutColor(Mob_GetPartColor((Script *)(((Lay *)select->mob)->mob), part));
                    xc.rgba[0] = 0xD;
                    xc.rgba[1] = 0x30;
                    xc.rgba[2] = 0x48;
                    Mob_SetPartColor((Script *)(((Lay *)select->mob)->mob), part, xc);
                }
            }
        }
        Mob_Draw((Script *)(((Lay *)select->mob)->mob), 0, 0, 0);
        MenuIndicator_Draw(((char *)&select->indicator));
        PopupDialog_Draw(((char *)&select->dialog));
        ModeSelect_DrawText(select);
    }
}
}
