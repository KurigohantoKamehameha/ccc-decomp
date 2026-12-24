#include "game/screen_state.h"
extern "C" {
#include "game/layout.h"
#include "game/sg_dir.h"
#include "game/layout_funcs.h"
#include "game/sg_dir_funcs.h"
}

extern "C" const ScreenStateFunc SgDir_UpdateOpen_method;
extern "C" const ScreenStateFunc SgDir_UpdateMain_method;
extern "C" const ScreenStateFunc SgDir_UpdateClose_method;

void SgDir_Update(SgDir *dir)
{
    SgDir *m = ((SgDir *)&dir->state);
    SgDir_CallState(m, dir);
    if (SgDir_IsState((ScreenState *)m, SgDir_UpdateOpen_method) ||
        SgDir_IsState((ScreenState *)m, SgDir_UpdateMain_method) ||
        SgDir_IsState((ScreenState *)m, SgDir_UpdateClose_method))
        Layout_Update(&dir->layout);
    if (dir->finished == 1)
        SgDir_Close();
}
