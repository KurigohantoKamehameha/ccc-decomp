typedef struct Mob { int pad; int id; } Mob;
typedef struct O { char pad[0x48]; Mob *mob; } O;
extern const char *D_08A294BC[];
void func_088C927C(O *, int *, int *);
int Mob_FindPart(int, const char *);
void func_088E4ED8(int, int, int, int);
void func_088C92C8(O *o)
{
    int a = -1;
    int b = -1;
    int p;
    func_088C927C(o, &a, &b);
    if (a != -1) {
        p = Mob_FindPart(o->mob->id, D_08A294BC[1]);
        if (p != -1) func_088E4ED8(o->mob->id, p, 0, a);
    }
    if (b != -1) {
        p = Mob_FindPart(o->mob->id, D_08A294BC[0]);
        if (p != -1) func_088E4ED8(o->mob->id, p, 0, b);
    }
}
