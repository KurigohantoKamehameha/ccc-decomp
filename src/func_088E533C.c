typedef struct E { char pad[0x60]; void *f60; char pad2[0x20]; int f84; char pad3[0x58]; } E;
typedef struct O { int pad; int f4; int pad8; E *fC; int pad10; void *f14; } O;
extern void *Mem_NewArray(int size);
extern void *memset(void *, int, unsigned int);
int func_088E533C(O *o)
{
    int i;
    if (o->f14) return 1;
    o->f14 = Mem_NewArray(o->fC->f84 * 4);
    if (o->f14 == 0) return 0;
    memset(o->f14, 0, o->fC->f84 * 4);
    o->fC->f60 = o->f14;
    for (i = 1; i < o->f4; i++) {
        o->fC[i].f60 = o->fC[0].f60;
    }
    return 1;
}
