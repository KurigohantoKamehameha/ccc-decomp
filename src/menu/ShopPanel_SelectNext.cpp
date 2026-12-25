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

inline void Swap(Layout *l, const char *a, const char *b)
{
    int x = Layout_FindPart(l, a);
    int y = Layout_FindPart(l, b);
    Layout_BindSwapX(l, x, y);
}

void ShopPanel_SelectNext(Shop *shop)
{
    S *s = (S *)shop;
    S::Sub *q = &s->sub;
    int cur = q->cur;
    int nx = cur + 1;
    int next = 0;
    bool ok = nx < 3;
    Layout *l = (Layout *)s->lay;
    if (ok)
        next = nx;
    Layout_ResetParts(l);
    if (cur == 1) {
        Swap(l, (const char *)g_ShopBgParts[1], (const char *)g_ShopBgParts[next]);
        Swap(l, (const char *)g_ShopBgParts[0], (const char *)g_ShopBgParts[cur]);
        Swap(l, (const char *)g_ShopMenuFontParts[1], (const char *)g_ShopMenuFontParts[next]);
        Swap(l, (const char *)g_ShopMenuFontParts[0], (const char *)g_ShopMenuFontParts[cur]);
        Swap(l, g_ShopPanelParts[1], g_ShopPanelParts[next]);
        Swap(l, g_ShopPanelParts[0], g_ShopPanelParts[cur]);
    } else {
        Swap(l, (const char *)g_ShopBgParts[0], (const char *)g_ShopBgParts[cur]);
        Swap(l, (const char *)g_ShopBgParts[1], (const char *)g_ShopBgParts[next]);
        Swap(l, (const char *)g_ShopMenuFontParts[0], (const char *)g_ShopMenuFontParts[cur]);
        Swap(l, (const char *)g_ShopMenuFontParts[1], (const char *)g_ShopMenuFontParts[next]);
        Swap(l, g_ShopPanelParts[0], g_ShopPanelParts[cur]);
        Swap(l, g_ShopPanelParts[1], g_ShopPanelParts[next]);
    }
}
}
