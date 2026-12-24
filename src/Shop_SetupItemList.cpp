#include "game/byte_flag.h"
#include "game/vec.h"
#include "game/layout.h"
#include "game/shop.h"
#include "game/item_funcs.h"
#include "game/layout_funcs.h"
#include "game/list_cursor_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/shop_funcs.h"

extern "C" {
extern const char *g_LayoutHidden, *g_ShopItemListShopTtl01Part, *g_ShopItemListShopCgr03Part, *g_ShopShar32x3212Part,
    *g_ShopItemListSharCsr03Part, *g_ShopShopHelp00Part;
}

inline void SetBar(Shop *s, int n)
{
    ScrollBar_SetupEx(&s->scrollBar, 133.0f, n * 19.0f, 0xFF92C928, 0xFF293E00, n, 1, 14);
}

void Shop_SetupItemList(Shop *s, int motion)
{
    s->itemListReady = 0;
    Layout_SetFlags(&s->layout, (unsigned int)g_LayoutHidden);
    Layout_ClearFlags(&s->listLayout, (unsigned int)g_LayoutHidden);
    Layout_PlayMotion(&s->listLayout, motion, 1, 0);
    ShopParams st = s->params;
    ListCursor_Reset(&s->cursor);
    st.scroll = 0;
    st.row = 0;
    int a = 0x130002D, b = 0x130001D;
    if (*(int *)&st == 1) {
        a = 0x130002E;
        b = 0x130001E;
    }
    Layout_SetPartNamed(&s->listLayout, g_ShopItemListShopTtl01Part, a);
    Layout_SetPartNamed(&s->listLayout, g_ShopItemListShopCgr03Part, b);
    Vec2A p;
    p.y = st.row * 19.0f;
    p.x = 0;
    Vec2A *w = &p;
    Layout_SetPartOffsetNamed(&s->listLayout, g_ShopShar32x3212Part, (const Vec2 *)w);
    s->cursorPart = g_ShopItemListSharCsr03Part;
    Layout_SetPartOffsetNamed(&s->listLayout, g_ShopItemListSharCsr03Part, (const Vec2 *)&p);
    if (st.selling == 0) {
        SetBar(s, Shop_CountOwnedItems(s));
        Layout_SetPartNamed(&s->listLayout, g_ShopShopHelp00Part, 0x1300027);
    } else if (st.selling == 1) {
        SetBar(s, Item_CountOwned());
        Layout_SetPartNamed(&s->listLayout, g_ShopShopHelp00Part, 0x130002A);
    }
    Shop_SetParam(((char *)&s->state), &st);
}
