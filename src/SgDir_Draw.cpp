#include "game/sg_dir.h"
#include "game/layout_funcs.h"
#include "game/sg_dir_funcs.h"

void SgDir_Draw(SgDir *dir)
{
    Layout_Draw(&dir->layout);
}
