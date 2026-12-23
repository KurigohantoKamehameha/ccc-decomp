#include "game/day_result.h"

typedef struct Mob { int pad; int id; } Mob;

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
        p = Mob_FindPart(((Mob *)o->mob)->id, D_08A294BC[1]);
        if (p != -1) Mob_SetPartImage(((Mob *)o->mob)->id, p, 0, a);
    }
    if (b != -1) {
        p = Mob_FindPart(((Mob *)o->mob)->id, D_08A294BC[0]);
        if (p != -1) Mob_SetPartImage(((Mob *)o->mob)->id, p, 0, b);
    }
}
