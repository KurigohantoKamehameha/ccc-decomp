#include "game/battle_mem_funcs.h"

struct Pool {
    unsigned int base, size, used;

    inline unsigned int Get(unsigned int want)
    {
        if (want == 0)
            return 0;
        unsigned int end = used + want;
        if (end >= size)
            return 0;
        unsigned int r = base + used;
        used = end;
        return r;
    }
};

extern "C" Pool g_BattleMem;

unsigned int BattleMem_New(unsigned int size, unsigned int align)
{
    unsigned int want = (align + size - 1) & ~(align - 1);
    if (g_BattleMem.base == 0) {
        unsigned int r = 0;
        return r;
    }
    return g_BattleMem.Get(want);
}
