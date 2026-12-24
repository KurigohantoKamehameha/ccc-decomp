#include "game/sg_dir.h"

extern "C" SgDir *g_SgDir;

extern "C" void SgDir_Close(void)
{
    if (g_SgDir) {
        g_SgDir->done = 1;
        g_SgDir = 0;
    }
}
