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
extern "C" char D_089B9F18[1], D_089B9F20[1], D_089B9F28[1];
extern "C" void Layout_Update(Layout *);
extern "C" void func_088A36F0(void);

extern "C" void func_088A3720(S *s)
{
    M *m = &s->m1F0;
    SgDir_CallState(m, s);
    if (SgDir_IsState(m, D_089B9F18) || SgDir_IsState(m, D_089B9F20) || SgDir_IsState(m, D_089B9F28)) Layout_Update(&s->layout);
    if (s->b21C == 1) func_088A36F0();
}
