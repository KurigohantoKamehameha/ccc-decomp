#include "game/layout.h"

struct __attribute__((aligned(16))) Pos { float x, y; Pos(float a, float b) : x(a), y(b) {} };
struct Color4 { int v; Color4() {} Color4(int x) { v = x; } };
extern "C" {
struct Size { float w, h; };
struct S { char p[0x240]; Layout lay; char pad2A0[0xA10]; char seq[0x14]; int sel[2]; char q[0x58]; char chunk[4]; };
extern const char Shop_UpdateTopMenu_method[1], s_shop_cgr_05[1], s_shop_cgr_07[1], s_shop_cgr_09_00[1];
extern const char *g_ShopTopMenuFont00Part, *g_ShopTopMenuFont01Part, *g_ShopTopMenuFont02Part;
extern Size g_LayoutTextScale;
int Shop_IsState(void *, const char *);
const char *Chunk_Find(void *, int);
void Layout_DrawTextNamed(Layout *, const char *, const Size *, const char *, const Pos *, int, unsigned int, unsigned int, unsigned char);
void Layout_SetPartRgbNamed(Layout *, const char *, Color4);
void Layout_SetPartColorNamed(Layout *, const char *, Color4);
inline void Item(Layout *lay, const char *const &name, const Size *size, const char *text, int on, const char *part)
{
    int color = on ? 0xFF48300D : -1;
    Pos p(0, 0);
    Layout_DrawTextNamed(lay, name, size, text, &p, 0, 3, color, 1);
    if (on) Layout_SetPartRgbNamed(lay, part, Color4(color));
}
inline void Item2(Layout *lay, const char *const &name, const Size *size, const char *text, int on, const char *part)
{
    int color = on ? 0xFF48300D : -1;
    Pos p(0, 0);
    Layout_DrawTextNamed(lay, name, size, text, &p, 0, 3, color, 1);
    if (on) Layout_SetPartColorNamed(lay, part, Color4(color));
}
void Shop_DrawTopMenu(S *s)
{
    if (Shop_IsState(s->seq, Shop_UpdateTopMenu_method)) {
        int *sel = s->sel;
        const char *text = Chunk_Find(s->chunk, 0);
        if (text)
            Item(&s->lay, g_ShopTopMenuFont00Part, &g_LayoutTextScale, text, sel[0] == 0, s_shop_cgr_05);
        text = Chunk_Find(s->chunk, 1);
        if (text)
            Item2(&s->lay, g_ShopTopMenuFont01Part, &g_LayoutTextScale, text, sel[0] == 1, s_shop_cgr_07);
        text = Chunk_Find(s->chunk, 2);
        if (text)
            Item2(&s->lay, g_ShopTopMenuFont02Part, &g_LayoutTextScale, text, sel[0] == 2, s_shop_cgr_09_00);
    }
}
}
