extern "C" {
#include "game/layout.h"
}

struct M { int x; };
struct C4 { int x; unsigned char b4; };
struct S {
    char pad[0x50];
    Layout layout;
    M mB0;
    char pB4[0xC4 - 0xB4];
    C4 c;
    char pCC[0xE0 - 0xCC];
    M mE0;
};
extern "C" void SvtSelect_CallState(M *, S *);
extern "C" void Layout_Update(Layout *);
extern "C" void PopupDialog_Update(M *);
extern "C" void SvtSelect_Close(void);

extern "C" void SvtSelect_Update(S *s)
{
    SvtSelect_CallState(&s->mB0, s);
    Layout_Update(&s->layout);
    PopupDialog_Update(&s->mE0);
    C4 *c = &s->c;
    if (c->b4 == 1) SvtSelect_Close();
}
