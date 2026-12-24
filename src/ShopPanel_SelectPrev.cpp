#include "game/selection_parts.h"

extern "C" {
extern int g_ShopPanelParts[3];

typedef struct {
    int first, current;
} Slots;

typedef union {
    SelectScreen screen;

    struct {
        char pad[0xCC4];
        Slots slots;
    } data;
} Panel;

void ShopPanel_SelectPrev(Panel *panel)
{
    Slots *slots = &panel->data.slots;
    int current = slots->current;
    int next = 2;
    int candidate = current - 1;
    if (candidate >= 0)
        next = candidate;
    Layout_ResetParts(panel->screen.layout);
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
