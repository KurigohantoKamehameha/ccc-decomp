#include "game/vec.h"
#include "game/layout.h"

struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct St { int mode, a0, a1, a2, a3, a4, count, b0, b1, b2; signed char list[0x30]; unsigned char c0, c1, c2, c3; Uc c4; };
struct S { char p[0x210]; char cursor[0xC], cursor2[0x24]; char layout[0x60], lay[0xA10]; char seq[0x14]; St st; char q[0xC]; char bar[0x90]; const char *cursorPart; char q2[0x12]; unsigned char fDD6, equipListReady; };
extern "C" {
extern const char *g_LayoutHidden, *g_ShopEquipListShopTtl01Part, *g_ShopEquipListShopCgr03Part, *g_ShopShar32x3212Part, *g_ShopItemListSharCsr03Part, *g_ShopShopHelp00Part;
void Layout_SetFlags(void *, const char *);
void Layout_ClearFlags(void *, const char *);
void Layout_PlayMotion(void *, int, bool, int);
void ListCursor_Reset(void *);
void Layout_SetPartNamed(void *, const char *, int);
void Layout_SetPartOffsetNamed(void *, const char *, Vec2A *);
int Shop_CountOwnedEquips(S *);
int Equip_CountOwnedAll(void);
void ScrollBar_SetupEx(void *, float, float, int, int, float, int, int);
void Shop_SetParam(void *, St *);
}
inline void SetBar(S *s, int n) { ScrollBar_SetupEx(s->bar, 133.0f, n * 19.0f, 0xFF92C928, 0xFF293E00, n, 1, 14); }
extern "C" void Shop_SetupEquipList(S *s, int motion)
{
    s->equipListReady = 0;
    Layout_SetFlags(s->layout, g_LayoutHidden);
    Layout_ClearFlags(s->lay, g_LayoutHidden);
    Layout_PlayMotion(s->lay, motion, 1, 0);
    int a = 0x130002D, b = 0x130001D;
    St st = s->st;
    ListCursor_Reset(s->cursor2);
    st.a3 = 0;
    st.a4 = 0;
    if (*(int *)&st == 1) {
        a = 0x130002E;
        b = 0x130001E;
    }
    Layout_SetPartNamed(s->lay, g_ShopEquipListShopTtl01Part, a);
    Layout_SetPartNamed(s->lay, g_ShopEquipListShopCgr03Part, b);
    Vec2A p;
    p.y = st.a4 * 19.0f;
    p.x = 0;
    Vec2A *w = &p;
    Layout_SetPartOffsetNamed(s->lay, g_ShopShar32x3212Part, w);
    s->cursorPart = g_ShopItemListSharCsr03Part;
    Layout_SetPartOffsetNamed(s->lay, g_ShopItemListSharCsr03Part, &p);
    if (*(int *)&st == 0) {
        SetBar(s, Shop_CountOwnedEquips(s));
        Layout_SetPartNamed(s->lay, g_ShopShopHelp00Part, 0x1300027);
    } else if (*(int *)&st == 1) {
        SetBar(s, Equip_CountOwnedAll());
        Layout_SetPartNamed(s->lay, g_ShopShopHelp00Part, 0x130002A);
    }
    Shop_SetParam(s->seq, &st);
}
