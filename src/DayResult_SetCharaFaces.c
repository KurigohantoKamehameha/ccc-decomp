typedef struct Mob { int pad; int id; } Mob;
typedef struct O { char pad[0x48]; Mob *mob; } O;
extern const char *D_08A294BC[];
void DayResult_GetCharaFaces(O *, int *, int *);
int Mob_FindPart(int, const char *);
void Mob_SetPartImage(int, int, int, int);
void DayResult_SetCharaFaces(O *o)
{
    int a = -1;
    int b = -1;
    int p;
    DayResult_GetCharaFaces(o, &a, &b);
    if (a != -1) {
        p = Mob_FindPart(o->mob->id, D_08A294BC[1]);
        if (p != -1) Mob_SetPartImage(o->mob->id, p, 0, a);
    }
    if (b != -1) {
        p = Mob_FindPart(o->mob->id, D_08A294BC[0]);
        if (p != -1) Mob_SetPartImage(o->mob->id, p, 0, b);
    }
}
