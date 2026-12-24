extern "C" {
#include "game/layout.h"
#include "game/sg_dir.h"
#include "game/layout_funcs.h"
#include "game/sg_dir_funcs.h"
}

extern "C" int SgDir_IsState(SgDir *, const char *);
extern "C" char SgDir_UpdateOpen_method[1], SgDir_UpdateMain_method[1], SgDir_UpdateClose_method[1];

void SgDir_Update(SgDir *dir)
{
    SgDir *m = ((SgDir *)&dir->state);
    SgDir_CallState(m, dir);
    if (SgDir_IsState(m, SgDir_UpdateOpen_method) || SgDir_IsState(m, SgDir_UpdateMain_method) ||
        SgDir_IsState(m, SgDir_UpdateClose_method))
        Layout_Update(&dir->layout);
    if (dir->finished == 1)
        SgDir_Close();
}
