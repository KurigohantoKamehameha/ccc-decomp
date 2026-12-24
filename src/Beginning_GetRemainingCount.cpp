#include "game/beginning_funcs.h"

extern "C" {
typedef struct T {
    int pad[3];
    int v[9];
} T;

int Beginning_GetRemainingCount(Beginning *self, int i)
{
    T t;
    int neg, r;
    t.v[0] = 999;
    t.v[1] = 0x80;
    t.v[2] = 0x40;
    t.v[3] = 0x20;
    t.v[4] = 0x10;
    t.v[5] = 8;
    t.v[6] = 4;
    t.v[7] = 2;
    t.v[8] = 1;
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
