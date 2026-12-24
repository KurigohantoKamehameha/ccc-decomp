#include "game/sg_dir.h"
#include "game/sg_dir_funcs.h"

extern "C" SgDir *g_SgDir;

void SgDir_Close(void)
{
    if (g_SgDir) {
        g_SgDir->done = 1;
        g_SgDir = 0;
    }
}
