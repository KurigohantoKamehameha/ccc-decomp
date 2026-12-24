#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/save.h"
#include "game/vec_copy.h"
#include "game/shop.h"
extern "C" {

struct Item {
    int a, b;
    char name[0x48];
    int buyPrice, sellPrice;
};

extern int g_SurfaceHidden;
extern const char *g_ShopShar32x3212Part, *g_ShopSharCsr02Part, *g_ShopSlot01Part, *g_ShopSlot02Part,
    *g_ShopShar32x3203Part, *g_ShopSharCsr01Part, *g_ShopSharCsr00Part, *g_ShopEquipListShar32x3200Part,
    *g_ShopEquipListShar32x3200Part2;
extern const char Shop_UpdateCategoryMenu_method[1];
void Shop_SetupEquipList(Shop *, int);
void Layout_ClearPartColorOverrideNamed(void *, const char *);
Item *Shop_GetEquipAt(Shop *, int);
int Shop_CanBuyEquip(Item *, int, int *);
void Equip_FindOwned(int, int, Item **, int *);
int Shop_CountOwnedEquips(Shop *);
int Equip_GetOwned(int, Item **, int *);
int Shop_CanSellEquip(Item *);
int Equip_CountOwnedAll(void);
int Equip_IsEquipped(Item *);
int MenuInput_IsUpDownPressed(void);
int Layout_IsMotionStopAt(void *, int);
void Shop_DrawEquipSlots(Shop *);
int Equip_IsNotEquipped(Item *);
int Equip_SetSlot0(int, int);
int Equip_SetSlot1(int, int);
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

extern "C" void Shop_UpdateEquipList(Shop *shop)
{
    for (int i = 0; i < 7; i++) {
        Off(&shop->countMarks[i]);
        Off(&shop->listIcons[i]);
        Off(&shop->rowBacks[i]);
    }
    for (int i = 0; i < 3; i++)
        Off(&shop->equipIcons[i]);
    for (int i = 0; i < 2; i++)
        Off(&shop->equippedMarks[i]);
    Layout_ClearPartColorOverrideNamed(&shop->listLayout, g_ShopSlot01Part);
    Layout_ClearPartColorOverrideNamed(&shop->listLayout, g_ShopSlot02Part);
    shop->equipListReady = 0;
    shop->confirmOpen = 0;
    switch (shop->state.phase) {
    case 0:
        Shop_SetupEquipList(shop, 0);
        Shop_SetPhase(&shop->state, 2);
        break;
    case 1:
        Shop_SetupEquipList(shop, 4);
        Shop_SetPhase(&shop->state, 2);
        Shop_ApplyTransaction(&shop->slot);
        break;
    case 2:
        shop->equipListReady = 1;
        if (Layout_IsMotionStop(&shop->listLayout)) {
            ShopParams *q = &shop->params;
            if (q->selling == 0)
                Shop_SetPhase(&shop->state, 3);
            else
                Shop_SetPhase(&shop->state, 4);
        }
        break;
    case 3: {
        shop->equipListReady = 1;
        ShopParams r = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            Item *it = Shop_GetEquipAt(shop, r.scroll + r.row);
            if (it) {
                if (Shop_CanBuyEquip(it, r.quantity, 0) == 1) {
                    Item *e = 0;
                    int n = 0;
                    Equip_FindOwned(it->a, it->b, &e, &n);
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
            int n = Shop_CountOwnedEquips(shop);
            int m = n;
            if (m >= 8)
                m = 7;
            if (n < 7) {
                MenuInput_ScrollList(&r.scroll, &r.row, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = ListCursor_Update(&shop->cursor2, n, m, &hit);
                if (k) {
                    r.scroll = shop->cursor2.index - shop->cursor2.row;
                    r.row = shop->cursor2.row;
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
        shop->equipListReady = 1;
        ShopParams r = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            Item *it = 0;
            int n = 0;
            if (Equip_GetOwned(r.scroll + r.row, &it, &n)) {
                if (Shop_CanSellEquip(it)) {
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
            r.quantity = 1;
        } else if (MenuInput_IsSquarePressed(1)) {
            shop->helpTab = !shop->helpTab;
            Shop_SetModeImage(shop);
        } else {
            int n = Equip_CountOwnedAll();
            int m = n;
            if (m >= 8)
                m = 7;
            if (n < 7) {
                MenuInput_ScrollList(&r.scroll, &r.row, n, m);
            } else {
                unsigned char hit = 0;
                unsigned int k = ListCursor_Update(&shop->cursor2, n, m, &hit);
                if (k) {
                    r.scroll = shop->cursor2.index - shop->cursor2.row;
                    r.row = shop->cursor2.row;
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
        shop->equipListReady = 1;
        Layout_PlayMotion(&shop->listLayout, 9, 1, 0);
        Shop_SetPhase(&shop->state, 7);
        break;
    case 6:
        shop->equipListReady = 1;
        Layout_PlayMotion(&shop->listLayout, 5, 1, 0);
        Shop_SetPhase(&shop->state, 7);
        break;
    case 7:
        shop->equipListReady = 1;
        if (Layout_IsMotionStop(&shop->listLayout)) {
            ShopParams *q = &shop->params;
            if (q->itemCategory < 0 && q->itemId < 0)
                Shop_SetState(&shop->state, Shop_UpdateCategoryMenu_method, 0);
            else
                Shop_SetPhase(&shop->state, 8);
        }
        break;
    case 8: {
        Layout_PlayMotion(&shop->listLayout, 1, 1, 0);
        Shop_SetPhase(&shop->state, 9);
        const char *mark = g_ShopSharCsr02Part;
        shop->limitBuzzed = 0;
        shop->cursorPart = mark;
        break;
    }
    case 9:
        if (Layout_IsMotionStop(&shop->listLayout)) {
            ShopParams *q = &shop->params;
            if (q->selling == 0)
                Shop_SetPhase(&shop->state, 10);
            else
                Shop_SetPhase(&shop->state, 11);
        }
        shop->confirmOpen = 1;
        break;
    case 10: {
        ShopParams r = shop->params;
        Item *e = 0;
        int n = 0;
        Equip_FindOwned(r.itemCategory, r.itemId, &e, &n);
        bool done = false;
        bool cancel = false;
        if (e) {
            if (MenuInput_IsCirclePressed(-1)) {
                int cost;
                done = true;
                cost = 0;
                if (Shop_CanBuyEquip(e, r.quantity, &cost) == 1) {
                    Se_Play(0x1BC);
                    Shop_PlayRandomVoice3(shop);
                    Shop_SetSoldOut(r.itemCategory, r.itemId);
                    ShopSlot_Set(&shop->slot, cost, r.itemCategory, r.itemId, r.quantity);
                }
            } else if (MenuInput_IsCrossPressed(1)) {
                done = true;
                cancel = true;
            } else {
                int old = r.quantity;
                Shop_UpdateCount(shop, n, e->buyPrice, e->a, e->b);
                ShopParams t = shop->params;
                int cnt = t.quantity;
                if (g_Save.money - e->buyPrice * cnt < 0)
                    t.quantity = old;
                Shop_SetParam(&shop->state, &t);
                shop->confirmOpen = 1;
            }
        }
        if (done) {
            if (cancel == true) {
                ShopParams r = shop->params;
                r.itemCategory = -1;
                r.itemId = -1;
                Shop_SetParam(&shop->state, &r);
            }
            Shop_SetPhase(&shop->state, 12);
        }
        break;
    }
    case 11: {
        Item *e = 0;
        ShopParams *q = &shop->params;
        int n = 0;
        Equip_FindOwned(q->itemCategory, q->itemId, &e, &n);
        if (Equip_IsEquipped(e))
            n--;
        bool done = false;
        bool cancel = false;
        if (e) {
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
            Shop_SetPhase(&shop->state, 12);
        }
        break;
    }
    case 12:
        shop->confirmOpen = 1;
        Layout_PlayMotion(&shop->listLayout, 6, 1, 0);
        Shop_SetPhase(&shop->state, 13);
        break;
    case 13:
        shop->confirmOpen = 1;
        if (Layout_IsMotionStop(&shop->listLayout)) {
            ShopParams r = shop->params;
            if (r.selling == 0 && (r.itemCategory | r.itemId) >= 0) {
                Shop_ApplyTransaction(&shop->slot);
                Shop_SetPhase(&shop->state, 14);
                r.quantity = 1;
                Shop_SetParam(&shop->state, &r);
            } else {
                Shop_SetPhase(&shop->state, 1);
                r.itemCategory = -1;
                r.itemId = -1;
                r.quantity = 1;
                Shop_SetParam(&shop->state, &r);
            }
        }
        break;
    case 14: {
        ShopParams r = shop->params;
        r.f8 = 0;
        Shop_SetParam(&shop->state, &r);
        Pos2 p(0.0f, r.f8 * 19.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3203Part, &p);
        shop->cursorPart = g_ShopSharCsr01Part;
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, &p);
        Layout_PlayMotion(&shop->listLayout, 2, 1, 0);
        Shop_SetPhase(&shop->state, 15);
        break;
    }
    case 15:
        if (Layout_IsMotionStop(&shop->listLayout))
            Shop_SetPhase(&shop->state, 16);
        break;
    case 16: {
        ShopParams r = shop->params;
        if (MenuInput_IsCirclePressed(3)) {
            if (r.f8 == 0)
                Shop_SetPhase(&shop->state, 17);
            else
                Shop_SetPhase(&shop->state, 18);
        } else if (MenuInput_IsCrossPressed(1)) {
            r.f8 = 1;
        } else if (MenuInput_IsUpDownPressed()) {
            r.f8 = !r.f8;
        }
        Shop_SetParam(&shop->state, &r);
        Pos2 p(0.0f, r.f8 * 19.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3203Part, &p);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, &p);
        break;
    }
    case 17:
        Layout_PlayMotion(&shop->listLayout, 7, 1, 0);
        Shop_SetPhase(&shop->state, 19);
        break;
    case 18:
        Layout_PlayMotion(&shop->listLayout, 2, 1, 1);
        Shop_SetPhase(&shop->state, 20);
        break;
    case 19:
        if (Layout_IsMotionStopAt(&shop->listLayout, 7)) {
            ShopParams *q = &shop->params;
            if (q->f8 == 0)
                Shop_SetPhase(&shop->state, 21);
            else
                Shop_SetPhase(&shop->state, 1);
        }
        break;
    case 20:
        if (Layout_IsMotionStopAt(&shop->listLayout, 2))
            Shop_SetPhase(&shop->state, 1);
        break;
    case 21: {
        ShopParams r = shop->params;
        r.fC = 0;
        r.f5A = 1;
        Shop_SetParam(&shop->state, &r);
        shop->cursorPart = g_ShopSharCsr00Part;
        Pos2 p(0.0f, r.fC * 23.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopEquipListShar32x3200Part, &p);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, &p);
        Layout_PlayMotion(&shop->listLayout, 3, 1, 0);
        Shop_SetPhase(&shop->state, 22);
        break;
    }
    case 22:
        Shop_DrawEquipSlots(shop);
        if (Layout_IsMotionStop(&shop->listLayout))
            Shop_SetPhase(&shop->state, 23);
        break;
    case 23:
        if (MenuInput_IsCirclePressed(-1)) {
            ShopParams *q = &shop->params;
            int sel = q->fC;
            Item *e = 0;
            int n = 0;
            Equip_FindOwned(q->itemCategory, q->itemId, &e, &n);
            int se = 0x18;
            if (e) {
                if (sel == 0) {
                    if (Equip_IsNotEquipped(e)) {
                        if (Equip_SetSlot0(q->itemCategory, q->itemId))
                            Shop_SetPhase(&shop->state, 24);
                        else
                            se = 7;
                    } else {
                        se = 7;
                    }
                } else if (sel == 1) {
                    if (Equip_IsNotEquipped(e)) {
                        if (Equip_SetSlot1(q->itemCategory, q->itemId))
                            Shop_SetPhase(&shop->state, 24);
                        else
                            se = 7;
                    } else {
                        se = 7;
                    }
                }
            }
            Se_Play(se);
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(&shop->state, 24);
        } else if (MenuInput_IsSquarePressed(1)) {
            shop->helpTab = !shop->helpTab;
            Shop_SetModeImage(shop);
        } else {
            ShopParams r = shop->params;
            if (MenuInput_IsUpDownPressed())
                r.fC = !r.fC;
            Shop_SetParam(&shop->state, &r);
            ShopParams *q = &shop->params;
            Pos2 p(0.0f, q->fC * 23.0f);
            Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopEquipListShar32x3200Part2, &p);
            Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, &p);
        }
        Shop_DrawEquipSlots(shop);
        break;
    case 24:
        Shop_DrawEquipSlots(shop);
        if (--shop->repeatDelay < 0) {
            Layout_PlayMotion(&shop->listLayout, 8, 1, 0);
            Shop_SetPhase(&shop->state, 25);
            shop->repeatDelay = 4;
        }
        break;
    case 25:
        if (Layout_IsMotionStop(&shop->listLayout)) {
            ShopParams r = shop->params;
            r.f5A = 0;
            r.itemCategory = -1;
            r.itemId = -1;
            r.quantity = 1;
            Shop_SetParam(&shop->state, &r);
            Shop_SetPhase(&shop->state, 1);
        } else {
            Shop_DrawEquipSlots(shop);
        }
        break;
    }
}
