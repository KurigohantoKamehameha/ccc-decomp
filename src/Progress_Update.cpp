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
extern "C" void Progress_CallState(M *, S *);
extern "C" int Progress_IsState(M *, const char *);
extern "C" char Progress_UpdateMain_method[1];
extern "C" void Layout_Update(Layout *);
extern "C" void Progress_Close(void);

extern "C" void Progress_Update(S *s)
{
    M *m = &s->mB0;
    Progress_CallState(m, s);
    if (Progress_IsState(m, Progress_UpdateMain_method) != 0) {
        Layout_Update(&s->layout);
    }
    C *c = &s->c;
    if (c->st == 1) Progress_Close();
}
