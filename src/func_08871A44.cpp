extern "C" {
#include "game/layout.h"
}

struct M { int x; };
struct C { unsigned char st; };
struct S {
    char pad[0x50];
    Layout layout;
    M mB0;
    char pB4[0xC4 - 0xB4];
    C c;
};
extern "C" void func_089A00F0(M *, S *);
extern "C" int func_089A029C(M *, const char *);
extern "C" char D_089B2BC0[1];
extern "C" void Layout_Update(Layout *);
extern "C" void func_08871A04(void);

extern "C" void func_08871A44(S *s)
{
    M *m = &s->mB0;
    func_089A00F0(m, s);
    if (func_089A029C(m, D_089B2BC0) != 0) {
        Layout_Update(&s->layout);
    }
    C *c = &s->c;
    if (c->st == 1) func_08871A04();
}
