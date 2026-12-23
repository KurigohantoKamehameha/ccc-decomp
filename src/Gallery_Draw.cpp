#include "game/layout.h"

struct PMF { int off; void *fn; };
struct __attribute__((aligned(16))) P2 { float x, y; P2() {} P2(float a, float b) : x(a), y(b) {} };
union Un { struct { unsigned char r, g, b, a; }; unsigned int v; };
struct Info { int a, b, c, d, e, f, g; bool h, i; Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g), h(o.h), i(o.i) {}
    int Index() const { return a * 2 + b; } };
struct Mgr { char p[0x114]; Info info; };
struct S { char p[0x50]; Layout layout; char fB0[0x50]; char state[0xC4]; char chunk[4]; };
extern "C" {
extern Mgr *D_08B64F94;
extern const PMF D_089B5350, D_089B5358, D_089B5360, D_089B5368, D_089B5370, D_089B5378, D_089B5380;
extern const char *const D_08A28980[6];
extern const char *D_08A2899C, *D_08A289A0;
extern float D_08B64FA0;
extern P2 g_LayoutTextScale;
bool Gallery_IsState(void *, const PMF &);
void Layout_SetPartAlphaNamed(Layout *, const char *, unsigned int);
void Layout_Draw(Layout *);
bool Gallery_IsEntryUnlocked(S *, int, int);
bool func_0887A35C(S *, int, int);
const char *Chunk_Find(void *, int);
void Layout_ShowPartNamed(Layout *, const char *, bool);
void Layout_DrawTextNamed(Layout *, const char *, const P2 *, const char *, const P2 *, int, unsigned int, unsigned int, unsigned char);
void Surface_Draw(void *);
}
extern "C" void Gallery_Draw(S *s)
{
    Info info(D_08B64F94->info);
    if (Gallery_IsState(s->state, D_089B5350) || Gallery_IsState(s->state, D_089B5358) || Gallery_IsState(s->state, D_089B5360) || Gallery_IsState(s->state, D_089B5368) || Gallery_IsState(s->state, D_089B5370) || Gallery_IsState(s->state, D_089B5378) || Gallery_IsState(s->state, D_089B5380)) {
        int id;
        if (info.h) {
            id = info.Index();
            for (unsigned int i = 0; i < 6; i++) {
                const char *n = D_08A28980[i];
                Un c;
                c.a = 0x80;
                if (i == id)
                    c.a = 0xFF;
                Layout_SetPartAlphaNamed(&s->layout, n, c.v);
            }
        } else {
            for (unsigned int j = 0; j < 6; j++) {
                Un c;
                c.a = 0x80;
                Layout_SetPartAlphaNamed(&s->layout, D_08A28980[j], c.v);
            }
        }
        Layout_Draw(&s->layout);
        int e = info.e;
        int idx = info.Index();
        id = 100;
        if (Gallery_IsEntryUnlocked(s, e, idx)) id = info.e * 6 + info.a * 2 + info.b;
        else if (func_0887A35C(s, e, idx)) id = 0x65;
        const char *text = Chunk_Find(s->chunk, id);
        if (text) {
            Layout_ShowPartNamed(&s->layout, D_08A2899C, true);
            Layout_DrawTextNamed(&s->layout, D_08A289A0, &g_LayoutTextScale, text, &P2(0.0f, D_08B64FA0 + 1.0f), 0, 3, 0xFFFFFFFF, 0);
        } else Layout_ShowPartNamed(&s->layout, D_08A2899C, false);
        if (Gallery_IsState(s->state, D_089B5370)) Surface_Draw(s->fB0);
    }
}
