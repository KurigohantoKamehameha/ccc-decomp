#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/save.h"
#include "game/vec_copy.h"
#include "game/shop.h"
extern "C" {

struct Item {
    int a, b;
    char name[0x54];
    int buyPrice, sellPrice;
};

extern int g_SurfaceHidden;
extern const char *g_ShopShar32x3212Part, *g_ShopSharCsr02Part;
extern const char Shop_UpdateCategoryMenu_method[1];
void Shop_SetupItemList(Shop *, int);
void Shop_SetPhase(void *, int);
void Shop_ApplyTransaction(void *);
int Layout_IsMotionStop(void *);
int MenuInput_IsCirclePressed(int);
Item *Shop_GetItemAt(Shop *, int);
int Shop_IsItemEntryKind2(Shop *, Item *);
void Se_Play(int);
int Shop_CanBuyItem(Item *, int, int *);
void Item_FindOwned(int, int, Item **, int *);
int Shop_IsStockFull(int, int);
int Shop_IsSoldOut(int, int);
void Shop_PlayCharacterVoice(Shop *);
int MenuInput_IsCrossPressed(unsigned char);
int MenuInput_IsSquarePressed(unsigned char);
void Shop_SetModeImage(Shop *);
int Shop_CountOwnedItems(Shop *);
void MenuInput_ScrollList(int *, int *, int, int);
unsigned int ListCursor_Update(void *, int, int, unsigned char *);
void ScrollBar_ToTop(void *);
void ScrollBar_ScrollDown(void *, bool);
void ScrollBar_ToEnd(void *);
void ScrollBar_ScrollUp(void *, bool);
void Shop_SetParam(void *, ShopParams *);
void Layout_SetPartOffsetNamed(void *, const char *, Pos2 *);
int Item_GetOwned(int, Item **, int *);
int Shop_CanSellItem(Item *);
int Item_CountOwned(void);
void Layout_PlayMotion(void *, int, unsigned char, int);
void Shop_SetState(void *, const char *, int);
void PopupDialog_SetNoPause(void *, int);
void PopupDialog_SetSelection(void *, int);
void PopupDialog_SetMode(void *, int);
const char *Chunk_Find(void *, int);
void PopupDialog_SetText(void *, const char *, int);
void Shop_PlayRandomVoice3(Shop *);
void Shop_PlayRandomVoice5(Shop *);
void Shop_SetSoldOut(int, int);
void ShopSlot_Set(void *, int, int, int, int);
void Shop_UpdateCount(Shop *, int, int, int, int);
}

inline void Off(Surface *p)
{
    p->flags |= g_SurfaceHidden;
}

extern "C" void Shop_UpdateItemList(Shop *shop)
{
    for (int i = 0; i < 7; i++) {
        Off(&shop->countMarks[i]);
        Off(&shop->listIcons[i]);
        Off(&shop->rowBacks[i]);
    }
    shop->itemListReady = 0;
    shop->confirmOpen = 0;
    switch (shop->state.phase) {
    case 0:
        Shop_SetupItemList(shop, 0);
        Shop_SetPhase(&shop->state, 2);
        break;
    case 1:
        Shop_SetupItemList(shop, 4);
        Shop_SetPhase(&shop->state, 2);
        Shop_ApplyTransaction(&shop->slot);
        break;
    case 2:
        shop->itemListReady = 1;
        if (Layout_IsMotionStop(&shop->listLayout)) {
            ShopParams *q = &shop->params;
            if (q->selling == 0)
                Shop_SetPhase(&shop->state, 3);
            else
                Shop_SetPhase(&shop->state, 4);
        }
        break;
    case 3: {
        shop->itemListReady = 1;
        ShopParams r = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            Item *it = Shop_GetItemAt(shop, r.scroll + r.row);
            if (it) {
                if (Shop_IsItemEntryKind2(shop, it) == 1) {
                    Se_Play(7);
                    Shop_SetPhase(&shop->state, 8);
                } else if (Shop_CanBuyItem(it, r.quantity, 0) == 1) {
                    Item *e = 0;
                    int n = 0;
                    Item_FindOwned(it->a, it->b, &e, &n);
                    if (n < 99) {
                        r.itemCategory = it->a;
                        r.itemId = it->b;
                        r.quantity = 1;
                        Se_Play(3);
                        Shop_SetPhase(&shop->state, 6);
                    }
                } else {
                    if (!Shop_IsStockFull(it->a, it->b) && !Shop_IsSoldOut(it->a, it->b))
                        Shop_PlayCharacterVoice(shop);
                    Se_Play(7);
                }
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(&shop->state, 5);
            r.itemCategory = -1;
            r.itemId = -1;
        } else if (MenuInput_IsSquarePressed(1)) {
            shop->helpTab = !shop->helpTab;
            Shop_SetModeImage(shop);
        } else {
            int n = Shop_CountOwnedItems(shop);
            int m = n;
            if (m >= 8)
                m = 7;
            if (n < 7) {
                MenuInput_ScrollList(&r.scroll, &r.row, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = ListCursor_Update(&shop->cursor, n, m, &hit);
                if (k) {
                    r.scroll = shop->cursor.index - shop->cursor.row;
                    r.row = shop->cursor.row;
                    if (k == 2) {
                        if (hit)
                            ScrollBar_ToTop(&shop->scrollBar);
                        else
                            ScrollBar_ScrollDown(&shop->scrollBar, 1);
                    } else if (k == 1) {
                        if (hit)
                            ScrollBar_ToEnd(&shop->scrollBar);
                        else
                            ScrollBar_ScrollUp(&shop->scrollBar, 1);
                    }
                }
            }
        }
        Shop_SetParam(&shop->state, &r);
        Pos2 p(0.0f, r.row * 19.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, &p);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, &p);
        break;
    }
    case 4: {
        shop->itemListReady = 1;
        ShopParams r = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            Item *it = 0;
            int n = 0;
            if (Item_GetOwned(r.scroll + r.row, &it, &n)) {
                if (Shop_CanSellItem(it) == 1) {
                    r.itemCategory = it->a;
                    r.itemId = it->b;
                    r.quantity = 1;
                    Se_Play(3);
                    Shop_SetPhase(&shop->state, 6);
                } else {
                    Se_Play(7);
                }
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(&shop->state, 5);
            r.itemCategory = -1;
            r.itemId = -1;
        } else if (MenuInput_IsSquarePressed(1)) {
            shop->helpTab = !shop->helpTab;
            Shop_SetModeImage(shop);
        } else {
            int n = Item_CountOwned();
            int m = n;
            if (m >= 8)
                m = 7;
            if (n < 7) {
                MenuInput_ScrollList(&r.scroll, &r.row, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = ListCursor_Update(&shop->cursor, n, m, &hit);
                if (k) {
                    r.scroll = shop->cursor.index - shop->cursor.row;
                    r.row = shop->cursor.row;
                    if (k == 2) {
                        if (hit)
                            ScrollBar_ToTop(&shop->scrollBar);
                        else
                            ScrollBar_ScrollDown(&shop->scrollBar, 1);
                    } else if (k == 1) {
                        if (hit)
                            ScrollBar_ToEnd(&shop->scrollBar);
                        else
                            ScrollBar_ScrollUp(&shop->scrollBar, 1);
                    }
                }
            }
        }
        Shop_SetParam(&shop->state, &r);
        Pos2 p(0.0f, r.row * 19.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, &p);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, &p);
        break;
    }
    case 5:
        shop->itemListReady = 1;
        Layout_PlayMotion(&shop->listLayout, 9, 1, 0);
        Shop_SetPhase(&shop->state, 7);
        break;
    case 6:
        shop->itemListReady = 1;
        Layout_PlayMotion(&shop->listLayout, 5, 1, 0);
        Shop_SetPhase(&shop->state, 7);
        break;
    case 7:
        shop->itemListReady = 1;
        if (Layout_IsMotionStop(&shop->listLayout)) {
            ShopParams *q = &shop->params;
            if (q->itemCategory < 0 && q->itemId < 0)
                Shop_SetState(&shop->state, Shop_UpdateCategoryMenu_method, 0);
            else
                Shop_SetPhase(&shop->state, 10);
        }
        break;
    case 8:
        shop->itemListReady = 1;
        PopupDialog_SetNoPause(&shop->dialog, 0);
        PopupDialog_SetSelection(&shop->dialog, 1);
        int id = 10;
        PopupDialog_SetMode(&shop->dialog, 1);
        PopupDialog_SetText(&shop->dialog, Chunk_Find(&shop->text, id), 0);
        Shop_SetPhase(&shop->state, 9);
        break;
    case 9:
        shop->itemListReady = 1;
        if (!shop->dialog.state)
            Shop_SetPhase(&shop->state, 3);
        break;
    case 10:
        Layout_PlayMotion(&shop->listLayout, 1, 1, 0);
        Shop_SetPhase(&shop->state, 11);
        const char *mark = g_ShopSharCsr02Part;
        shop->limitBuzzed = 0;
        shop->cursorPart = mark;
        break;
    case 11:
        if (Layout_IsMotionStop(&shop->listLayout)) {
            ShopParams *q = &shop->params;
            if (q->selling == 0)
                Shop_SetPhase(&shop->state, 12);
            else
                Shop_SetPhase(&shop->state, 13);
        }
        shop->confirmOpen = 1;
        break;
    case 12: {
        ShopParams *q = &shop->params;
        Item *e = 0;
        int n = 0;
        Item_FindOwned(q->itemCategory, q->itemId, &e, &n);
        bool done = false;
        bool cancel = false;
        if (MenuInput_IsCirclePressed(-1)) {
            int cost;
            done = true;
            cost = 0;
            if (Shop_CanBuyItem(e, q->quantity, &cost) == 1) {
                Se_Play(0x1BC);
                Shop_PlayRandomVoice3(shop);
                Shop_SetSoldOut(q->itemCategory, q->itemId);
                ShopSlot_Set(&shop->slot, cost, q->itemCategory, q->itemId, q->quantity);
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            done = true;
            cancel = true;
        } else {
            if (e) {
                int old = q->quantity;
                Shop_UpdateCount(shop, n, e->buyPrice, e->a, e->b);
                ShopParams r = shop->params;
                int cnt = r.quantity;
                if (g_Save.money - e->buyPrice * cnt < 0)
                    r.quantity = old;
                Shop_SetParam(&shop->state, &r);
                shop->confirmOpen = 1;
            }
        }
        if (done) {
            if (cancel) {
                ShopParams r = shop->params;
                r.itemCategory = -1;
                r.itemId = -1;
                Shop_SetParam(&shop->state, &r);
            }
            Shop_SetPhase(&shop->state, 14);
        }
        break;
    }
    case 13: {
        ShopParams *q = &shop->params;
        Item *e = 0;
        int n = 0;
        Item_FindOwned(q->itemCategory, q->itemId, &e, &n);
        bool done = false;
        bool cancel = false;
        if (MenuInput_IsCirclePressed(3)) {
            done = true;
            Se_Play(0x1BC);
            Shop_PlayRandomVoice5(shop);
            int k = q->quantity;
            int c = e->sellPrice;
            c *= k;
            Save *g = &g_Save;
            c = g->money + c;
            ShopSlot_Set(&shop->slot, c, q->itemCategory, q->itemId, -k);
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
                ShopParams r = shop->params;
                r.itemCategory = -1;
                r.itemId = -1;
                Shop_SetParam(&shop->state, &r);
            }
            Shop_SetPhase(&shop->state, 14);
        }
        break;
    }
    case 14:
        shop->confirmOpen = 1;
        Layout_PlayMotion(&shop->listLayout, 6, 1, 0);
        Shop_SetPhase(&shop->state, 15);
        break;
    case 15:
        shop->confirmOpen = 1;
        if (Layout_IsMotionStop(&shop->listLayout)) {
            ShopParams r = shop->params;
            r.itemCategory = -1;
            r.itemId = -1;
            r.quantity = 1;
            Shop_SetParam(&shop->state, &r);
            Shop_SetPhase(&shop->state, 1);
        }
        break;
    }
}
