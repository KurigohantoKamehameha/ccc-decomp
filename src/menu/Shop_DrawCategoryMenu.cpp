#include "game/screen_state.h"
#include "game/layout.h"
#include "game/shop.h"
#include "game/vec_copy.h"
#include "game/shop_funcs.h"
#include "game/chunk_funcs.h"
#include "game/layout_globals.h"

struct Color4 {
    int v;

    Color4() {}

    Color4(int x) { v = x; }
};

extern "C" {
extern const char s_shop_cgr_06[1], s_shop_cgr_08[1], s_shop_cgr_09_01[1];
extern const ScreenStateFunc Shop_UpdateCategoryMenu_method;
extern const char *g_ShopCategoryMenuFont00Part, *g_ShopCategoryMenuFont01Part, *g_ShopCategoryMenuFont02Part;
void Layout_DrawTextNamed(
    Layout *, const char *, const Size2 *, const char *, const Pos2 *, int, unsigned int, unsigned int, unsigned char);
void Layout_SetPartRgbNamed(Layout *, const char *, Color4);

inline void Item(Layout *lay, const char *const &name, const Size2 *size, const char *text, int on, const char *part)
{
    int color = on ? 0xFF48300D : -1;
    Pos2 p(0, 0);
    Layout_DrawTextNamed(lay, name, size, text, &p, 0, 3, color, 1);
    if (on)
        Layout_SetPartRgbNamed(lay, part, Color4(color));
}

void Shop_DrawCategoryMenu(Shop *shop)
{
    if (Shop_IsState(&shop->state, Shop_UpdateCategoryMenu_method)) {
        int *sel = ((int *)&shop->params);
        const char *text = (const char *)Chunk_Find(((char *)&shop->text), 3);
        if (text)
            Item(&shop->layout, g_ShopCategoryMenuFont00Part, (const Size2 *)&g_LayoutTextScale, text, sel[1] == 0,
                s_shop_cgr_06);
        text = (const char *)Chunk_Find(((char *)&shop->text), 4);
        if (text)
            Item(&shop->layout, g_ShopCategoryMenuFont01Part, (const Size2 *)&g_LayoutTextScale, text, sel[1] == 1,
                s_shop_cgr_08);
        text = (const char *)Chunk_Find(((char *)&shop->text), 2);
        if (text)
            Item(&shop->layout, g_ShopCategoryMenuFont02Part, (const Size2 *)&g_LayoutTextScale, text, sel[1] == 2,
                s_shop_cgr_09_01);
    }
}
}
