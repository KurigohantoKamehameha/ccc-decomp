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
extern "C" void Advice_CallState(M *, S *);
extern "C" int Advice_IsState(M *, const char *);
extern "C" char Advice_UpdateMotion_method[1];
extern "C" void Layout_Update(Layout *);
extern "C" void Advice_Close(void);

extern "C" void Advice_Update(S *s)
{
    M *m = &s->mB0;
    Advice_CallState(m, s);
    if (Advice_IsState(m, Advice_UpdateMotion_method) != 0) {
        Layout_Update(&s->layout);
    }
    C *c = &s->c;
    if (c->st == 1) Advice_Close();
}
