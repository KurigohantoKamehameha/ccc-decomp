#include "game/vec.h"
#include "game/layout.h"
#include "game/shop.h"
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };


extern "C" {
extern const char *g_LayoutHidden, *g_ShopEquipListShopTtl01Part, *g_ShopEquipListShopCgr03Part, *g_ShopShar32x3212Part, *g_ShopItemListSharCsr03Part, *g_ShopShopHelp00Part;
void Layout_SetFlags(void *, const char *);
void Layout_ClearFlags(void *, const char *);
void Layout_PlayMotion(void *, int, bool, int);
void ListCursor_Reset(void *);
void Layout_SetPartNamed(void *, const char *, int);
void Layout_SetPartOffsetNamed(void *, const char *, Vec2A *);
int Shop_CountOwnedEquips(Shop *);
int Equip_CountOwnedAll(void);
void ScrollBar_SetupEx(void *, float, float, int, int, float, int, int);
void Shop_SetParam(void *, ShopParams *);
}
inline void SetBar(Shop *s, int n) { ScrollBar_SetupEx(((char *)&s->scrollBar), 133.0f, n * 19.0f, 0xFF92C928, 0xFF293E00, n, 1, 14); }
extern "C" void Shop_SetupEquipList(Shop *s, int motion)
{
    s->equipListReady = 0;
    Layout_SetFlags(((char *)&s->layout), g_LayoutHidden);
    Layout_ClearFlags(((char *)&s->listLayout), g_LayoutHidden);
    Layout_PlayMotion(((char *)&s->listLayout), motion, 1, 0);
    int a = 0x130002D, b = 0x130001D;
    ShopParams st = s->params;
    ListCursor_Reset(((char *)&s->cursor2));
    st.scroll = 0;
    st.row = 0;
    if (*(int *)&st == 1) {
        a = 0x130002E;
        b = 0x130001E;
    }
    Layout_SetPartNamed(((char *)&s->listLayout), g_ShopEquipListShopTtl01Part, a);
    Layout_SetPartNamed(((char *)&s->listLayout), g_ShopEquipListShopCgr03Part, b);
    Vec2A p;
    p.y = st.row * 19.0f;
    p.x = 0;
    Vec2A *w = &p;
    Layout_SetPartOffsetNamed(((char *)&s->listLayout), g_ShopShar32x3212Part, w);
    s->cursorPart = g_ShopItemListSharCsr03Part;
    Layout_SetPartOffsetNamed(((char *)&s->listLayout), g_ShopItemListSharCsr03Part, &p);
    if (*(int *)&st == 0) {
        SetBar(s, Shop_CountOwnedEquips(s));
        Layout_SetPartNamed(((char *)&s->listLayout), g_ShopShopHelp00Part, 0x1300027);
    } else if (*(int *)&st == 1) {
        SetBar(s, Equip_CountOwnedAll());
        Layout_SetPartNamed(((char *)&s->listLayout), g_ShopShopHelp00Part, 0x130002A);
    }
    Shop_SetParam(((char *)&s->state), &st);
}
