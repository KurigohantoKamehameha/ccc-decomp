#include "game/layout.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; int z, w; V() {} V(float a, float b) { x = a; y = b; } };
struct __attribute__((aligned(16))) VZ : V { VZ() { x = 0.0f; y = 0.0f; } };
union Color { int word; unsigned char rgba[4]; };
struct Surf { V pos; char p[0x10]; int color; char q[0x10]; int flags; char r[0x18]; };
struct Sel { char p[0x1C]; int itemCategory, itemId; };
struct S { char p[0x2A0]; char lay[0x9C0]; Surf surf; char q[0x14]; Sel sel; char r[0x3C]; char text[4]; };
extern const char *g_ShopFont04Part, *g_ShopFont05Part, *g_ShopItemIcon02Part, *g_ShopSharNo0100Part, *g_ShopSharNo0101Part, *g_ShopSharNo0104Part, *g_ShopSharNo0105Part; extern V g_LayoutTextScale; extern float g_LayoutTextOffsetY, g_DigitWidth; extern int g_SurfaceHidden; extern const float g_SmallDigitWidth, D_089B85DC; extern int g_ShopDigitImages[1];
const char *Chunk_Find(void *, int); int Text_MeasureExpanded(const char *, int); void Layout_DrawTextNamed(Layout *, const char *, V *, const char *, V *, int, int, int, unsigned char); int Layout_FindPart(Layout *, const char *); void Layout_GetPartPos(Layout *, int, V *); Color Layout_GetPartColorNamed(Layout *, const char *); int Item_GetIconImage(int, int); void Surface_SetResource(Surf *, int);
void Number_DrawEx(int *, V *, V *, int, int, int, int, int, int, bool, int);
}
inline V DigitSize() { V r(g_SmallDigitWidth, D_089B85DC); return r; }
extern "C" void Shop_DrawConfirmText(S *s, int val, int b, int c, int d, int id, const char *extra)
{
    const char *text = Chunk_Find(s->text, id);
    V size;
    VZ p;
    p.x = -Text_MeasureExpanded(text, -1) * g_LayoutTextOffsetY;
    Layout *l = (Layout *)s->lay;
    Layout_DrawTextNamed(l, g_ShopFont04Part, &g_LayoutTextScale, text, &p, 0, 3, -1, 0);
    if (extra) {
        V e;
        e.x = 0;
        const char *n = g_ShopFont05Part;
        e.y = 0;
        Layout_DrawTextNamed(l, n, &g_LayoutTextScale, extra, &e, 0, 3, -1, 0);
    }
    VZ r;
    Layout_GetPartPos(l, Layout_FindPart(l, g_ShopItemIcon02Part), &r);
    Color cr = Layout_GetPartColorNamed(l, g_ShopItemIcon02Part);
    s->surf.flags &= ~g_SurfaceHidden;
    s->surf.pos = r;
    s->surf.color = cr.word;
    Sel *sel = &s->sel;
    Surface_SetResource(&s->surf, Item_GetIconImage(sel->itemCategory, sel->itemId));
    VZ t;
    Layout_GetPartPos(l, Layout_FindPart(l, g_ShopSharNo0100Part), &t);
    t.x += 8.0f;
    t.y += -2.0f;
    Color k = Layout_GetPartColorNamed(l, g_ShopSharNo0100Part);
    Number_DrawEx(g_ShopDigitImages, &(size = DigitSize()), &t, val, 1, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(l, Layout_FindPart(l, g_ShopSharNo0101Part), &t);
    t.x += 8.0f;
    t.y += -2.0f;
    k = Layout_GetPartColorNamed(l, g_ShopSharNo0101Part);
    Number_DrawEx(g_ShopDigitImages, &(size = DigitSize()), &t, b, 1, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(l, Layout_FindPart(l, g_ShopSharNo0104Part), &t);
    t.x -= g_DigitWidth * 7.0f + g_DigitWidth;
    t.x -= 2.0f;
    t.y -= 2.0f;
    k = Layout_GetPartColorNamed(l, g_ShopSharNo0104Part);
    Number_DrawEx(g_ShopDigitImages, &(size = DigitSize()), &t, c, 6, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(l, Layout_FindPart(l, g_ShopSharNo0105Part), &t);
    t.x -= g_DigitWidth * 7.0f + g_DigitWidth;
    t.x -= 2.0f;
    t.y -= 2.0f;
    k = Layout_GetPartColorNamed(l, g_ShopSharNo0105Part);
    Number_DrawEx(g_ShopDigitImages, &(size = DigitSize()), &t, d, 6, 1, k.word, 1, 15, 0, 0);
}
