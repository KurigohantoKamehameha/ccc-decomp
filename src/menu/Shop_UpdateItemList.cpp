#include "game/item_param.h"
#include "game/screen_state.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/save.h"
#include "game/vec_copy.h"
#include "game/shop.h"
#include "game/layout_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/shop_slot_funcs.h"
#include "game/shop_funcs.h"
#include "game/item_funcs.h"
#include "game/list_cursor_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/se_funcs.h"
#include "game/chunk_funcs.h"
#include "game/shop_globals.h"
#include "game/surface_globals.h"
#include "game/se_ids.h"
extern "C" {

extern const ScreenStateFunc Shop_UpdateCategoryMenu_method;
bool MenuInput_IsCirclePressed(int);
int MenuInput_IsCrossPressed(unsigned char);
int MenuInput_IsSquarePressed(unsigned char);
int MenuInput_ScrollList(int *, int *, int, int);
void PopupDialog_SetSelection(void *, int);
}

inline void Off(Surface *surface)
{
    surface->flags |= g_SurfaceHidden;
}

void Shop_UpdateItemList(Shop *shop)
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
            ShopParams *shopParams = &shop->params;
            if (shopParams->selling == 0)
                Shop_SetPhase(&shop->state, 3);
            else
                Shop_SetPhase(&shop->state, 4);
        }
        break;
    case 3: {
        shop->itemListReady = 1;
        ShopParams r = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            ItemParam *it = (ItemParam *)Shop_GetItemAt(shop, r.scroll + r.row);
            if (it) {
                if (Shop_IsItemEntryKind2(shop, (ItemParam *)it) == 1) {
                    Se_Play(SE_REFUSED);
                    Shop_SetPhase(&shop->state, 8);
                } else if (Shop_CanBuyItem((ItemParam *)it, r.quantity, 0) == 1) {
                    ItemParam *item = 0;
                    int n = 0;
                    Item_FindOwned(it->category, it->id, (const ItemParam **)&item, &n);
                    if (n < 99) {
                        r.itemCategory = it->category;
                        r.itemId = it->id;
                        r.quantity = 1;
                        Se_Play(SE_CONFIRM);
                        Shop_SetPhase(&shop->state, 6);
                    }
                } else {
                    if (!Shop_IsStockFull(it->category, it->id) && !Shop_IsSoldOut(it->category, it->id))
                        Shop_PlayCharacterVoice(shop);
                    Se_Play(SE_REFUSED);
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
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&p);
        break;
    }
    case 4: {
        shop->itemListReady = 1;
        ShopParams r = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            ItemParam *it = 0;
            int n = 0;
            if (Item_GetOwned(r.scroll + r.row, (const ItemParam **)&it, &n)) {
                if (Shop_CanSellItem((ItemParam *)it) == 1) {
                    r.itemCategory = it->category;
                    r.itemId = it->id;
                    r.quantity = 1;
                    Se_Play(SE_CONFIRM);
                    Shop_SetPhase(&shop->state, 6);
                } else {
                    Se_Play(SE_REFUSED);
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
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&p);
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
            ShopParams *shopParams = &shop->params;
            if (shopParams->itemCategory < 0 && shopParams->itemId < 0)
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
        PopupDialog_SetText(&shop->dialog, (const char *)Chunk_Find(&shop->text, id), 0);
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
            ShopParams *shopParams = &shop->params;
            if (shopParams->selling == 0)
                Shop_SetPhase(&shop->state, 12);
            else
                Shop_SetPhase(&shop->state, 13);
        }
        shop->confirmOpen = 1;
        break;
    case 12: {
        ShopParams *shopParams = &shop->params;
        ItemParam *item = 0;
        int n = 0;
        Item_FindOwned(shopParams->itemCategory, shopParams->itemId, (const ItemParam **)&item, &n);
        bool done = false;
        bool cancel = false;
        if (MenuInput_IsCirclePressed(-1)) {
            int cost;
            done = true;
            cost = 0;
            if (Shop_CanBuyItem((ItemParam *)item, shopParams->quantity, &cost) == 1) {
                Se_Play(0x1BC);
                Shop_PlayRandomVoice3(shop);
                Shop_SetSoldOut(shopParams->itemCategory, shopParams->itemId);
                ShopSlot_Set(&shop->slot, cost, shopParams->itemCategory, shopParams->itemId, shopParams->quantity);
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            done = true;
            cancel = true;
        } else {
            if (item) {
                int old = shopParams->quantity;
                Shop_UpdateCount(shop, n, item->price, item->category, item->id);
                ShopParams r = shop->params;
                int cnt = r.quantity;
                if (g_Save.money - item->price * cnt < 0)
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
        ShopParams *shopParams = &shop->params;
        ItemParam *item = 0;
        int n = 0;
        Item_FindOwned(shopParams->itemCategory, shopParams->itemId, (const ItemParam **)&item, &n);
        bool done = false;
        bool cancel = false;
        if (MenuInput_IsCirclePressed(3)) {
            done = true;
            Se_Play(0x1BC);
            Shop_PlayRandomVoice5(shop);
            int k = shopParams->quantity;
            int c = item->sellPrice;
            c *= k;
            Save *save = &g_Save;
            c = save->money + c;
            ShopSlot_Set(&shop->slot, c, shopParams->itemCategory, shopParams->itemId, -k);
        } else if (MenuInput_IsCrossPressed(1)) {
            done = true;
            cancel = true;
        } else {
            if (item) {
                Shop_UpdateCount(shop, n, item->sellPrice, item->category, item->id);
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
