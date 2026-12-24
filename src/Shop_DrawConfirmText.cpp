#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; int z, w; V() {} V(float a, float b) { x = a; y = b; } };
struct __attribute__((aligned(16))) VZ : V { VZ() { x = 0.0f; y = 0.0f; } };
union Color { int word; unsigned char rgba[4]; };
struct Surf { V pos; char p[0x10]; int color; char q[0x10]; int f34; char r[0x18]; };
struct Sel { char p[0x1C]; int f1C, f20; };
struct S { char p[0x2A0]; char lay[0x9C0]; Surf surf; char q[0x14]; Sel sel; char r[0x3C]; char fD24[4]; };
extern const char *D_08A29070, *D_08A29088, *D_08A29074, *D_08A29078, *D_08A2907C, *D_08A29080, *D_08A29084; extern V g_LayoutTextScale; extern float D_08B64FA0, D_08B654F0; extern int D_089BB8A4; extern const float D_089B85D8, D_089B85DC; extern int D_089BA4B8[1];
const char *Chunk_Find(void *, int); int Text_MeasureExpanded(const char *, int); void Layout_DrawTextNamed(Layout *, const char *, V *, const char *, V *, int, int, int, unsigned char); int Layout_FindPart(Layout *, const char *); void Layout_GetPartPos(Layout *, int, V *); Color Layout_GetPartColorNamed(Layout *, const char *); int Item_GetIconImage(int, int); void Surface_SetResource(Surf *, int);
void Number_DrawEx(int *, V *, V *, int, int, int, int, int, int, bool, int);
}
inline V DigitSize() { V r(D_089B85D8, D_089B85DC); return r; }
extern "C" void Shop_DrawConfirmText(S *s, int a, int b, int c, int d, int id, const char *extra)
{
    const char *text = Chunk_Find(s->fD24, id);
    V size;
    VZ p;
    p.x = -Text_MeasureExpanded(text, -1) * D_08B64FA0;
    Layout *l = (Layout *)s->lay;
    Layout_DrawTextNamed(l, D_08A29070, &g_LayoutTextScale, text, &p, 0, 3, -1, 0);
    if (extra) {
        V e;
        e.x = 0;
        const char *n = D_08A29088;
        e.y = 0;
        Layout_DrawTextNamed(l, n, &g_LayoutTextScale, extra, &e, 0, 3, -1, 0);
    }
    VZ r;
    Layout_GetPartPos(l, Layout_FindPart(l, D_08A29074), &r);
    Color cr = Layout_GetPartColorNamed(l, D_08A29074);
    s->surf.f34 &= ~D_089BB8A4;
    s->surf.pos = r;
    s->surf.color = cr.word;
    Sel *sel = &s->sel;
    Surface_SetResource(&s->surf, Item_GetIconImage(sel->f1C, sel->f20));
    VZ t;
    Layout_GetPartPos(l, Layout_FindPart(l, D_08A29078), &t);
    t.x += 8.0f;
    t.y += -2.0f;
    Color k = Layout_GetPartColorNamed(l, D_08A29078);
    Number_DrawEx(D_089BA4B8, &(size = DigitSize()), &t, a, 1, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(l, Layout_FindPart(l, D_08A2907C), &t);
    t.x += 8.0f;
    t.y += -2.0f;
    k = Layout_GetPartColorNamed(l, D_08A2907C);
    Number_DrawEx(D_089BA4B8, &(size = DigitSize()), &t, b, 1, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(l, Layout_FindPart(l, D_08A29080), &t);
    t.x -= D_08B654F0 * 7.0f + D_08B654F0;
    t.x -= 2.0f;
    t.y -= 2.0f;
    k = Layout_GetPartColorNamed(l, D_08A29080);
    Number_DrawEx(D_089BA4B8, &(size = DigitSize()), &t, c, 6, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(l, Layout_FindPart(l, D_08A29084), &t);
    t.x -= D_08B654F0 * 7.0f + D_08B654F0;
    t.x -= 2.0f;
    t.y -= 2.0f;
    k = Layout_GetPartColorNamed(l, D_08A29084);
    Number_DrawEx(D_089BA4B8, &(size = DigitSize()), &t, d, 6, 1, k.word, 1, 15, 0, 0);
}
