#include "game/layout.h"
#include "game/save.h"

extern "C" {
struct __attribute__((aligned(16))) V { float x, y; V() {} V(float a, float b) { x = a; y = b; } };
struct Uc { unsigned char v; Uc() {} Uc(const Uc &o) { v = o.v; } };
struct Req { int v0, v1, v2, v3, v4, v5, v6, v7, v8, v9; signed char list[0x30]; unsigned char c0, c1, c2, c3; Uc c4; };
struct Surf { char p[0x34]; int flags; char q[0x18]; };
struct Item { int a, b; char name[0x54]; int buyPrice, sellPrice; };
struct Scroll { int a, b, c; };
struct S { char p[0xE0]; char dialog[0x100]; int dialogState; char q0[0x2C]; Scroll cursor; char q1[0xC]; char slot[0x78]; char lay[0x1F0]; Surf a490[7], a6C0[7], a8F0[7]; char q[0x190]; char seq[0x10]; int state; Req req; char text[0xC]; char scrollBar[0x90]; const char *cursorPart; int fDC4, fDC8, helpTab; char r2[6]; unsigned char itemListReady, fDD7, confirmOpen, limitBuzzed; };
extern int g_SurfaceHidden; extern const char *g_ShopShar32x3212Part, *g_ShopSharCsr02Part; extern const char Shop_UpdateCategoryMenu_method[1];
void Shop_SetupItemList(S *, int); void Shop_SetPhase(void *, int); void Shop_ApplyTransaction(void *); int Layout_IsMotionStop(void *); int MenuInput_IsCirclePressed(int); Item *Shop_GetItemAt(S *, int); int Shop_IsItemEntryKind2(S *, Item *); void Se_Play(int); int Shop_CanBuyItem(Item *, int, int *); void Item_FindOwned(int, int, Item **, int *); int Shop_IsStockFull(int, int); int Shop_IsSoldOut(int, int); void Shop_PlayCharacterVoice(S *); int MenuInput_IsCrossPressed(unsigned char); int MenuInput_IsSquarePressed(unsigned char); void Shop_SetModeImage(S *); int Shop_CountOwnedItems(S *); void MenuInput_ScrollList(int *, int *, int, int); unsigned int ListCursor_Update(void *, int, int, unsigned char *); void ScrollBar_ToTop(void *); void ScrollBar_ScrollDown(void *, bool); void ScrollBar_ToEnd(void *); void ScrollBar_ScrollUp(void *, bool); void Shop_SetParam(void *, Req *); void Layout_SetPartOffsetNamed(void *, const char *, V *); int Item_GetOwned(int, Item **, int *); int Shop_CanSellItem(Item *); int Item_CountOwned(void); void Layout_PlayMotion(void *, int, unsigned char, int); void Shop_SetState(void *, const char *, int); void PopupDialog_SetNoPause(void *, int); void PopupDialog_SetSelection(void *, int); void PopupDialog_SetMode(void *, int); const char *Chunk_Find(void *, int); void PopupDialog_SetText(void *, const char *, int); void Shop_PlayRandomVoice3(S *); void Shop_PlayRandomVoice5(S *); void Shop_SetSoldOut(int, int); void ShopSlot_Set(void *, int, int, int, int); void Shop_UpdateCount(S *, int, int, int, int);
}
inline void Off(Surf *p) { p->flags |= g_SurfaceHidden; }
extern "C" void Shop_UpdateItemList(S *shop)
{
    for (int i = 0; i < 7; i++) {
        Off(&shop->a490[i]);
        Off(&shop->a6C0[i]);
        Off(&shop->a8F0[i]);
    }
    shop->itemListReady = 0;
    shop->confirmOpen = 0;
    switch (shop->state) {
    case 0:
        Shop_SetupItemList(shop, 0);
        Shop_SetPhase(shop->seq, 2);
        break;
    case 1:
        Shop_SetupItemList(shop, 4);
        Shop_SetPhase(shop->seq, 2);
        Shop_ApplyTransaction(shop->slot);
        break;
    case 2:
        shop->itemListReady = 1;
        if (Layout_IsMotionStop(shop->lay)) {
            Req *q = &shop->req;
            if (q->v0 == 0) Shop_SetPhase(shop->seq, 3);
            else Shop_SetPhase(shop->seq, 4);
        }
        break;
    case 3: {
        shop->itemListReady = 1;
        Req r = shop->req;
        if (MenuInput_IsCirclePressed(-1)) {
            Item *it = Shop_GetItemAt(shop, r.v4 + r.v5);
            if (it) {
                if (Shop_IsItemEntryKind2(shop, it) == 1) {
                    Se_Play(7);
                    Shop_SetPhase(shop->seq, 8);
                } else if (Shop_CanBuyItem(it, r.v6, 0) == 1) {
                    Item *e = 0;
                    int n = 0;
                    Item_FindOwned(it->a, it->b, &e, &n);
                    if (n < 99) {
                        r.v7 = it->a;
                        r.v8 = it->b;
                        r.v6 = 1;
                        Se_Play(3);
                        Shop_SetPhase(shop->seq, 6);
                    }
                } else {
                    if (!Shop_IsStockFull(it->a, it->b) && !Shop_IsSoldOut(it->a, it->b)) Shop_PlayCharacterVoice(shop);
                    Se_Play(7);
                }
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(shop->seq, 5);
            r.v7 = -1;
            r.v8 = -1;
        } else if (MenuInput_IsSquarePressed(1)) {
            shop->helpTab = !shop->helpTab;
            Shop_SetModeImage(shop);
        } else {
            int n = Shop_CountOwnedItems(shop);
            int m = n;
            if (m >= 8) m = 7;
            if (n < 7) {
                MenuInput_ScrollList(&r.v4, &r.v5, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = ListCursor_Update(&shop->cursor, n, m, &hit);
                if (k) {
                    r.v4 = shop->cursor.a - shop->cursor.b;
                    r.v5 = shop->cursor.b;
                    if (k == 2) {
                        if (hit) ScrollBar_ToTop(shop->scrollBar);
                        else ScrollBar_ScrollDown(shop->scrollBar, 1);
                    } else if (k == 1) {
                        if (hit) ScrollBar_ToEnd(shop->scrollBar);
                        else ScrollBar_ScrollUp(shop->scrollBar, 1);
                    }
                }
            }
        }
        Shop_SetParam(shop->seq, &r);
        V p(0.0f, r.v5 * 19.0f);
        Layout_SetPartOffsetNamed(shop->lay, g_ShopShar32x3212Part, &p);
        Layout_SetPartOffsetNamed(shop->lay, shop->cursorPart, &p);
        break;
    }
    case 4: {
        shop->itemListReady = 1;
        Req r = shop->req;
        if (MenuInput_IsCirclePressed(-1)) {
            Item *it = 0;
            int n = 0;
            if (Item_GetOwned(r.v4 + r.v5, &it, &n)) {
                if (Shop_CanSellItem(it) == 1) {
                    r.v7 = it->a;
                    r.v8 = it->b;
                    r.v6 = 1;
                    Se_Play(3);
                    Shop_SetPhase(shop->seq, 6);
                } else {
                    Se_Play(7);
                }
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(shop->seq, 5);
            r.v7 = -1;
            r.v8 = -1;
        } else if (MenuInput_IsSquarePressed(1)) {
            shop->helpTab = !shop->helpTab;
            Shop_SetModeImage(shop);
        } else {
            int n = Item_CountOwned();
            int m = n;
            if (m >= 8) m = 7;
            if (n < 7) {
                MenuInput_ScrollList(&r.v4, &r.v5, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = ListCursor_Update(&shop->cursor, n, m, &hit);
                if (k) {
                    r.v4 = shop->cursor.a - shop->cursor.b;
                    r.v5 = shop->cursor.b;
                    if (k == 2) {
                        if (hit) ScrollBar_ToTop(shop->scrollBar);
                        else ScrollBar_ScrollDown(shop->scrollBar, 1);
                    } else if (k == 1) {
                        if (hit) ScrollBar_ToEnd(shop->scrollBar);
                        else ScrollBar_ScrollUp(shop->scrollBar, 1);
                    }
                }
            }
        }
        Shop_SetParam(shop->seq, &r);
        V p(0.0f, r.v5 * 19.0f);
        Layout_SetPartOffsetNamed(shop->lay, g_ShopShar32x3212Part, &p);
        Layout_SetPartOffsetNamed(shop->lay, shop->cursorPart, &p);
        break;
    }
    case 5:
        shop->itemListReady = 1;
        Layout_PlayMotion(shop->lay, 9, 1, 0);
        Shop_SetPhase(shop->seq, 7);
        break;
    case 6:
        shop->itemListReady = 1;
        Layout_PlayMotion(shop->lay, 5, 1, 0);
        Shop_SetPhase(shop->seq, 7);
        break;
    case 7:
        shop->itemListReady = 1;
        if (Layout_IsMotionStop(shop->lay)) {
            Req *q = &shop->req;
            if (q->v7 < 0 && q->v8 < 0) Shop_SetState(shop->seq, Shop_UpdateCategoryMenu_method, 0);
            else Shop_SetPhase(shop->seq, 10);
        }
        break;
    case 8:
        shop->itemListReady = 1;
        PopupDialog_SetNoPause(shop->dialog, 0);
        PopupDialog_SetSelection(shop->dialog, 1);
        int id = 10;
        PopupDialog_SetMode(shop->dialog, 1);
        PopupDialog_SetText(shop->dialog, Chunk_Find(shop->text, id), 0);
        Shop_SetPhase(shop->seq, 9);
        break;
    case 9:
        shop->itemListReady = 1;
        if (!shop->dialogState) Shop_SetPhase(shop->seq, 3);
        break;
    case 10:
        Layout_PlayMotion(shop->lay, 1, 1, 0);
        Shop_SetPhase(shop->seq, 11);
        const char *mark = g_ShopSharCsr02Part;
        shop->limitBuzzed = 0;
        shop->cursorPart = mark;
        break;
    case 11:
        if (Layout_IsMotionStop(shop->lay)) {
            Req *q = &shop->req;
            if (q->v0 == 0) Shop_SetPhase(shop->seq, 12);
            else Shop_SetPhase(shop->seq, 13);
        }
        shop->confirmOpen = 1;
        break;
    case 12: {
        Req *q = &shop->req;
        Item *e = 0;
        int n = 0;
        Item_FindOwned(q->v7, q->v8, &e, &n);
        bool done = false;
        bool cancel = false;
        if (MenuInput_IsCirclePressed(-1)) {
            int cost;
            done = true;
            cost = 0;
            if (Shop_CanBuyItem(e, q->v6, &cost) == 1) {
                Se_Play(0x1BC);
                Shop_PlayRandomVoice3(shop);
                Shop_SetSoldOut(q->v7, q->v8);
                ShopSlot_Set(shop->slot, cost, q->v7, q->v8, q->v6);
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            done = true;
            cancel = true;
        } else {
            if (e) {
            int old = q->v6;
            Shop_UpdateCount(shop, n, e->buyPrice, e->a, e->b);
            Req r = shop->req;
            int cnt = r.v6;
            if (g_Save.money - e->buyPrice * cnt < 0) r.v6 = old;
            Shop_SetParam(shop->seq, &r);
            shop->confirmOpen = 1;
            }
        }
        if (done) {
            if (cancel) {
                Req r = shop->req;
                r.v7 = -1;
                r.v8 = -1;
                Shop_SetParam(shop->seq, &r);
            }
            Shop_SetPhase(shop->seq, 14);
        }
        break;
    }
    case 13: {
        Req *q = &shop->req;
        Item *e = 0;
        int n = 0;
        Item_FindOwned(q->v7, q->v8, &e, &n);
        bool done = false;
        bool cancel = false;
        if (MenuInput_IsCirclePressed(3)) {
            done = true;
            Se_Play(0x1BC);
            Shop_PlayRandomVoice5(shop);
            int k = q->v6;
            int c = e->sellPrice;
            c *= k;
            Save *g = &g_Save;
            c = g->money + c;
            ShopSlot_Set(shop->slot, c, q->v7, q->v8, -k);
        } else if (MenuInput_IsCrossPressed(1)) {
            done = true;
            cancel = true;
        } else {
            if (e) {
                Shop_UpdateCount(shop, n, e->sellPrice, e->a, e->b);
                shop->confirmOpen = 1;
            }
        }
        if (done) {
            if (cancel) {
                Req r = shop->req;
                r.v7 = -1;
                r.v8 = -1;
                Shop_SetParam(shop->seq, &r);
            }
            Shop_SetPhase(shop->seq, 14);
        }
        break;
    }
    case 14:
        shop->confirmOpen = 1;
        Layout_PlayMotion(shop->lay, 6, 1, 0);
        Shop_SetPhase(shop->seq, 15);
        break;
    case 15:
        shop->confirmOpen = 1;
        if (Layout_IsMotionStop(shop->lay)) {
            Req r = shop->req;
            r.v7 = -1;
            r.v8 = -1;
            r.v6 = 1;
            Shop_SetParam(shop->seq, &r);
            Shop_SetPhase(shop->seq, 1);
        }
        break;
    }
}
