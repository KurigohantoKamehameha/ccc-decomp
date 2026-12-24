#include "game/layout.h"
#include "game/dungeon_select_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
typedef struct Ent
{
    int a;
    int b;
} Ent;

extern Ent D_089BC828[1];
extern int D_08A294CC[7];
extern char D_089BC9BC[1];
int DungeonSelect_GetFloor(char *, int);

void DungeonSelect_RefreshFloors(char *o, int sel)
{
    int start, pad;
    unsigned int i;
    if (sel < 0)
        return;
    start = 0;
    pad = 3 - sel;
    if (pad < 0) {
        start = -pad;
        pad = 0;
    }
    Layout_SetPartNamed((Layout *)(o + 0xB0), D_089BC9BC, D_089BC828[sel].b);
    for (i = 0; i < 7; i++) {
        int w = D_08A294CC[i];
        if (!DungeonSelect_GetFloor(o, start))
            Layout_ClearPartImageNamed((Layout *)(o + 0xB0), (const char *)w);
        else if ((int)i < pad)
            Layout_ClearPartImageNamed((Layout *)(o + 0xB0), (const char *)w);
        else if ((unsigned int)start < 20) {
            Layout_SetPartNamed((Layout *)(o + 0xB0), (const char *)w, D_089BC828[start].a);
            start++;
        } else
            Layout_ClearPartImageNamed((Layout *)(o + 0xB0), (const char *)w);
    }
}
}
