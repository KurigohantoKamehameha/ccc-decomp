#include "game/day_result.h"
#include "game/mob.h"

extern "C" {
extern const char *D_08A294BC[];
void DayResult_GetCharaFaces(DayResult *, int *, int *);
int Mob_FindPart(int, const char *);
void Mob_SetPartImage(int, int, int, int);

void DayResult_SetCharaFaces(DayResult *o)
{
    int a = -1;
    int b = -1;
    int p;
    DayResult_GetCharaFaces(o, &a, &b);
    if (a != -1) {
        p = Mob_FindPart((int)(((Mob *)o->mob)->layout), D_08A294BC[1]);
        if (p != -1)
            Mob_SetPartImage((int)(((Mob *)o->mob)->layout), p, 0, a);
    }
    if (b != -1) {
        p = Mob_FindPart((int)(((Mob *)o->mob)->layout), D_08A294BC[0]);
        if (p != -1)
            Mob_SetPartImage((int)(((Mob *)o->mob)->layout), p, 0, b);
    }
}
}
