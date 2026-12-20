#include "game/funcs.h"
#include "game/protos.h"
typedef struct M { float m[16]; } M;
typedef struct E { char p[0xD4]; signed char flags; } E;
typedef struct D { unsigned char c[4]; } D;
typedef struct O { char p[0x1A4]; void *spr; char q[0x23D - 0x1A8]; signed char f23D; short f23E; } O;
D *func_0894D8E0(short);
M *func_089407B4(M *);
void func_08941748(E *, float, unsigned char *);
void func_089482F0(void *, unsigned char);
int func_08948BEC(O *o, E *e, M *m)
{
    if ((e->flags & 0x40) || (e->flags & 0x80)) {
        D *d = func_0894D8E0(o->f23E);
        M w, v;
        Vfpu_Mat4Mul(&w, func_089407B4(&v), m);
        func_08941748(e, w.m[14], &d->c[3]);
        if (d->c[3] == 0) {
            if (o->spr) func_089482F0(o->spr, 0);
            return 0;
        }
    }
    if (o->spr) func_089482F0(o->spr, (unsigned int)(o->f23D & 8) >> 3);
    return 1;
}
