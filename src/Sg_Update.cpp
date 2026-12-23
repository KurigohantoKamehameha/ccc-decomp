#include "game/layout.h"

extern "C" {
void Layout_Update(void *);
}
extern "C" {
struct State { int a, b, c, d, e; unsigned char f, g, h, i; State() {} State(const State &o) { a = o.a; b = o.b; c = o.c; d = o.d; e = o.e; f = o.f; g = o.g; h = o.h; i = o.i; } };
struct Field { char p[0x800]; };
struct S { char p[0x50]; char l50[0x60], lB0[0x60], l110[0x60], l170[0x60], l1D0[0x60]; char f230[0x14]; State st; char f25C[4]; char ind[0x60]; char f2C0[0x20]; char f2E0[0x30]; char f310[0xAC0]; Field fields[5]; char q[0x110]; int f36E0; };
extern S *g_Sg;
void Sg_CallState(void *, S *);
void FadeRect_Update(void *);
void MenuIndicator_Update(void *);
int TextField_CalcHeight(void *, int);
int MenuInput_SelectUpDown(int *, int, int, unsigned char);
void Sg_SetParam(void *, State *);
void ScrollBar_ScrollUp(void *, int);
void ScrollBar_ScrollDown(void *, int);
void SgAsset_Update(void *);
void Sg_Close(void);
void Sg_Update(S *s)
{
    Sg_CallState(s->f230, s);
    FadeRect_Update(s->f2E0);
    Layout_Update(s->l50);
    Layout_Update(s->lB0);
    Layout_Update(s->l110);
    Layout_Update(s->l1D0);
    MenuIndicator_Update(s->ind);
    if (s->f36E0 == 1) {
        Layout_Update(s->l170);
        State st = s->st;
        if (st.e >= 0) {
            int h = TextField_CalcHeight((char *)s + st.e * 0x800 + 0xDD0, 0x1C) - 7;
            if (h < 0)
                h = 0;
            int r = MenuInput_SelectUpDown(&st.d, h, 0, 0);
            if (r) {
                Sg_SetParam(s->f230, &st);
                if (r == 1)
                    ScrollBar_ScrollUp(s->f310, 1);
                else if (r == 2)
                    ScrollBar_ScrollDown(s->f310, 1);
            }
        }
    }
    SgAsset_Update(s->f2C0);
    State st2 = g_Sg->st;
    if (st2.g == 1)
        Sg_Close();
}
}
