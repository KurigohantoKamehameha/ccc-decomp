#include "game/layout.h"

struct Color { unsigned char r, g, b, a; int V() const { return *(const int *)this; } };
struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(float a, float b, float c) { x = a; y = b; z = c; } };
struct __attribute__((aligned(16))) P2 { float x, y; P2() { x = 0; y = 0; } };
struct S { char p[0x60]; Layout lay; char padC0[0x734]; int f7F4, f7F8[3], f804[3]; };
extern "C" {
extern const char D_089B1714[1], D_089B171C[1], D_089B1728[1], D_089B1734[1];
extern unsigned char D_08A2868C;
extern int D_08A28690;
void func_088554BC(void *, int, V *, Color *);
int Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, int, P2 *);
int Flag_Get(int);
void *func_08804A78(int, int, int *);
void func_08855DD8(int, int, int, int, int, int, int, int, void *, int, bool, int, int, int);
void func_08858180(S *s)
{
    V v(0, 0, 0);
    Color c;
    func_088554BC(&s->lay, 4, &v, &c);
    P2 a;
    Layout_GetPartPos(&s->lay, Layout_FindPart(&s->lay, D_089B1714), &a);
    P2 b;
    Layout_GetPartPos(&s->lay, Layout_FindPart(&s->lay, D_089B171C), &b);
    P2 d;
    Layout_GetPartPos(&s->lay, Layout_FindPart(&s->lay, D_089B1728), &d);
    P2 e;
    Layout_GetPartPos(&s->lay, Layout_FindPart(&s->lay, D_089B1734), &e);
    int top = s->f7F4[s->f7F8] - s->f7F4[s->f804];
    bool none = 1;
    for (int i = 0; i < 6; i++) {
        int count = 0;
        int col = c.a << 24 | 0xF0F0F0;
        if (s->f7F4[s->f804] == i)
            col = c.a << 24 | 0x48300D;
        if (Flag_Get(0x42))
            col = c.a << 24 | 0x969696;
        void *it = func_08804A78((int)((unsigned)top + i), 0, &count);
        if (it) {
            func_08855DD8(a.x, a.y, b.x, b.y, d.x, d.y, e.x, e.y, it, i, s->f7F4[s->f804] == i, count, col, *(int *)&c);
            none = 0;
        }
    }
    if (none) {
        D_08A2868C = 1;
        D_08A28690 = 0;
        D_08A28690 |= 0x10;
    }
}
}
