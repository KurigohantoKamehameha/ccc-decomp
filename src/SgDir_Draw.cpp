#include "game/funcs.h"
#include "game/protos.h"
#include "game/sg_dir.h"

extern "C" void SgDir_Draw(SgDir *dir)
{
    Layout_Draw(((char *)&dir->layout));
}
