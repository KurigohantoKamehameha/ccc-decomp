extern "C" {
#include "game/layout.h"
}

struct M { int x; };
struct S {
    char pad[0x50];
    Layout layout;
    char padB0[0x140];
    M m1F0;
    char p1F4[0x21C - 0x1F4];
    unsigned char b21C;
};
extern "C" void SgDir_CallState(M *, S *);
extern "C" int SgDir_IsState(M *, const char *);
extern "C" char SgDir_UpdateOpen_method[1], SgDir_UpdateMain_method[1], SgDir_UpdateClose_method[1];
extern "C" void Layout_Update(Layout *);
extern "C" void SgDir_Close(void);

extern "C" void SgDir_Update(S *s)
{
    M *m = &s->m1F0;
    SgDir_CallState(m, s);
    if (SgDir_IsState(m, SgDir_UpdateOpen_method) || SgDir_IsState(m, SgDir_UpdateMain_method) || SgDir_IsState(m, SgDir_UpdateClose_method)) Layout_Update(&s->layout);
    if (s->b21C == 1) SgDir_Close();
}
