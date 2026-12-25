#include "game/libc_funcs.h"
#include "game/osioki_paths_funcs.h"

struct S1 {
    char pad0[0x1E0];
    unsigned char f1E0;
    unsigned char f1E1;
};

void *OsiokiPaths_Ctor(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->f1E0 = 0;
    p0->f1E1 = 0;
    memset(p0, 0, 0x1E0);
    return p0;
}
