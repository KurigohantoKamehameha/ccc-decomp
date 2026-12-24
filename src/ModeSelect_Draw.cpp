#include "game/mode_select.h"
#include "game/mode_select_funcs.h"
#include "game/mob_funcs.h"

struct Lay {
    int f0;
    void *mob;
};

struct Color {
    unsigned char b[4];

    Color() {}

    Color(int v) { *(int *)this = v; }
};

extern "C" {
extern int g_ModeEasyParts[2], g_ModeNormalParts[2], g_ModeManiacParts[2];
void Mob_Draw(Script *script, float x, float y, int a);
int Mob_FindPart(Script *script, const char *name);
int Mob_GetPartColor(void *, int);
void Mob_SetPartColor(void *, int, int);
void MenuIndicator_Draw(void *);
void PopupDialog_Draw(void *);

void ModeSelect_Draw(ModeSelect *select)
{
    if (select->state != 30) {
        Color xc;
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
                    xc = Color(Mob_GetPartColor(((Lay *)select->mob)->mob, part));
                    xc.b[0] = 0xD;
                    xc.b[1] = 0x30;
                    xc.b[2] = 0x48;
                    Mob_SetPartColor(((Lay *)select->mob)->mob, part, *(int *)&xc);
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
