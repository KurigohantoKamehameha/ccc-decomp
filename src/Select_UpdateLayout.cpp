#include "game/layout.h"

extern "C" {

typedef struct {
    float x, y;
    int w, h;
} Rect;
typedef struct {
    int rgba;
} Color;
typedef struct {
    int f00;
    void *f04;
    int f08;
    int f0C;
    int f10;
    int f14;
} Sub4C;
typedef struct {
    char pad00[0x4C];
    Sub4C *f4C;
    char f50[0x24];
    int f74;
    char pad78[0x18];
    Rect f90;
    char padA0[0x14];
    int fB4;
    int fB8;
} Obj;
extern char D_089BCB6C[1];
extern char D_089BCAE0[1];
extern char D_089BCB1C[1];
extern char D_089BCB64[1];
extern int Mob_FindPart(void *, const char *);
extern void Mob_GetPartPos(void *, int, Rect *);
extern Color Mob_GetPartColor(void *, int);
extern void Layout_SetPartAlpha(void *, int, Color);
void Select_UpdateLayout(Obj *s) {
    int p0 = Mob_FindPart(s->f4C->f04, D_089BCB6C);
    int p1 = Mob_FindPart(s->f4C->f04, D_089BCAE0);
    int p2 = Mob_FindPart(s->f4C->f04, D_089BCB1C);
    Rect r0;
    Rect r10, r20, r30;
    Rect r40, r50, r60;
    Rect r70, r80, r90;
    Rect rA0;
    if (s->f4C->f14 == 2) {
        Mob_GetPartPos(s->f4C->f04, p0, &r40);
        Mob_GetPartPos(s->f4C->f04, p1, &r50);
        Mob_GetPartPos(s->f4C->f04, p2, &r60);
        Mob_GetPartPos(s->f4C->f04, p0 + 4, &r10);
        Mob_GetPartPos(s->f4C->f04, p1 + 4, &r20);
        Mob_GetPartPos(s->f4C->f04, p2 + 4, &r30);
    } else if (s->fB4 != s->fB8) {
        Mob_GetPartPos(s->f4C->f04, p0, &r40);
        Mob_GetPartPos(s->f4C->f04, p1, &r50);
        Mob_GetPartPos(s->f4C->f04, p2, &r60);
        Mob_GetPartPos(s->f4C->f04, p0 + 1, &r70);
        Mob_GetPartPos(s->f4C->f04, p1 + 1, &r80);
        Mob_GetPartPos(s->f4C->f04, p2 + 1, &r90);
        Mob_GetPartPos(s->f4C->f04, p0 + 4, &r10);
        Mob_GetPartPos(s->f4C->f04, p1 + 4, &r20);
        Mob_GetPartPos(s->f4C->f04, p2 + 4, &r30);
    }
    int p3 = Mob_FindPart(s->f4C->f04, D_089BCB64);
    if (p3 != -1) {
        Color c0 = Mob_GetPartColor(s->f4C->f04, p3);
        Color c1 = c0;
        Color c2 = c0;
        Color *pc0 = &c0;
        Color *pc1 = &c1;
        for (int i = 0; i < s->f74; i++) {
            Layout_SetPartAlpha(s->f50, i, c2);
        }
        Mob_GetPartPos(s->f4C->f04, p3, &r0);
        rA0.x = r0.x;
        rA0.y = r0.y;
        s->f90 = rA0;
    }
}

}
