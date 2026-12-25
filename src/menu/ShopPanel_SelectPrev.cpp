#include "game/selection_parts.h"
#include "game/shop_panel_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
extern int g_ShopPanelParts[3];

typedef struct Slots {
    int first, current;
} Slots;

typedef union Panel {
    SelectScreen screen;

    struct {
        char pad[0xCC4];
        Slots slots;
    } data;
} Panel;

void ShopPanel_SelectPrev(Shop *shop)
{
    Panel *panel = (Panel *)shop;
    Slots *slots = &panel->data.slots;
    int current = slots->current;
    int next = 2;
    int candidate = current - 1;
    if (candidate >= 0)
        next = candidate;
    Layout_ResetParts((Layout *)panel->screen.layout);
    if (current == 2) {
        BindPart(&panel->screen, g_ShopBgParts, 1, current);
        BindPart(&panel->screen, g_ShopBgParts, 0, next);
        BindPart(&panel->screen, g_ShopMenuFontParts, 1, current);
        BindPart(&panel->screen, g_ShopMenuFontParts, 0, next);
        BindPart(&panel->screen, g_ShopPanelParts, 1, current);
        BindPart(&panel->screen, g_ShopPanelParts, 0, next);
    } else {
        BindPart(&panel->screen, g_ShopBgParts, 0, next);
        BindPart(&panel->screen, g_ShopBgParts, 1, current);
        BindPart(&panel->screen, g_ShopMenuFontParts, 0, next);
        BindPart(&panel->screen, g_ShopMenuFontParts, 1, current);
        BindPart(&panel->screen, g_ShopPanelParts, 0, next);
        BindPart(&panel->screen, g_ShopPanelParts, 1, current);
    }
}
}
