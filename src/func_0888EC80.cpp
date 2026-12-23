#include "game/layout.h"

extern "C" {
struct F { char p[0x29]; unsigned char done; bool Done() { return done; } };
struct S { char p0[0x60]; char a[8]; int cur; char p6c[0x54]; char c0[0x130]; char f1F0[0xB8]; char f2A8[0x14]; F f2BC; };
void NameEntry_CallState(void *, S *); void func_088928D4(S *); void func_08892DA4(S *);
int NameEntry_IsState(void *, const char *); void NameEntry_SetDefaultNames(S *);
void Layout_ShowPartNamed(void *, const char *, int); void Layout_Update(void *); void func_08874300(void *); void func_0889CC00(void *);
void func_0888EC3C(void);
extern const char D_089B7FA8[1], D_089B7FB0[1], D_089B8354[1];
inline bool Done(F *f) { return f->done; }
void func_0888EC80(S *s)
{
    NameEntry_CallState(s->f2A8, s);
    func_088928D4(s);
    func_08892DA4(s);
    int show = 0;
    if (NameEntry_IsState(s->f2A8, D_089B7FA8) || NameEntry_IsState(s->f2A8, D_089B7FB0)) {
        NameEntry_SetDefaultNames(s);
        if (s->cur != 14)
            show = 1;
    }
    Layout_ShowPartNamed(s->a, D_089B8354, show);
    Layout_Update(s->a);
    func_08874300(s->c0);
    func_0889CC00(s->f1F0);
    F *f = &s->f2BC;
    if (f->done)
        func_0888EC3C();
}
}
