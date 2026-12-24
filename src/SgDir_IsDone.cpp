#include "game/sg_dir_funcs.h"
#include "game/sg_dir_globals.h"

int SgDir_IsDone(void)
{
    return (*(unsigned int *)&g_SgDir) < 1;
}
