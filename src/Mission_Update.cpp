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
extern "C" char Mission_UpdateMotion_method[1];
extern "C" void Layout_Update(Layout *);
extern "C" void Mission_Close(void);

extern "C" void Mission_Update(S *s)
{
    M *m = &s->mB0;
    Mission_CallState(m, s);
    if (Mission_IsState(m, Mission_UpdateMotion_method)) Layout_Update(&s->layout);
    if (s->bD0 == 1) Mission_Close();
}
