#include "game/osioki.h"
#include "game/libc_funcs.h"
#include "game/osioki_paths_funcs.h"

void *OsiokiPaths_Ctor(void *p0Arg)
{
    OsiokiPaths *p0 = (OsiokiPaths *)p0Arg;
    p0->f1E0 = 0;
    p0->f1E1 = 0;
    memset(p0, 0, 0x1E0);
    return p0;
}
