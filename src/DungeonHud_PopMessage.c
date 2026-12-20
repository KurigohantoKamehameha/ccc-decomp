char *strcpy(char *, const char *);
typedef struct O { char pad[0x15F0]; char msg[32][0x81]; char p2[0x2610 - 0x15F0 - 32 * 0x81]; int f2610[32]; int f2690; int f2694; int f2698; int f269C; int f26A0; char p3[8]; int f26AC; char f26B0[0x81]; } O;
int DungeonHud_PopMessage(O *o)
{
    int k;
    if (o->f269C == 0)
        return 0;
    k = (o->f2694 - o->f269C) & 0x1F;
    strcpy(o->f26B0, o->msg[k]);
    o->f2690 = o->f2610[k];
    o->f26AC = (o->f26AC + 1) & 1;
    o->f26A0 = 90;
    o->f269C--;
    return 1;
}
