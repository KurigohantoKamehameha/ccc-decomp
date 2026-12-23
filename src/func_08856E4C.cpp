#include "game/battle.h"
#include "game/layout.h"

struct BarData { int a, b, c, d; float e, f, g, h, i, j; int k, l, m, n, o, p; };
struct Bar;
extern "C" void func_0889C980(void *, int);
extern "C" void func_0889CE90(BarData *, const BarData *);
struct Bar : BarData { ~Bar() { func_0889C980(this, 2); } Bar() {} void Set(const BarData *p) { BarData r; func_0889CE90(&r, p); *(BarData *)this = r; } Bar(const BarData &o) { *(BarData *)this = o; } };
struct Mark { unsigned char on; int v; };
struct S { char p[0x60]; Layout lay; char padC0[0x70C]; unsigned char f7CC; char p1[7]; float f7D4; char p2[0x14]; int f7EC; char p3[4]; int f7F4, f7F8[3], f804[3], f810; char p4[0xAC]; Mark f8C0[2]; char p5[0xB0]; BarData bar; char p6[0x50]; BarData bars[3]; };

extern "C" {
extern void *g_Sound;
extern unsigned char D_08A2868C, D_08A286B0;
void Layout_PlayMotion(Layout *, int, int, int);
void Sound_PlaySeIndex(void *, int, bool, bool, int, int);
int func_08855420(void *);
void func_0889CAA4(BarData *, float, float, int, int, float, int, int);
void func_0889CE90(BarData *, const BarData *);
inline void Play(int id, bool ch) { Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40); }
void func_08856E4C(S *s, bool on)
{
    if (on) {
        Layout_PlayMotion(&s->lay, 6, 1, 0);
        s->f7EC |= 1;
        Play(0x1E, 1);
        int n = func_08855420(0);
        func_0889CAA4(&s->bar, 126.0f, n * 21, 0xFF92C928, 0xFF293E00, n, 0, 14);
        BarData t, r;
        func_0889CE90(&r, &s->bar);
        t = r;
        s->bars[0] = t;
        func_0889C980(&t, 2);
        s->f7F4 = 0;
    } else {
        s->f7EC &= ~1;
        D_08A2868C = 0;
        if (D_08A286B0) {
            Battle *b = Battle_Get();
            if (b) {
                int i = b->actionIdx - 1;
                s->f8C0[i].on = 1;
                s->f8C0[i].v = 0;
            }
        }
        D_08A286B0 = 0;
        s->f7F4 = 0;
    }
    for (int i = 0; i < 3; i++) {
        s->f804[i] = 0;
        s->f7F8[i] = 0;
    }
    s->f810 = 0;
    s->f7CC = 0;
    s->f7D4 = 0;
}
}
