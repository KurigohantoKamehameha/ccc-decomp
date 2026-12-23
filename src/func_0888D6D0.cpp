extern "C" {
#include "game/layout.h"
}

struct M { int x; };
struct S {
    char pad[0x50];
    Layout layout;
    M mB0;
    char pB4[0xD0 - 0xB4];
    unsigned char bD0;
};
extern "C" void Mission_CallState(M *, S *);
extern "C" int Mission_IsState(M *, const char *);
extern "C" char D_089B7D20[1];
extern "C" void Layout_Update(Layout *);
extern "C" void func_0888D6A0(void);

extern "C" void func_0888D6D0(S *s)
{
    M *m = &s->mB0;
    Mission_CallState(m, s);
    if (Mission_IsState(m, D_089B7D20)) Layout_Update(&s->layout);
    if (s->bD0 == 1) func_0888D6A0();
}
