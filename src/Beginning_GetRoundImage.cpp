#include "game/beginning_funcs.h"

extern "C" {
typedef struct T {
    int pad[3];
    int v[8];
} T;

int Beginning_GetRoundImage(Beginning *self, int i)
{
    T t;
    int neg, r;
    t.v[0] = 0x10B0001;
    t.v[1] = 0x10B0002;
    t.v[2] = 0x10B0003;
    t.v[3] = 0x10B0004;
    t.v[4] = 0x10B0005;
    t.v[5] = 0x10B0006;
    t.v[6] = 0x10B0007;
    t.v[7] = 0x10B0008;
    neg = i < 0;
    r = 0;
    if (!neg) {
        r = i;
        if ((7 < r) != 0)
            r = 7;
    }
    return t.v[r];
}
}
