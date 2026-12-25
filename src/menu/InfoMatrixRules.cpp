#include "game/info_matrix_rules_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"

struct S1 {
    int f0;
};

void *InfoMatrixRules_Ctor(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    memset(p0, 0, 0x5EC);
    p0->f0 = -1;
    return p0;
}

void InfoMatrixRules_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
