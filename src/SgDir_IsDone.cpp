#include "game/sg_dir_funcs.h"

extern "C" unsigned int g_SgDir;

int SgDir_IsDone(void)
{
    return g_SgDir < 1;
}
