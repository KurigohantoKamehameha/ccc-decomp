#include "game/sg_dir.h"

extern "C" void SgDir_Finish(SgDir *dir)
{
    dir->finished = 1;
}
