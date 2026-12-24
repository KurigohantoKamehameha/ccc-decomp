#include "game/layout.h"

struct __attribute__((aligned(16))) P2 { float x, y; P2() {} P2(float a, float b) { x = a; y = b; } };
union Color { struct { unsigned char r, g, b, a; }; int v; };
struct Surface { P2 pos; char p[0x10]; union { int col; Color c; }; int layer, priority, image, f30, flags; void Show(); void SetCol(Color k) { col = k.v; } void SetCol2(const Color &k) { col = k.v; } void SetC(Color k) { c = k; } void SetCR(const Color &k) { c = k; } void SetCP(const Color *k) { c = *k; } void SetPos(const P2 &p) { pos = p; } void SetPos2(P2 p) { pos = p; } };
struct S { char p[0xB0]; Layout lB0; char pad110[0x17FC]; char texts[0x234]; float pulse; };
extern "C" {
extern int D_08A2D960, D_08A2D964, D_08A2D968, D_08A2D96C, D_08A2D970;
extern P2 D_08A2D980, D_08A2D990, D_08A2D9A0, D_08A2D9B0, D_08A2D9C0;
extern float g_DefaultTextSize;
extern int g_SurfaceHidden;
int Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, int, P2 *);
Color Layout_GetPartColorNamed(Layout *, const char *);
void Text_DrawFormattedVec(P2 *, P2 *, P2 *, const char *, int, Color, int, int, int);
}
inline void Surface::Show() { flags &= ~g_SurfaceHidden; }
extern "C" P2 func_089986A8(const P2 &, const P2 &);
inline P2 operator+(const P2 &a, const P2 &b) { return func_089986A8(a, b); }
inline P2 &operator+=(P2 &a, const P2 &b) { a = a + b; return a; }
extern "C" void InfoMatrix_DrawEntry(S *s, const char *text1, const char *text2, const char *part1, const char *part2, const char *part3, const P2 &off1, const P2 &off2, const P2 &off3, int unused, Surface *surf, bool icon, bool sel)
{
    if (!D_08A2D960)
    {
        D_08A2D960 = 1;
        D_08A2D980.x = 1.0f;
        D_08A2D980.y = 1.0f;
    }
    if (!D_08A2D964)
    {
        D_08A2D964 = 1;
        D_08A2D990.x = 0.9f;
        D_08A2D990.y = 0.9f;
    }
    if (!D_08A2D968)
    {
        D_08A2D968 = 1;
        float w = g_DefaultTextSize;
        float h = 4.0f + w;
        D_08A2D9A0.x = w;
        D_08A2D9A0.y = h;
    }
    if (!D_08A2D96C)
    {
        D_08A2D96C = 1;
        float w = D_08A2D9A0.x * D_08A2D990.x;
        float h = D_08A2D9A0.y - 3.0f;
        D_08A2D9B0.x = w;
        D_08A2D9B0.y = h;
    }
    if (!D_08A2D970)
    {
        D_08A2D970 = 1;
        float w = g_DefaultTextSize;
        float h = 12.0f + w;
        D_08A2D9C0.x = w;
        D_08A2D9C0.y = h;
    }
    if (text1 && text2 && part1 && part2 && part3)
    {
        P2 pos(0.0f, 0.0f);
        Color c;
        Layout_GetPartPos(&s->lB0, Layout_FindPart(&s->lB0, part1), &pos);
        pos += off1;
        pos.x -= 8.0f;
        pos.y -= 1.0f;
        c = Layout_GetPartColorNamed(&s->lB0, part1);
        if (sel)
        {
            c.r = 13;
            c.g = 48;
            c.b = 72;
        }
        else
        {
            c.r = 240;
            c.g = 240;
            c.b = 240;
        }
        Text_DrawFormattedVec(&pos, &D_08A2D980, &D_08A2D9A0, text1, 28, c, 1, 14, 0);
        if (icon)
        {
            Layout_GetPartPos(&s->lB0, Layout_FindPart(&s->lB0, part3), &pos);
            pos += off3;
            c = Layout_GetPartColorNamed(&s->lB0, part3); surf->Show(); surf->pos = pos; if (c.a >= 255) c.a = (int)s->pulse; surf->SetCol2(c);
        }
        Layout_GetPartPos(&s->lB0, Layout_FindPart(&s->lB0, part2), &pos);
        pos += off2;
        pos.x -= 8.0f;
        c = Layout_GetPartColorNamed(&s->lB0, part2);
        if (sel)
        {
            c.r = 13;
            c.g = 48;
            c.b = 72;
        }
        else
        {
            c.r = 240;
            c.g = 240;
            c.b = 240;
        }
        if (s->texts)
            Text_DrawFormattedVec(&pos, &D_08A2D990, &D_08A2D9B0, text2, 16, c, 1, 14, 0);
    }
}
