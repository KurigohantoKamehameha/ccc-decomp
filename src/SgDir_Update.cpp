extern "C" {
#include "game/layout.h"
#include "game/sg_dir.h"
}



extern "C" void SgDir_CallState(SgDir *, SgDir *);
extern "C" int SgDir_IsState(SgDir *, const char *);
extern "C" char SgDir_UpdateOpen_method[1], SgDir_UpdateMain_method[1], SgDir_UpdateClose_method[1];
extern "C" void Layout_Update(Layout *);
extern "C" void SgDir_Close(void);

extern "C" void SgDir_Update(SgDir *s)
{
    SgDir *m = ((SgDir *)&s->state);
    SgDir_CallState(m, s);
    if (SgDir_IsState(m, SgDir_UpdateOpen_method) || SgDir_IsState(m, SgDir_UpdateMain_method) || SgDir_IsState(m, SgDir_UpdateClose_method)) Layout_Update(&s->layout);
    if (s->finished == 1) SgDir_Close();
}
