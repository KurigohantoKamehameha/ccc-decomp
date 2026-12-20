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
extern "C" void func_089A2804(M *, S *);
extern "C" int func_089A29B0(M *, const char *);
extern "C" char D_089B89B8[1];
extern "C" void Layout_Update(Layout *);
extern "C" void func_08897048(void);

extern "C" void func_08897088(S *s)
{
    M *m = &s->mB0;
    func_089A2804(m, s);
    if (func_089A29B0(m, D_089B89B8) != 0) {
        Layout_Update(&s->layout);
    }
    C *c = &s->c;
    if (c->st == 1) func_08897048();
}
