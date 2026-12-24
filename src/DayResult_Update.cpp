#include "game/mob.h"
#include "game/day_result.h"

union Color {
    int v;
    unsigned char b[4];
};

extern "C" {
extern const char *D_08A294B4[2];
extern const char *D_08A294BC;
extern const char D_089BC64C[], D_089BC65C[], D_089BC66C[], D_089BC67C[];
void DayResult_UpdateAnimation(DayResult *);
void DayResult_UpdateClose(DayResult *);
void Mob_Update(Mob *);
void Mob_UpdateParts(void *, int, int, int);
int Mob_FindPart(void *, const char *);
Color Mob_GetPartColor(void *, int);
void Mob_SetPartColor(void *, int, int);
int Item_HasRoundItem(int);
int DayResult_GetStatColor(DayResult *, int);
int DayResult_GetCharaFaces(DayResult *, int, int);
}

extern "C" void DayResult_Update(DayResult *s)
{
    if (s->step) {
        s->step--;
        return;
    }
    if (s->nextState != -1) {
        s->activeState = s->nextState;
        s->nextState = -1;
    }
    switch (s->activeState) {
    case 1:
        DayResult_UpdateAnimation(s);
        break;
    case 2:
        DayResult_UpdateClose(s);
        break;
    }
    Mob_Update(((Mob *)s->mob));
    Mob_UpdateParts(((Mob *)s->mob)->layout, 0, 0, 0);
    for (int i = 0; i < 2; i++) {
        int p = Mob_FindPart(((Mob *)s->mob)->layout, D_08A294B4[i]);
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)s->mob)->layout, p);
            if (Item_HasRoundItem(i)) {
                c.b[0] = 0xFF;
                c.b[1] = 0xFF;
                c.b[2] = 0x8C;
            } else {
                c.b[0] = 0x96;
                c.b[1] = 0x96;
                c.b[2] = 0x96;
            }
            Mob_SetPartColor(((Mob *)s->mob)->layout, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(s, 0x34);
        int p = Mob_FindPart(((Mob *)s->mob)->layout, D_089BC64C);
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)s->mob)->layout, p);
            c.b[0] = col & 0xFF;
            c.b[1] = (col >> 8) & 0xFF;
            c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(((Mob *)s->mob)->layout, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(s, 0x35);
        int p = Mob_FindPart(((Mob *)s->mob)->layout, D_089BC65C);
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)s->mob)->layout, p);
            c.b[0] = col & 0xFF;
            c.b[1] = (col >> 8) & 0xFF;
            c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(((Mob *)s->mob)->layout, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(s, 0x32);
        int p = Mob_FindPart(((Mob *)s->mob)->layout, D_089BC66C);
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)s->mob)->layout, p);
            c.b[0] = col & 0xFF;
            c.b[1] = (col >> 8) & 0xFF;
            c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(((Mob *)s->mob)->layout, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(s, 0x33);
        int p = Mob_FindPart(((Mob *)s->mob)->layout, D_089BC67C);
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)s->mob)->layout, p);
            c.b[0] = col & 0xFF;
            c.b[1] = (col >> 8) & 0xFF;
            c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(((Mob *)s->mob)->layout, p, c.v);
        }
    }
    if (DayResult_GetCharaFaces(s, 0, 0)) {
        int p = Mob_FindPart(((Mob *)s->mob)->layout, D_08A294BC);
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)s->mob)->layout, p);
            c.b[0] = 0xFF;
            c.b[1] = 0xFF;
            c.b[2] = 0x8C;
            Mob_SetPartColor(((Mob *)s->mob)->layout, p, c.v);
        }
    }
}