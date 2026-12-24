#include "game/shop.h"
#include "game/shop_funcs.h"

extern "C" {
extern int g_ShopBgParts[3], g_ShopMenuFontParts[3];
extern int Layout_FindPart(void *, int);
extern void Layout_ResetParts(void *);
extern void Layout_BindSwapX(void *, int, int);

typedef struct Selection
{
    int current;
} Selection;

static inline void BindPart(Shop *s, const int *ids, int slot, int index)
{
    int id = ids[index];
    int a = Layout_FindPart(((char *)&s->layout), ids[slot]);
    int b = Layout_FindPart(((char *)&s->layout), id);
    Layout_BindSwapX(((char *)&s->layout), a, b);
}

void Shop_SelectNext(Shop *shop)
{
    Selection *selection = ((Selection *)&shop->params);
    int current = selection->current;
    int candidate = current + 1;
    int next = 0;
    if (candidate < 3)
        next = candidate;
    Layout_ResetParts(((char *)&shop->layout));
    if (current == 1) {
        BindPart(shop, g_ShopBgParts, 1, next);
        BindPart(shop, g_ShopBgParts, 0, current);
        BindPart(shop, g_ShopMenuFontParts, 1, next);
        BindPart(shop, g_ShopMenuFontParts, 0, current);
    } else {
        BindPart(shop, g_ShopBgParts, 0, current);
        BindPart(shop, g_ShopBgParts, 1, next);
        BindPart(shop, g_ShopMenuFontParts, 0, current);
        BindPart(shop, g_ShopMenuFontParts, 1, next);
    }
}
}
