#include "game/item_param.h"
#include "game/screen_state.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/save.h"
#include "game/vec_copy.h"
#include "game/shop.h"
#include "game/equip_funcs.h"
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

extern const char *g_ShopShar32x3203Part, *g_ShopSharCsr01Part, *g_ShopEquipListShar32x3200Part,
    *g_ShopEquipListShar32x3200Part2;
extern const ScreenStateFunc Shop_UpdateCategoryMenu_method;
int MenuInput_IsUpDownPressed(void);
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

void Shop_UpdateEquipList(Shop *shop)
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
            ShopParams *shopParams = &shop->params;
            if (shopParams->selling == 0)
                Shop_SetPhase(&shop->state, 3);
            else
                Shop_SetPhase(&shop->state, 4);
        }
        break;
    case 3: {
        shop->equipListReady = 1;
        ShopParams r = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            EquipParam *it = (EquipParam *)Shop_GetEquipAt(shop, r.scroll + r.row);
            if (it) {
                if (Shop_CanBuyEquip((EquipParam *)it, r.quantity, 0) == 1) {
                    EquipParam *item = 0;
                    int n = 0;
                    Equip_FindOwned(it->category, it->id, (const EquipParam **)&item, &n);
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
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&p);
        break;
    }
    case 4: {
        shop->equipListReady = 1;
        ShopParams r = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            EquipParam *it = 0;
            int n = 0;
            if (Equip_GetOwned(r.scroll + r.row, (const EquipParam **)&it, (int)&n)) {
                if (Shop_CanSellEquip((int *)it)) {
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
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&p);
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
            ShopParams *shopParams = &shop->params;
            if (shopParams->itemCategory < 0 && shopParams->itemId < 0)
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
            ShopParams *shopParams = &shop->params;
            if (shopParams->selling == 0)
                Shop_SetPhase(&shop->state, 10);
            else
                Shop_SetPhase(&shop->state, 11);
        }
        shop->confirmOpen = 1;
        break;
    case 10: {
        ShopParams r = shop->params;
        EquipParam *item = 0;
        int n = 0;
        Equip_FindOwned(r.itemCategory, r.itemId, (const EquipParam **)&item, &n);
        bool done = false;
        bool cancel = false;
        if (item) {
            if (MenuInput_IsCirclePressed(-1)) {
                int cost;
                done = true;
                cost = 0;
                if (Shop_CanBuyEquip((EquipParam *)item, r.quantity, &cost) == 1) {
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
                Shop_UpdateCount(shop, n, item->price, item->category, item->id);
                ShopParams t = shop->params;
                int cnt = t.quantity;
                if (g_Save.money - item->price * cnt < 0)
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
        EquipParam *item = 0;
        ShopParams *shopParams = &shop->params;
        int n = 0;
        Equip_FindOwned(shopParams->itemCategory, shopParams->itemId, (const EquipParam **)&item, &n);
        if (Equip_IsEquipped((EquipEntry *)item))
            n--;
        bool done = false;
        bool cancel = false;
        if (item) {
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
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3203Part, (const Vec2 *)&p);
        shop->cursorPart = g_ShopSharCsr01Part;
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&p);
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
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3203Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&p);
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
            ShopParams *shopParams = &shop->params;
            if (shopParams->f8 == 0)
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
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopEquipListShar32x3200Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&p);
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
            ShopParams *shopParams = &shop->params;
            int sel = shopParams->fC;
            EquipParam *item = 0;
            int n = 0;
            Equip_FindOwned(shopParams->itemCategory, shopParams->itemId, (const EquipParam **)&item, &n);
            int se = 0x18;
            if (item) {
                if (sel == 0) {
                    if (Equip_IsNotEquipped((EquipEntry *)item)) {
                        if (Equip_SetSlot0(shopParams->itemCategory, shopParams->itemId))
                            Shop_SetPhase(&shop->state, 24);
                        else
                            se = 7;
                    } else {
                        se = 7;
                    }
                } else if (sel == 1) {
                    if (Equip_IsNotEquipped((EquipEntry *)item)) {
                        if (Equip_SetSlot1(shopParams->itemCategory, shopParams->itemId))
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
            ShopParams *shopParams = &shop->params;
            Pos2 p(0.0f, shopParams->fC * 23.0f);
            Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopEquipListShar32x3200Part2, (const Vec2 *)&p);
            Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&p);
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
