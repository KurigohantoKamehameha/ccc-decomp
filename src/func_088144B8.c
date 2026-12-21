typedef struct { int f0; void *obj; char p8[0x40]; int kind; char p4C[0x24]; int f70, f74, f78, f7C, f80, f84, f88, f8C, f90, f94, f98, f9C, fA0, fA4; unsigned char fA8, fA9, fAA, fAB; int fAC; unsigned char fB0, fB1; } E;
extern void *Chara_LoadModel(int, int, int, int, int, int, int, int, int, int, int, int, int, int, int);
extern void func_088157E4(E *);
extern void func_08815A38(E *);
extern void func_088145B8(E *);
void func_088144B8(E *e)
{
    e->obj = Chara_LoadModel(e->f74, e->f78, e->f7C, e->f80, e->f84, e->fA8, e->fA4, e->f90, e->f98, e->f88, e->f8C, e->fA9, e->fAA, e->fB0, e->fB1);
    switch (e->kind) {
    case 0:
    case 2:
        if (e->obj)
            func_088157E4(e);
        break;
    case 1:
    case 3:
        if (e->obj)
            func_08815A38(e);
        break;
    case 4:
        if (e->obj)
            func_088145B8(e);
        break;
    }
    e->fAB = 1;
    e->f70 = 3;
}
