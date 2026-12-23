typedef struct { int f0[6], f18[6]; unsigned char b30[6], b36[6], b3C[6], b42[6]; int f48, f4C, f50, f54, f58, f5C, f60[6], f78[6], f90, f94, f98, f9C, fA0, fA4, fA8, fAC, fB0, fB4, fB8, fBC; unsigned char fC0, fC1[6], fC7[9]; int fD0, fD4, fD8, fDC[6], fF4, fF8, fFC, f100, f104, f108; } Side;
Side *BattleSide_Ctor(Side *a)
{
    a->f48 = 0;
    a->f4C = 0;
    a->f50 = 0;
    a->f90 = a->f94 = a->f98 = a->f9C = a->fA0 = a->fA4 = a->fA8 = a->fAC = 0;
    a->f54 = 0;
    a->f58 = a->f5C = 0;
    a->fB4 = 0;
    int i = 0;
    a->fB0 = 0;
    for (; i < 6; i++) {
        a->f60[i] = 0;
        a->f78[i] = 0;
    }
    a->fB8 = 0;
    a->fBC = -1;
    a->fC0 = 0;
    a->fD0 = 0;
    a->fD4 = 0;
    a->fD8 = 0;
    a->fF4 = 0;
    a->fF8 = 0;
    a->fFC = -1;
    a->f100 = a->f104 = a->f108 = -1;
    for (i = 0; i <= 5; i++) {
        a->f0[i] = 0;
        a->f18[i] = 0;
        a->b30[i] = 0;
        a->b36[i] = 0;
        a->b3C[i] = 0;
        a->b42[i] = 0;
        a->fC1[i] = 0;
        a->fC7[i] = 0;
        a->fDC[i] = 0;
    }
    return a;
}
