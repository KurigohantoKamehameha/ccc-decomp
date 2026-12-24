#include "game/sg_dir.h"
#include "game/sg_dir_funcs.h"
#include "game/sg_dir_globals.h"

void SgDir_Close(void)
{
    if (g_SgDir) {
        g_SgDir->done = 1;
        g_SgDir = 0;
    }
}
