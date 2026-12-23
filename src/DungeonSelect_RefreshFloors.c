#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
typedef struct { int a; int b; } Ent;
extern Ent D_089BC828[1];
extern int D_08A294CC[7];
extern char D_089BC9BC[1];
void func_088B70A8(Layout *, int);
int DungeonSelect_GetFloor(char *, int);
void DungeonSelect_RefreshFloors(char *o, int sel)
{
    int start, pad;
    unsigned int i;
    if (sel < 0) return;
    start = 0;
    pad = 3 - sel;
    if (pad < 0) { start = -pad; pad = 0; }
    Layout_SetPartNamed(o + 0xB0, (int)D_089BC9BC, D_089BC828[sel].b);
    for (i = 0; i < 7; i++) {
        int w = D_08A294CC[i];
        if (!DungeonSelect_GetFloor(o, start)) func_088B70A8(o + 0xB0, w);
        else if ((int)i < pad) func_088B70A8(o + 0xB0, w);
        else if ((unsigned int)start < 20) { Layout_SetPartNamed(o + 0xB0, w, D_089BC828[start].a); start++; }
        else func_088B70A8(o + 0xB0, w);
    }
}
