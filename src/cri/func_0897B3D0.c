#include "game/addr.h"

extern const char D_08A23A88[];
extern int func_089848EC(int, const char *);
extern int func_0897B460(Addr, Addr, long long, int, Addr, int);

int func_0897B3D0(int a0, long long start, long long size, Addr a6, long long offset)
{
    int big = size > 0x7FFFFFFF;
    int far = offset > 0x7FFFFFFF;
    if (big || far) {
        func_089848EC(0, D_08A23A88);
        return -2;
    }
    return func_0897B460(a0, a6, start, size, a6, offset);
}
