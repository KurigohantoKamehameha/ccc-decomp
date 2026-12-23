extern "C" {
#include "game/layout.h"
}

struct M { int x; };
struct S {
    char pad[0x50];
    Layout layout;
    M mB0;
    char pB4[0xCC - 0xB4];
    unsigned char bD0;
};
extern "C" void PoemTask_CallState(M *, S *);
extern "C" int PoemTask_IsState(M *, const char *);
extern "C" char D_089BD5C8[1];
extern "C" void Layout_Update(Layout *);
extern "C" void Poem_Close(void);

extern "C" void PoemTask_Update(S *s)
{
    M *m = &s->mB0;
    PoemTask_CallState(m, s);
    if (PoemTask_IsState(m, D_089BD5C8)) Layout_Update(&s->layout);
    if (s->bD0 == 1) Poem_Close();
}
