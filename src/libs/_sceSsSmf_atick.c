#include "game/ref.h"

typedef struct { unsigned char f0; char a[8]; unsigned char f9; unsigned short fA; int fC; int f10, f14; char b[0x10]; unsigned f28; int f2C, f30, f34; } S;
extern int D_08AF4C9C; extern REF(S) D_08AF4CA0[0x80];
extern int func_0899C7D4(S *); extern void func_0899CAD8(S *);
int _sceSsSmf_atick(void)
{
    unsigned i; int r, m; S *p; unsigned step = (unsigned)(D_08AF4C9C * 1000000) / 44100;
    for (i = 0; i < 0x80; i++) {
        if (D_08AF4CA0[i] != 0 && D_08AF4CA0[i]->f0 == 1)
        while (1) {
            if (D_08AF4CA0[i]->f9) {
                func_0899CAD8(D_08AF4CA0[i]);
                { S *p = D_08AF4CA0[i]; { int t = p->f10 + p->f14; if (t < 0) t = 0; p->f28 += p->f34 * (t / p->fA); } }
            }
            p = D_08AF4CA0[i]; if (p->f28 < step) {
                r = func_0899C7D4(p); p = D_08AF4CA0[i]; if (p->f0 == 0) { p->f9 = 1; break; } p->f9 = 1; m = -1; if (r == m) return 0;
            } else { p->f28 -= step; p->f9 = 0; break; }
        }
    }
done:
    return 0;
}
