#include "game/layout.h"
#include "game/shop_panel_funcs.h"
#include "game/shop_panel_globals.h"
#include "game/selection_parts.h"

extern "C" {
struct S {
    char p[0x240];
    char lay[0xA84];

    struct Sub {
        int a, cur;
    } sub;
};

void Layout_ResetParts(Layout *);
int Layout_FindPart(Layout *, const char *);
void Layout_BindSwapX(Layout *, int, int);

inline void Swap(Layout *layout, const char *a, const char *b)
{
    int x = Layout_FindPart(layout, a);
    int y = Layout_FindPart(layout, b);
    Layout_BindSwapX(layout, x, y);
}

void ShopPanel_SelectNext(Shop *shop)
{
    S *s = (S *)shop;
    S::Sub *sub = &s->sub;
    int cur = sub->cur;
    int nx = cur + 1;
    int next = 0;
    bool ok = nx < 3;
    Layout *layout = (Layout *)s->lay;
    if (ok)
        next = nx;
    Layout_ResetParts(layout);
    if (cur == 1) {
        Swap(layout, (const char *)g_ShopBgParts[1], (const char *)g_ShopBgParts[next]);
        Swap(layout, (const char *)g_ShopBgParts[0], (const char *)g_ShopBgParts[cur]);
        Swap(layout, (const char *)g_ShopMenuFontParts[1], (const char *)g_ShopMenuFontParts[next]);
        Swap(layout, (const char *)g_ShopMenuFontParts[0], (const char *)g_ShopMenuFontParts[cur]);
        Swap(layout, g_ShopPanelParts[1], g_ShopPanelParts[next]);
        Swap(layout, g_ShopPanelParts[0], g_ShopPanelParts[cur]);
    } else {
        Swap(layout, (const char *)g_ShopBgParts[0], (const char *)g_ShopBgParts[cur]);
        Swap(layout, (const char *)g_ShopBgParts[1], (const char *)g_ShopBgParts[next]);
        Swap(layout, (const char *)g_ShopMenuFontParts[0], (const char *)g_ShopMenuFontParts[cur]);
        Swap(layout, (const char *)g_ShopMenuFontParts[1], (const char *)g_ShopMenuFontParts[next]);
        Swap(layout, g_ShopPanelParts[0], g_ShopPanelParts[cur]);
        Swap(layout, g_ShopPanelParts[1], g_ShopPanelParts[next]);
    }
}
}
