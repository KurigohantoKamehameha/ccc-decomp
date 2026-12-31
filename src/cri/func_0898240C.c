#include "game/addr.h"
struct Tables { int low, high; int lowCount, highCount; unsigned short align; };
struct Found { int id, size, extract; int f0C; long long offset; int f18; };
extern int D_08A2B7F8;
extern int func_089819A0(Addr, int, int);
extern long long func_08981AD8(struct Tables *, int, int, unsigned short);
extern int func_089864D0(Addr, int, int);
extern int func_089865BC(Addr, int, int);
extern unsigned func_089861C4(Addr);

int func_0898240C(struct Tables *tables, struct Found *found, int id)
{
    int low = func_089819A0(tables->low, id, tables->lowCount);
    int high = func_089819A0(tables->high, id, tables->highCount);
    found->id = id;
    if (low >= 0) {
        if (high != (int)0x80000000)
            high = -high;
        found->offset = func_08981AD8(tables, low, high, tables->align);
        found->size = func_089864D0(tables->low, low, 1);
        found->extract = func_089864D0(tables->low, low, 2);
        if (func_089861C4(tables->low) >= 4)
            found->f18 = func_089865BC(tables->low, low, 3);
        else
            found->f18 = 0;
    } else if (high >= 0) {
        if (low != (int)0x80000000)
            low = -low;
        found->offset = func_08981AD8(tables, low, high, tables->align);
        found->size = func_089865BC(tables->high, high, 1);
        found->extract = func_089865BC(tables->high, high, 2);
        if (func_089861C4(tables->high) >= 4)
            found->f18 = func_089865BC(tables->high, high, 3);
        else
            found->f18 = 0;
    } else {
        return 0;
    }
    if (found->size == 0)
        found->f18 = 0;
    else if (D_08A2B7F8 != 1)
        found->f18 = 0;
    return 1;
}
