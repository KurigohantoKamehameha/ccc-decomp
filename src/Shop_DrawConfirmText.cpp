#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/shop.h"
#include "game/number_funcs.h"
#include "game/surface_funcs.h"
#include "game/item_funcs.h"
#include "game/selection_parts.h"
#include "game/text_funcs.h"
#include "game/chunk_funcs.h"
extern "C" {
struct __attribute__((aligned(16))) VZ : Pos2W {
    VZ()
    {
        x = 0.0f;
        y = 0.0f;
    }
};

union Color {
    int word;
    unsigned char rgba[4];
};

struct Sel {
    char p[0x1C];
    int itemCategory, itemId;
};

extern const char *g_ShopFont04Part, *g_ShopFont05Part, *g_ShopItemIcon02Part, *g_ShopSharNo0100Part,
    *g_ShopSharNo0101Part, *g_ShopSharNo0104Part, *g_ShopSharNo0105Part;
extern Pos2W g_LayoutTextScale;
extern float g_LayoutTextOffsetY, g_DigitWidth;
extern int g_SurfaceHidden;
extern const float g_SmallDigitWidth, D_089B85DC;
extern int g_ShopDigitImages[1];
void Layout_DrawTextNamed(Layout *, const char *, Pos2W *, const char *, Pos2W *, int, int, int, unsigned char);
void Layout_GetPartPos(Layout *, int, Pos2W *);
Color Layout_GetPartColorNamed(Layout *, const char *);
}

inline Pos2W DigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

extern "C" void Shop_DrawConfirmText(Shop *s, int val, int b, int c, int d, int id, const char *extra)
{
    const char *text = (const char *)Chunk_Find(((char *)&s->text), id);
    Pos2W size;
    VZ p;
    p.x = -Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY;
    Layout *l = (Layout *)((char *)&s->listLayout);
    Layout_DrawTextNamed(l, g_ShopFont04Part, &g_LayoutTextScale, text, &p, 0, 3, -1, 0);
    if (extra) {
        Pos2W e;
        e.x = 0;
        const char *n = g_ShopFont05Part;
        e.y = 0;
        Layout_DrawTextNamed(l, n, &g_LayoutTextScale, extra, &e, 0, 3, -1, 0);
    }
    VZ r;
    Layout_GetPartPos(l, Layout_FindPart(l, (int)g_ShopItemIcon02Part), &r);
    Color cr = Layout_GetPartColorNamed(l, g_ShopItemIcon02Part);
    s->confirmIcon.flags &= ~g_SurfaceHidden;
    s->confirmIcon.pos = r;
    s->confirmIcon.color = cr.word;
    Sel *sel = ((Sel *)&s->params);
    Surface_SetResource(&s->confirmIcon, Item_GetIconImage(sel->itemCategory, sel->itemId));
    VZ t;
    Layout_GetPartPos(l, Layout_FindPart(l, (int)g_ShopSharNo0100Part), &t);
    t.x += 8.0f;
    t.y += -2.0f;
    Color k = Layout_GetPartColorNamed(l, g_ShopSharNo0100Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, val, 1, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(l, Layout_FindPart(l, (int)g_ShopSharNo0101Part), &t);
    t.x += 8.0f;
    t.y += -2.0f;
    k = Layout_GetPartColorNamed(l, g_ShopSharNo0101Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, b, 1, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(l, Layout_FindPart(l, (int)g_ShopSharNo0104Part), &t);
    t.x -= g_DigitWidth * 7.0f + g_DigitWidth;
    t.x -= 2.0f;
    t.y -= 2.0f;
    k = Layout_GetPartColorNamed(l, g_ShopSharNo0104Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, c, 6, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(l, Layout_FindPart(l, (int)g_ShopSharNo0105Part), &t);
    t.x -= g_DigitWidth * 7.0f + g_DigitWidth;
    t.x -= 2.0f;
    t.y -= 2.0f;
    k = Layout_GetPartColorNamed(l, g_ShopSharNo0105Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, d, 6, 1, k.word, 1, 15, 0, 0);
}
