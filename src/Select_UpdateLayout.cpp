#include "game/layout.h"
#include "game/mob.h"
extern "C" {

typedef struct Rect
{
    float x, y;
    int w, h;
} Rect;

typedef struct Color
{
    int rgba;
} Color;

typedef struct Obj
{
    char pad00[0x4C];
    Mob *mob;
    char indicator[0x24];
    int partCount;
    char pad78[0x18];
    Rect indicatorPos;
    char padA0[0x14];
    int row;
    int previousRow;
} Obj;

extern char D_089BCB6C[1];
extern char D_089BCAE0[1];
extern char D_089BCB1C[1];
extern char D_089BCB64[1];
extern int Mob_FindPart(void *, const char *);
extern void Mob_GetPartPos(void *, int, Rect *);
extern Color Mob_GetPartColor(void *, int);
extern void Layout_SetPartAlpha(void *, int, Color);

void Select_UpdateLayout(Obj *select)
{
    int p0 = Mob_FindPart(select->mob->layout, D_089BCB6C);
    int p1 = Mob_FindPart(select->mob->layout, D_089BCAE0);
    int p2 = Mob_FindPart(select->mob->layout, D_089BCB1C);
    Rect r0;
    Rect r10, r20, r30;
    Rect r40, r50, r60;
    Rect r70, r80, r90;
    Rect rA0;
    if (select->mob->animIndex == 2) {
        Mob_GetPartPos(select->mob->layout, p0, &r40);
        Mob_GetPartPos(select->mob->layout, p1, &r50);
        Mob_GetPartPos(select->mob->layout, p2, &r60);
        Mob_GetPartPos(select->mob->layout, p0 + 4, &r10);
        Mob_GetPartPos(select->mob->layout, p1 + 4, &r20);
        Mob_GetPartPos(select->mob->layout, p2 + 4, &r30);
    } else if (select->row != select->previousRow) {
        Mob_GetPartPos(select->mob->layout, p0, &r40);
        Mob_GetPartPos(select->mob->layout, p1, &r50);
        Mob_GetPartPos(select->mob->layout, p2, &r60);
        Mob_GetPartPos(select->mob->layout, p0 + 1, &r70);
        Mob_GetPartPos(select->mob->layout, p1 + 1, &r80);
        Mob_GetPartPos(select->mob->layout, p2 + 1, &r90);
        Mob_GetPartPos(select->mob->layout, p0 + 4, &r10);
        Mob_GetPartPos(select->mob->layout, p1 + 4, &r20);
        Mob_GetPartPos(select->mob->layout, p2 + 4, &r30);
    }
    int p3 = Mob_FindPart(select->mob->layout, D_089BCB64);
    if (p3 != -1) {
        Color c0 = Mob_GetPartColor(select->mob->layout, p3);
        Color c1 = c0;
        Color c2 = c0;
        Color *pc0 = &c0;
        Color *pc1 = &c1;
        for (int i = 0; i < select->partCount; i++) {
            Layout_SetPartAlpha(select->indicator, i, c2);
        }
        Mob_GetPartPos(select->mob->layout, p3, &r0);
        rA0.x = r0.x;
        rA0.y = r0.y;
        select->indicatorPos = rA0;
    }
}
}
