#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/shop.h"
#include "game/number_funcs.h"
#include "game/surface_funcs.h"
#include "game/item_funcs.h"
#include "game/text_funcs.h"
#include "game/chunk_funcs.h"
#include "game/layout_funcs.h"
#include "game/shop_funcs.h"
#include "game/layout_globals.h"
#include "game/shop_globals.h"
#include "game/surface_globals.h"
#include "game/text_globals.h"
extern "C" {
struct __attribute__((aligned(16))) VZ : Pos2W {
    VZ()
    {
        x = 0.0f;
        y = 0.0f;
    }
};

struct Sel {
    char p[0x1C];
    int itemCategory, itemId;
};

extern const char *g_ShopFont04Part, *g_ShopFont05Part, *g_ShopItemIcon02Part, *g_ShopSharNo0100Part,
    *g_ShopSharNo0101Part, *g_ShopSharNo0104Part, *g_ShopSharNo0105Part;
void Layout_DrawTextNamed(Layout *, const char *, Pos2W *, const char *, Pos2W *, int, int, int, unsigned char);
}

inline Pos2W DigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void Shop_DrawConfirmText(Shop *shop, int val, int b, int c, int d, int id, const char *extra)
{
    const char *text = (const char *)Chunk_Find(((char *)&shop->text), id);
    Pos2W size;
    VZ p;
    p.x = -Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY;
    Layout *layout = (Layout *)((char *)&shop->listLayout);
    Layout_DrawTextNamed(layout, g_ShopFont04Part, (Pos2W *)&g_LayoutTextScale, text, &p, 0, 3, -1, 0);
    if (extra) {
        Pos2W e;
        e.x = 0;
        const char *n = g_ShopFont05Part;
        e.y = 0;
        Layout_DrawTextNamed(layout, n, (Pos2W *)&g_LayoutTextScale, extra, &e, 0, 3, -1, 0);
    }
    VZ r;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopItemIcon02Part), (Vec2 *)&r);
    LayoutColor cr = Layout_GetPartColorNamed(layout, g_ShopItemIcon02Part);
    shop->confirmIcon.flags &= ~g_SurfaceHidden;
    shop->confirmIcon.pos = r;
    shop->confirmIcon.color = cr.word;
    Sel *sel = ((Sel *)&shop->params);
    Surface_SetResource(&shop->confirmIcon, Item_GetIconImage(sel->itemCategory, sel->itemId));
    VZ t;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopSharNo0100Part), (Vec2 *)&t);
    t.x += 8.0f;
    t.y += -2.0f;
    LayoutColor k = Layout_GetPartColorNamed(layout, g_ShopSharNo0100Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, val, 1, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopSharNo0101Part), (Vec2 *)&t);
    t.x += 8.0f;
    t.y += -2.0f;
    k = Layout_GetPartColorNamed(layout, g_ShopSharNo0101Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, b, 1, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopSharNo0104Part), (Vec2 *)&t);
    t.x -= g_DigitWidth * 7.0f + g_DigitWidth;
    t.x -= 2.0f;
    t.y -= 2.0f;
    k = Layout_GetPartColorNamed(layout, g_ShopSharNo0104Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, c, 6, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopSharNo0105Part), (Vec2 *)&t);
    t.x -= g_DigitWidth * 7.0f + g_DigitWidth;
    t.x -= 2.0f;
    t.y -= 2.0f;
    k = Layout_GetPartColorNamed(layout, g_ShopSharNo0105Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, d, 6, 1, k.word, 1, 15, 0, 0);
}
