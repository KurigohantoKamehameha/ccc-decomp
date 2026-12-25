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
extern const char s_shop_cgr_05[1], s_shop_cgr_07[1], s_shop_cgr_09_00[1];
extern const ScreenStateFunc Shop_UpdateTopMenu_method;
extern const char *g_ShopTopMenuFont00Part, *g_ShopTopMenuFont01Part, *g_ShopTopMenuFont02Part;
void Layout_DrawTextNamed(
    Layout *, const char *, const Size2 *, const char *, const Pos2 *, int, unsigned int, unsigned int, unsigned char);
void Layout_SetPartRgbNamed(Layout *, const char *, Color4);
void Layout_SetPartColorNamed(Layout *, const char *, Color4);

inline void Item(Layout *lay, const char *const &name, const Size2 *size, const char *text, int on, const char *part)
{
    int color = on ? 0xFF48300D : -1;
    Pos2 p(0, 0);
    Layout_DrawTextNamed(lay, name, size, text, &p, 0, 3, color, 1);
    if (on)
        Layout_SetPartRgbNamed(lay, part, Color4(color));
}

inline void Item2(Layout *lay, const char *const &name, const Size2 *size, const char *text, int on, const char *part)
{
    int color = on ? 0xFF48300D : -1;
    Pos2 p(0, 0);
    Layout_DrawTextNamed(lay, name, size, text, &p, 0, 3, color, 1);
    if (on)
        Layout_SetPartColorNamed(lay, part, Color4(color));
}

void Shop_DrawTopMenu(Shop *shop)
{
    if (Shop_IsState(&shop->state, Shop_UpdateTopMenu_method)) {
        int *sel = ((int *)&shop->params);
        const char *text = (const char *)Chunk_Find(((char *)&shop->text), 0);
        if (text)
            Item(&shop->layout, g_ShopTopMenuFont00Part, (const Size2 *)&g_LayoutTextScale, text, sel[0] == 0,
                s_shop_cgr_05);
        text = (const char *)Chunk_Find(((char *)&shop->text), 1);
        if (text)
            Item2(&shop->layout, g_ShopTopMenuFont01Part, (const Size2 *)&g_LayoutTextScale, text, sel[0] == 1,
                s_shop_cgr_07);
        text = (const char *)Chunk_Find(((char *)&shop->text), 2);
        if (text)
            Item2(&shop->layout, g_ShopTopMenuFont02Part, (const Size2 *)&g_LayoutTextScale, text, sel[0] == 2,
                s_shop_cgr_09_00);
    }
}
}
