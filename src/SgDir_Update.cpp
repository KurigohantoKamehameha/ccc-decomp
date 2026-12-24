extern "C" {
#include "game/layout.h"
#include "game/sg_dir.h"
}

extern "C" void SgDir_CallState(SgDir *, SgDir *);
extern "C" int SgDir_IsState(SgDir *, const char *);
extern "C" char SgDir_UpdateOpen_method[1], SgDir_UpdateMain_method[1], SgDir_UpdateClose_method[1];
extern "C" void Layout_Update(Layout *);
extern "C" void SgDir_Close(void);

extern "C" void SgDir_Update(SgDir *dir)
{
    SgDir *m = ((SgDir *)&dir->state);
    SgDir_CallState(m, dir);
    if (SgDir_IsState(m, SgDir_UpdateOpen_method) || SgDir_IsState(m, SgDir_UpdateMain_method) ||
        SgDir_IsState(m, SgDir_UpdateClose_method))
        Layout_Update(&dir->layout);
    if (dir->finished == 1)
        SgDir_Close();
}
