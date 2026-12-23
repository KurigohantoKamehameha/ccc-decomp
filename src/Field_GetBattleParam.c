#include "game/funcs.h"
typedef struct S {
    int f0, f4;
    int a[4], b[4], c[4], d[4], e[4], f[4];
    int g, h;
    int i[3];
    int j[4];
} S;
S Field_GetBattleParam(void)
{
    S s;
    int p = Field_Get();
    int k;
    if (p == 0) {
        s.i[0] = 0;
        s.i[1] = 0;
        s.i[2] = 0;
        s.f0 = -1;
        s.f4 = 0;
        for (k = 0; k < 4; k++) {
            s.a[k] = -1;
            s.b[k] = -1;
            s.j[k] = 0;
            s.d[k] = -1;
            s.e[k] = 1;
            s.f[k] = -1;
            s.c[k] = 0;
        }
        s.g = 0x82;
        s.h = 0;
        return s;
    }
    return *(S *)(p + 0x160);
}
