#include "game/funcs.h"
typedef struct X { char pad[0x190]; int f190; int f194; int f198; } X;
typedef struct Y { char pad[0x88]; X *f88; } Y;
typedef struct Sub { char pad[0xD4]; Y *fD4; } Sub;
typedef struct P { char pad[0x50]; Sub sub; } P;
typedef struct F { char pad[0x78]; P *f78; } F;
int FieldScreen_IsFieldFadeDone(void)
{
    F *f = Field_Get();
    P *p;
    Sub *s;
    if (f == 0) return 1;
    p = f->f78;
    if (p == 0) return 1;
    s = &p->sub;
    if (s) {
        X *x = s->fD4->f88;
        if (x->f190 & 1) return x->f194 == x->f198 << 8;
    }
    return 1;
}
