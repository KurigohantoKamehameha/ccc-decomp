#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/layout_part_pos.h"
#include "game/force_inline.h"
#include "game/shop.h"
#include "game/state_of.h"
#include "game/actor_funcs.h"
#include "game/actor_kinds.h"
#include "game/array_funcs.h"
#include "game/byte_flag.h"
#include "game/chara_funcs.h"
#include "game/chara_ids.h"
#include "game/chunk_funcs.h"
#include "game/command_funcs.h"
#include "game/day_result_globals.h"
#include "game/dungeon_menu_globals.h"
#include "game/equip_funcs.h"
#include "game/equip_globals.h"
#include "game/equip_menu_globals.h"
#include "game/fade_rect_funcs.h"
#include "game/field_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_flags.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_cursor_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/money_funcs.h"
#include "game/number_funcs.h"
#include "game/pak_funcs.h"
#include "game/panel_surface.h"
#include "game/part_id.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/screen_state.h"
#include "game/scroll_bar_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/selection_parts.h"
#include "game/shop_files.h"
#include "game/shop_funcs.h"
#include "game/shop_global_funcs.h"
#include "game/shop_globals.h"
#include "game/shop_panel_funcs.h"
#include "game/shop_panel_globals.h"
#include "game/shop_screen_funcs.h"
#include "game/shop_slot.h"
#include "game/shop_slot_funcs.h"
#include "game/shop_state_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_flags.h"
#include "game/story_vars.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/text_globals.h"
#include "game/var_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"
#ifdef CCC_PORT
#include "wide.h"
#endif

extern "C" {
extern REF(const char) g_ShopShar32x3214Part;
extern REF(const char) g_ShopItemListShopTtl01Part;
extern REF(const char) g_ShopItemListShopCgr03Part;
extern REF(const char) g_ShopEquipListShopTtl01Part;
extern REF(const char) g_ShopEquipListShopCgr03Part;
extern int g_ShopVoices3[UNSIZED];
extern REF(const char) g_ShopCenteredTextFont01Part;
extern REF(const char) g_ShopCenteredTextFont02Part;
extern REF(const char) g_ShopFont03Part;
extern REF(const char) g_ShopSharNo0107Part;
extern REF(const char) g_ShopSharNo0106Part;
extern REF(const char) g_ShopEqpHelp01Part;
extern PartId g_ShopParts[2];
extern PartId g_ShopListParts[29];
extern REF(const char) g_ShopCursorPart[UNSIZED];
extern REF(const char) g_ShopHiddenParts[16];
StateOf<ShopParams> *ShopState_Ctor(StateOf<ShopParams> *s);
extern REF(const char) g_ShopShopTtl00Part;
extern REF(const char) g_ShopItemListSharPpt03Part;
extern REF(const char) g_ShopItemListItemIcon03Part;
extern REF(const char) g_ShopItemListSharNo0108Part;
extern REF(const char) g_ShopItemListSharCsr03Part2;
extern REF(const char) g_ShopItemListFont06Part;
extern REF(const char) g_ShopItemListSharNo0108Part2;
extern REF(const char) g_ShopItemListSharCsr03Part3;
extern REF(const char) g_ShopItemListFont06Part2;
extern REF(const char) g_ShopEquipListSharPpt03Part;
extern REF(const char) g_ShopEquipListItemIcon03Part;
extern REF(const char) g_ShopEquipListSharNo0108Part;
extern REF(const char) g_ShopEquipListSharCsr03Part;
extern REF(const char) g_ShopEquipListFont06Part;
extern REF(const char) g_ShopEquipListSharNo0108Part2;
extern REF(const char) g_ShopEquipListSharCsr03Part2;
extern REF(const char) g_ShopEquipListFont06Part2;
int __record_needed_destruction(int *, int *);
extern int g_ShopGlobalDtorNode;
extern REF(const char) g_ShopTopMenuFont00Part;
extern REF(const char) g_ShopTopMenuFont01Part;
extern REF(const char) g_ShopTopMenuFont02Part;
extern REF(const char) g_ShopCategoryMenuFont00Part;
extern REF(const char) g_ShopCategoryMenuFont01Part;
extern REF(const char) g_ShopCategoryMenuFont02Part;
extern REF(const char) g_ShopMpNoPart;
extern char g_ShopNumberText[0x40];
extern REF(const char) g_ShopShar32x3203Part;
extern REF(const char) g_ShopSharCsr01Part;
extern REF(const char) g_ShopEquipListShar32x3200Part;
extern REF(const char) g_ShopEquipListShar32x3200Part2;
extern REF(const char) g_ShopFont04Part;
extern REF(const char) g_ShopFont05Part;
extern REF(const char) g_ShopItemIcon02Part;
extern REF(const char) g_ShopSharNo0100Part;
extern REF(const char) g_ShopSharNo0101Part;
extern REF(const char) g_ShopSharNo0104Part;
extern REF(const char) g_ShopSharNo0105Part;
extern REF(const char) g_ShopItemIcon04Part;
extern REF(const char) g_ShopEqpColonPart;
extern REF(const char) g_ShopFont08Part;
extern REF(const char) g_ShopFont09Part;
extern REF(const char) g_ShopFont07Part;
extern REF(const char) g_ShopItemIcon00Part;
extern REF(const char) g_ShopSharNo0600Part;
extern REF(const char) g_ShopSharNo0601Part;
extern REF(const char) g_ShopEquipSlotsFont00Part;
extern REF(const char) g_ShopItemIcon01Part;
extern char s_pack_shop[UNSIZED], s_pack_shop_pak[];
extern const ScreenStateFunc Shop_UpdateTopMenu_method, Shop_UpdateCategoryMenu_method, Shop_UpdateItemList_method,
    Shop_UpdateEquipList_method;
extern const char s_interface_shop_shop_00_all_dat[UNSIZED], s_interface_shop_shop_01_all_dat[UNSIZED],
    s_interface_shop_0000_mob[UNSIZED], s_interface_shop_0001_mob[UNSIZED], s_interface_shop_shop_00_txb[UNSIZED],
    s_interface_shop_msg_bin[UNSIZED], s_interface_shop_shopList_bin[UNSIZED], s_shar_32x32_00_6[UNSIZED],
    s_shop_cgr_05[UNSIZED], s_shop_cgr_07[UNSIZED], s_shop_cgr_09_00[UNSIZED], s_shop_cgr_06[UNSIZED],
    s_shop_cgr_08[UNSIZED], s_shop_cgr_09_01[UNSIZED], s_fmt_02d_3[UNSIZED];
}

int Shop_RequestPack(void)
{
    g_ShopFiles.text.data = 0;
    g_ShopFiles.text.size = 0;
    g_ShopFiles.stockFile = 0;
    g_ShopFiles.stock = 0;
    g_ShopFiles.stockCount = 0;
    Pak_Request(s_pack_shop, 0, -1, 0, 0);
    return 1;
}

void Shop_ReleasePack(void)
{
    Pak_ReleaseByName((Addr)(&s_pack_shop_pak));
    Pak_Release((Addr)(&s_pack_shop_pak));
}

int Shop_Open(void)
{
    if (g_Shop == 0) {
        g_GameState.flags |= GAME_SCREEN_OPEN;
        Field_RunScript(2);
        Shop *shop = 0;
        Shop *memory = (Shop *)Mem_New(0xDE0);
        if (memory) {
            Shop_LoadAssets(memory);
            shop = memory;
        }
        g_Shop = shop;
    }
    return g_Shop != 0;
}

void Shop_Close(void)
{
    if (g_Shop) {
        g_Shop->done = 1;
        g_Shop = 0;
    }
    Field_RunScript(0);
    g_GameState.flags &= ~GAME_SCREEN_OPEN;
}

Addr Shop_GetInstance(void)
{
    return (Addr)g_Shop;
}

inline void ColorIndicator(Shop *self, LayoutColor color)
{
    for (int i = 0; i < self->indicator.partCount; ++i)
        Layout_SetPartColor(&self->indicator, i, color);
}

void Shop_Update(Shop *menu)
{
    Shop_CallState(&menu->state, menu);
    FadeRect_Update((Rect *)&menu->fade);
    Layout_Update(&menu->layout);
    Layout_Update(&menu->listLayout);
    PopupDialog_Update((SvtSelect *)&menu->dialog);
    LayoutColor label = Layout_GetPartColorNamed(&menu->listLayout, g_ShopShar32x3214Part);
    ScrollBar_SetAlphaFromColor(&menu->scrollBar, label.word);
    Pos2W anchor(0.0f, 0.0f);
    Layout_ReadPartPos(&menu->listLayout, g_ShopShar32x3214Part, anchor);
    ScrollBar_SetPos(&menu->scrollBar, &anchor);
    ScrollBar_Update(&menu->scrollBar);

    Pos2W pos(0.0f, 0.0f);
    LayoutColor color;
    color.word = 0;
    if (Shop_IsState(&menu->state, Shop_UpdateTopMenu_method) ||
        Shop_IsState(&menu->state, Shop_UpdateCategoryMenu_method)) {
        Layout_ReadPartPos(&menu->layout, menu->cursorPart, pos);
        color = Layout_GetPartColorNamed(&menu->layout, menu->cursorPart);
    } else if (Shop_IsState(&menu->state, Shop_UpdateItemList_method) ||
               Shop_IsState(&menu->state, Shop_UpdateEquipList_method)) {
        Layout_ReadPartPos(&menu->listLayout, menu->cursorPart, pos);
        pos.x -= 1.0f;
        color = Layout_GetPartColorNamed(&menu->listLayout, menu->cursorPart);
    }
    Layout_SetAllPartOffsets(&menu->indicator, (const Vec2 *)&pos);
    MenuIndicator_Update(&menu->indicator);
    ColorIndicator(menu, color);
    ShopParams *params = &menu->params;
    if (params->closing == 1)
        Shop_Close();
}

void ShopScreen_Dtor(Shop *screen, int flags)
{
    if (!screen)
        return;
    screen->vtable = Shop_vtable;
    MenuIndicator_Release(&screen->indicator);
    ScrollBar_Release(&screen->scrollBar);
    Layout_Release(&screen->listLayout);
    Layout_Release(&screen->layout);
    ShopFiles *resources = &g_ShopFiles;
    if (resources->stockFile) {
        File_Free(resources->stockFile);
        resources->stockFile = 0;
    }
    Sound_FreeBank(g_Sound, 6);
    FileRef_Free((FileRef *)resources);
    TexBank_Free(0x130);
    ResTable_Remove(0x403);
    ResTable_Remove(0x402);
    LayoutRes_Unload(0x404);
    LayoutRes_Unload(0x403);
    ScrollBar_Dtor(&screen->scrollBar, 2);
    FileBuf_Dtor((Addr)&screen->text, 2);
    ShopState_Dtor(&screen->state, 2);
    Surface_Dtor(&screen->confirmIcon, 2);
    __vec_delete(screen->skillIcons, 2, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->effectIcons, 2, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->rowBacks, 7, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->listIcons, 7, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->countMarks, 7, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->equippedMarks, 2, sizeof(Surface), Surface_Dtor, 0, 0);
    __vec_delete(screen->equipIcons, 3, sizeof(Surface), Surface_Dtor, 0, 0);
    Layout_Delete(&screen->listLayout, 2);
    Layout_Delete(&screen->layout, 2);
    ListCursor_Dtor(&screen->cursor2, 2);
    ListCursor_Dtor(&screen->cursor, 2);
    PopupDialog_Dtor(&screen->dialog, 2);
    FadeRect_Dtor(&screen->fade, 2);
    Layout_Dtor(&screen->indicator, 2);
    Task_Dtor((Task *)screen, 0);
    if (flags & 1)
        Mem_Free(screen);
}

static inline void SwapParts(Shop *shop, const int *ids, int slot, int index)
{
    Addr id = ids[index];
    Addr part = Layout_FindPart(&shop->layout, (const char *)AS_POINTER(ids[slot]));
    Addr b = Layout_FindPart(&shop->layout, (const char *)id);
    Layout_BindSwapX(&shop->layout, part, b);
}

void Shop_SelectNext(Shop *shop)
{
    ShopParams *selection = &shop->params;
    int current = selection->selling;
    int candidate = current + 1;
    int next = 0;
    if (candidate < 3)
        next = candidate;
    Layout_ResetParts(&shop->layout);
    if (current == 1) {
        SwapParts(shop, g_ShopBgParts, 1, next);
        SwapParts(shop, g_ShopBgParts, 0, current);
        SwapParts(shop, g_ShopMenuFontParts, 1, next);
        SwapParts(shop, g_ShopMenuFontParts, 0, current);
    } else {
        SwapParts(shop, g_ShopBgParts, 0, current);
        SwapParts(shop, g_ShopBgParts, 1, next);
        SwapParts(shop, g_ShopMenuFontParts, 0, current);
        SwapParts(shop, g_ShopMenuFontParts, 1, next);
    }
}

void Shop_SelectPrev(Shop *shop)
{
    ShopParams *selection = &shop->params;
    int current = selection->selling;
    int candidate = current - 1;
    int next = 2;
    if (candidate >= 0)
        next = candidate;
    Layout_ResetParts(&shop->layout);
    if (current == 2) {
        SwapParts(shop, g_ShopBgParts, 1, current);
        SwapParts(shop, g_ShopBgParts, 0, next);
        SwapParts(shop, g_ShopMenuFontParts, 1, current);
        SwapParts(shop, g_ShopMenuFontParts, 0, next);
    } else {
        SwapParts(shop, g_ShopBgParts, 0, next);
        SwapParts(shop, g_ShopBgParts, 1, current);
        SwapParts(shop, g_ShopMenuFontParts, 0, next);
        SwapParts(shop, g_ShopMenuFontParts, 1, current);
    }
}

inline void Swap(Layout *layout, const char *a, const char *b)
{
    Addr x = Layout_FindPart(layout, a);
    Addr y = Layout_FindPart(layout, b);
    Layout_BindSwapX(layout, x, y);
}

void ShopPanel_SelectNext(Shop *shop)
{
    ShopParams *params = &shop->params;
    int cur = params->menuRow;
    int nx = cur + 1;
    int next = 0;
    bool ok = nx < 3;
    Layout *layout = &shop->layout;
    if (ok)
        next = nx;
    Layout_ResetParts(layout);
    if (cur == 1) {
        Swap(layout, (const char *)AS_POINTER(g_ShopBgParts[1]), (const char *)AS_POINTER(g_ShopBgParts[next]));
        Swap(layout, (const char *)AS_POINTER(g_ShopBgParts[0]), (const char *)AS_POINTER(g_ShopBgParts[cur]));
        Swap(layout, (const char *)AS_POINTER(g_ShopMenuFontParts[1]),
            (const char *)AS_POINTER(g_ShopMenuFontParts[next]));
        Swap(layout, (const char *)AS_POINTER(g_ShopMenuFontParts[0]),
            (const char *)AS_POINTER(g_ShopMenuFontParts[cur]));
        Swap(layout, g_ShopPanelParts[1], g_ShopPanelParts[next]);
        Swap(layout, g_ShopPanelParts[0], g_ShopPanelParts[cur]);
    } else {
        Swap(layout, (const char *)AS_POINTER(g_ShopBgParts[0]), (const char *)AS_POINTER(g_ShopBgParts[cur]));
        Swap(layout, (const char *)AS_POINTER(g_ShopBgParts[1]), (const char *)AS_POINTER(g_ShopBgParts[next]));
        Swap(layout, (const char *)AS_POINTER(g_ShopMenuFontParts[0]),
            (const char *)AS_POINTER(g_ShopMenuFontParts[cur]));
        Swap(layout, (const char *)AS_POINTER(g_ShopMenuFontParts[1]),
            (const char *)AS_POINTER(g_ShopMenuFontParts[next]));
        Swap(layout, g_ShopPanelParts[0], g_ShopPanelParts[cur]);
        Swap(layout, g_ShopPanelParts[1], g_ShopPanelParts[next]);
    }
}

int Shop_CountStockedItems(Shop *shop)
{
    ShopStock *list = g_ShopFiles.stock;
    int stockCount = g_ShopFiles.stockCount;
    int i;
    int c = 0;
    for (i = 0; i < stockCount; i++) {
        if (Shop_IsEntryAvailable(shop, i) && Item_Find(list[i].category, list[i].id))
            c++;
    }
    return c;
}

int Shop_CountStockedEquips(Shop *shop)
{
    ShopStock *list = g_ShopFiles.stock;
    int stockCount = g_ShopFiles.stockCount;
    int i;
    int c = 0;
    for (i = 0; i < stockCount; i++) {
        if (Shop_IsEntryAvailable(shop, i) && Equip_Find(list[i].category, list[i].id))
            c++;
    }
    return c;
}

void *Shop_GetItemAt(Shop *cat, int n)
{
    int count = g_ShopFiles.stockCount;
    ShopStock *stock = g_ShopFiles.stock;
    int i, k = 0;
    for (i = 0; i < count; i++) {
        if (Shop_IsEntryAvailable(cat, i)) {
            void *r = Item_Find(stock[i].category, stock[i].id);
            if (r) {
                if (k == n)
                    return r;
                k++;
            }
        }
    }
    return 0;
}

void *Shop_GetEquipAt(Shop *cat, int n)
{
    int count = g_ShopFiles.stockCount;
    ShopStock *stock = g_ShopFiles.stock;
    int i, k = 0;
    for (i = 0; i < count; i++) {
        if (Shop_IsEntryAvailable(cat, i)) {
            void *r = Equip_Find(stock[i].category, stock[i].id);
            if (r) {
                if (k == n)
                    return r;
                k++;
            }
        }
    }
    return 0;
}

int Shop_IsEntryAvailable(void *self, int index)
{
    int count = g_ShopFiles.stockCount;
    ShopStock *stock = g_ShopFiles.stock;
    if (index < 0 || index >= count)
        return 0;
    ShopStock *entry = &stock[index];
    int total = 0;
    int on = 0;
    for (unsigned int i = 0; i < 2; i++) {
        if (entry->hideFlags[i] >= 0) {
            if (Flag_Get(entry->hideFlags[i]))
                on++;
            total++;
        }
    }
    if (total) {
        if (on == total)
            return 0;
    }
    if (entry->var >= 0) {
        if (Var_Get(entry->var) != entry->value)
            return 0;
    }
    {
        total = 0;
        int on = 0;
        for (unsigned int i = 0; i < 2; i++) {
            if (entry->showFlags[i] >= 0) {
                if (Flag_Get(entry->showFlags[i]))
                    on++;
                total++;
            }
        }
        if (total)
            return on == total;
        return 1;
    }
}

int Shop_IsItemEntryKind2(Shop *shop, ItemParam *item)
{
    ShopStock *list = g_ShopFiles.stock;
    int stockCount = g_ShopFiles.stockCount;
    int i;
    for (i = 0; i < stockCount; i++) {
        if (Shop_IsEntryAvailable(shop, i)) {
            ShopStock *entry = &list[i];
            if (Item_Find(entry->category, entry->id) == item)
                return entry->kind == 2;
        }
    }
    return 0;
}

inline void SetBar(Shop *shop, int n)
{
    ScrollBar_SetupEx(&shop->scrollBar, 133.0f, n * 19.0f, 0xFF92C928, n, 0xFF293E00, 1, 14);
}

void Shop_SetupItemList(Shop *shop, int motion)
{
    shop->itemListReady = 0;
    Layout_SetFlags(&shop->layout, (unsigned int)g_LayoutHidden);
    Layout_ClearFlags(&shop->listLayout, (unsigned int)g_LayoutHidden);
    Layout_PlayMotion(&shop->listLayout, motion, 1, 0);
    ShopParams params = shop->params;
    ListCursor_Reset(&shop->cursor);
    params.scroll = 0;
    params.row = 0;
    int a = 0x130002D, b = 0x130001D;
    if (*(int *)&params == 1) {
        a = 0x130002E;
        b = 0x130001E;
    }
    Layout_SetPartNamed(&shop->listLayout, g_ShopItemListShopTtl01Part, a);
    Layout_SetPartNamed(&shop->listLayout, g_ShopItemListShopCgr03Part, b);
    Vec2A p;
    p.y = params.row * 19.0f;
    p.x = 0;
    Vec2A *work = &p;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)work);
    shop->cursorPart = g_ShopItemListSharCsr03Part;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopItemListSharCsr03Part, (const Vec2 *)&p);
    if (params.selling == 0) {
        SetBar(shop, Shop_CountStockedItems(shop));
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x1300027);
    } else if (params.selling == 1) {
        SetBar(shop, Item_CountOwned());
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x130002A);
    }
    Shop_SetParam(&shop->state, &params);
}

void Shop_SetupEquipList(Shop *shop, int motion)
{
    shop->equipListReady = 0;
    Layout_SetFlags(&shop->layout, (unsigned int)g_LayoutHidden);
    Layout_ClearFlags(&shop->listLayout, (unsigned int)g_LayoutHidden);
    Layout_PlayMotion(&shop->listLayout, motion, 1, 0);
    int a = 0x130002D, b = 0x130001D;
    ShopParams params = shop->params;
    ListCursor_Reset(&shop->cursor2);
    params.scroll = 0;
    params.row = 0;
    if (*(int *)&params == 1) {
        a = 0x130002E;
        b = 0x130001E;
    }
    Layout_SetPartNamed(&shop->listLayout, g_ShopEquipListShopTtl01Part, a);
    Layout_SetPartNamed(&shop->listLayout, g_ShopEquipListShopCgr03Part, b);
    Vec2A p;
    p.y = params.row * 19.0f;
    p.x = 0;
    Vec2A *work = &p;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)work);
    shop->cursorPart = g_ShopItemListSharCsr03Part;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopItemListSharCsr03Part, (const Vec2 *)&p);
    if (*(int *)&params == 0) {
        SetBar(shop, Shop_CountStockedEquips(shop));
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x1300027);
    } else if (*(int *)&params == 1) {
        SetBar(shop, Equip_CountOwnedAll());
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x130002A);
    }
    Shop_SetParam(&shop->state, &params);
}

void Shop_UpdateCount(Shop *shop, int have, int price, int x, int y)
{
    ShopParams params = shop->params;
    int max = 1;
    if (params.selling == 0) {
        max = 99 - have;
        if (Shop_GetSoldOutFlag(x, y) >= 0)
            max = 1;
    } else if (params.selling == 1)
        max = have;
    if (max != 1) {
        int d = 0;
        if (MenuInput_IsUpRepeat(0))
            d = 1;
        else if (MenuInput_IsLeftRepeat(0))
            d = 10;
        else if (MenuInput_IsDownRepeat(0))
            d = -1;
        else if (MenuInput_IsRightRepeat(0))
            d = -10;
        if (d > 0) {
            int n = params.quantity + d;
            params.quantity = n;
            int cost = price * params.quantity;
            int left = 0;
            if (params.selling == 0)
                left = g_Save.money - cost;
            if (max < n || left < 0) {
                params.quantity = max;
                if (!shop->limitBuzzed) {
                    Se_Play(SE_REFUSED);
                    shop->limitBuzzed = 1;
                }
            } else {
                Se_Play(0x1BB);
                shop->limitBuzzed = 0;
            }
        } else if (d < 0) {
            int n = params.quantity + d;
            params.quantity = n;
            if (n <= 0) {
                params.quantity = 1;
                if (!shop->limitBuzzed) {
                    Se_Play(SE_REFUSED);
                    shop->limitBuzzed = 1;
                }
            } else {
                Se_Play(0x1BB);
                shop->limitBuzzed = 0;
            }
        }
        Shop_SetParam(&shop->state, &params);
    }
}

inline unsigned short NextRandom()
{
    unsigned int s = (rand() * 0x343FD) + 0x269EC3;
    return (s >> 16) & 0x7FFF;
}

void Shop_PlayRandomVoice3(Shop *shop)
{
    unsigned int i = NextRandom() % 3u;
    int resume = 0;
    Sound_PlayVoice(g_Sound, g_ShopVoices3[i], 1, resume, 0, 0x7F);
}

extern int g_ShopVoices5[UNSIZED];

void Shop_PlayRandomVoice5(Shop *shop)
{
    unsigned int i = NextRandom() % 5u;
    int resume = 0;
    Sound_PlayVoice(g_Sound, g_ShopVoices5[i], 1, resume, 0, 0x7F);
}

void Shop_PlayCharacterVoice(Shop *shop)
{
    int id = 0x2A61;
    int z = 0;
    if (g_Save.servantId == CHARA_GILGAMESH)
        id = 0x2A62;
    Sound_PlayVoice(g_Sound, id, 1, z, 0, 0x7F);
}

void Shop_PlayCategoryVoice(Shop *shop)
{
    int id = -1;
    switch (shop->shopkeeper) {
    case 1:
        id = 0x2A63;
        break;
    case 2:
        id = 0x2A64;
        break;
    case 3:
        id = 0x2A65;
        break;
    case 4:
        id = 0x2A66;
        break;
    case 5:
        id = 0x2A67;
        break;
    case 6:
        id = 0x2A68;
        break;
    case 7:
        if (!Flag_Get(0x58B))
            id = 0x2A6A;
        else
            id = 0x2A69;
        break;
    }
    if (id >= 0) {
        int z = 0;
        Sound_PlayVoice(g_Sound, id, 1, z, 0, 0x7F);
    }
}

inline void Item(Layout *lay, const char *const &name, const Size2 *size, const char *text, int on, const char *part)
{
    int color = on ? 0xFF48300D : -1;
    Pos2 pos(0, 0);
    Layout_DrawTextNamed(lay, name, (const Vec2 *)size, text, (const Vec2 *)&pos, 0, 3, color, 1);
    if (on) {
        LayoutColor tint;
        tint.word = color;
        Layout_SetPartRgbNamed(lay, part, tint);
    }
}

inline void Item2(Layout *lay, const char *const &name, const Size2 *size, const char *text, int on, const char *part)
{
    int color = on ? 0xFF48300D : -1;
    Pos2 pos(0, 0);
    Layout_DrawTextNamed(lay, name, (const Vec2 *)size, text, (const Vec2 *)&pos, 0, 3, color, 1);
    if (on) {
        LayoutColor tint;
        tint.word = color;
        Layout_SetPartColorNamed(lay, part, tint);
    }
}

void Shop_DrawTopMenu(Shop *shop)
{
    if (Shop_IsState(&shop->state, Shop_UpdateTopMenu_method)) {
        int *sel = ((int *)&shop->params);
        const char *text = (const char *)Chunk_Find(&shop->text, 0);
        if (text)
            Item(&shop->layout, g_ShopTopMenuFont00Part, (const Size2 *)&g_LayoutTextScale, text, sel[0] == 0,
                s_shop_cgr_05);
        text = (const char *)Chunk_Find(&shop->text, 1);
        if (text)
            Item2(&shop->layout, g_ShopTopMenuFont01Part, (const Size2 *)&g_LayoutTextScale, text, sel[0] == 1,
                s_shop_cgr_07);
        text = (const char *)Chunk_Find(&shop->text, 2);
        if (text)
            Item2(&shop->layout, g_ShopTopMenuFont02Part, (const Size2 *)&g_LayoutTextScale, text, sel[0] == 2,
                s_shop_cgr_09_00);
    }
}

void Shop_DrawCategoryMenu(Shop *shop)
{
    if (Shop_IsState(&shop->state, Shop_UpdateCategoryMenu_method)) {
        int *sel = ((int *)&shop->params);
        const char *text = (const char *)Chunk_Find(&shop->text, 3);
        if (text)
            Item(&shop->layout, g_ShopCategoryMenuFont00Part, (const Size2 *)&g_LayoutTextScale, text, sel[1] == 0,
                s_shop_cgr_06);
        text = (const char *)Chunk_Find(&shop->text, 4);
        if (text)
            Item(&shop->layout, g_ShopCategoryMenuFont01Part, (const Size2 *)&g_LayoutTextScale, text, sel[1] == 1,
                s_shop_cgr_08);
        text = (const char *)Chunk_Find(&shop->text, 2);
        if (text)
            Item(&shop->layout, g_ShopCategoryMenuFont02Part, (const Size2 *)&g_LayoutTextScale, text, sel[1] == 2,
                s_shop_cgr_09_01);
    }
}

// namespace

static inline Vec2A CounterDigitSize()
{
    Vec2A size;
    size.x = g_SmallDigitWidth;
    size.y = D_089B85DC;
    return size;
}

void Shop_DrawCounter(void *, const Vec2 *position, int number, int layer)
{
    if (number >= 0) {
        Vec2A size = CounterDigitSize();
        Number_DrawEx((int *)g_ShopDigitImages, &size, (Vec2A *)position, number, 3, 1, layer, 1, 15, 1, 0);
    }
}

void Shop_DrawCenteredText(Shop *shop)
{
    ShopParams *pick = &shop->params;
    Pos2W offset(0.0f, 0.0f);
    const char *text = (const char *)(Chunk_Find(&shop->text, 7));
    offset.x = -(Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY);
    Layout_DrawTextNamed(&shop->listLayout, g_ShopCenteredTextFont01Part, &g_LayoutTextScale, text,
        (const Vec2 *)&offset, 0, 3, 0xFFFFFFFF, 0);
    text = (const char *)(Chunk_Find(&shop->text, 9));
    offset.x = -(Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY);
    Layout_DrawTextNamed(&shop->listLayout, g_ShopFont03Part, &g_LayoutTextScale, text, (const Vec2 *)&offset, 0, 3,
        pick->keepSelected == 1 ? 0xFF48300D : 0xFFA3B33E, 1);
    text = (const char *)(Chunk_Find(&shop->text, 8));
    Layout_DrawTextNamed(&shop->listLayout, g_ShopCenteredTextFont02Part, &g_LayoutTextScale, text,
        (const Vec2 *)&offset, 0, 3, pick->keepSelected == 0 ? 0xFF48300D : 0xFFA3B33E, 1);
}

void Shop_DrawConfirm(Shop *shop)
{
    shop->confirmIcon.flags |= g_SurfaceHidden;
    if (shop->confirmOpen) {
        if (Shop_IsState(&shop->state, Shop_UpdateItemList_method))
            Shop_DrawItemConfirm(shop);
        else if (Shop_IsState(&shop->state, Shop_UpdateEquipList_method))
            Shop_DrawEquipConfirm(shop);
    }
}

void Shop_DrawItemConfirm(Shop *shop)
{
    ShopParams request = shop->params;
    ItemParam *entry = 0;
    int count = 0;
    Item_FindOwned(request.itemCategory, request.itemId, (const ItemParam **)&entry, &count);
    if (entry) {
        int total = 0;
        int balance = 0;
        int message = 0;
        if (request.selling == 0) {
            total = entry->price * request.quantity;
            balance = g_Save.money - total;
            message = 5;
        } else {
            total = entry->sellPrice * request.quantity;
            balance = g_Save.money + total;
            message = 6;
        }
        Shop_DrawConfirmText(shop, request.quantity, count, total, balance, message, entry->name);
    }
}

void Shop_DrawEquipConfirm(Shop *shop)
{
    ShopParams request = shop->params;
    EquipParam *entry = 0;
    int count = 0;
    Equip_FindOwned(request.itemCategory, request.itemId, (const EquipParam **)&entry, &count);
    if (entry) {
        if (Equip_IsEquipped((EquipEntry *)entry) && request.selling == 1)
            --count;
        int total = 0;
        int balance = 0;
        int message = 0;
        if (request.selling == 0) {
            total = entry->price * request.quantity;
            balance = g_Save.money - total;
            message = 5;
        } else {
            total = entry->sellPrice * request.quantity;
            balance = g_Save.money + total;
            message = 6;
        }
        Shop_DrawConfirmText(shop, request.quantity, count, total, balance, message, entry->name);
    }
}

inline Pos2W DigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void Shop_DrawMoney(Shop *menu)
{
    Pos2W size;
    Layout *lay = &menu->listLayout;
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, (Addr)(void *)Layout_FindPart(lay, g_ShopSharNo0107Part), (Vec2 *)&pos);
    pos.x -= 7.0f * g_DigitWidth + g_DigitWidth;
    pos.x -= 3.0f;
    pos.y -= 2.0f;
    LayoutColor partColor = Layout_GetPartColorNamed(lay, g_ShopSharNo0107Part);
    int money = g_Save.money;
    Number_DrawEx((int *)g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&pos, money, 6, 1,
        partColor.word, 1, 15, 0, 0);
}

void Shop_DrawOwnedCount(Shop *shop)
{
    Pos2W size;
    ShopParams *params = &shop->params;
    int idx = params->scroll + params->row;
    int number = 0;
    int isState = Shop_IsState(&shop->state, Shop_UpdateItemList_method);
    int b = Shop_IsState(&shop->state, Shop_UpdateEquipList_method);
    if (params->selling == 0) {
        if (isState) {
            ItemParam *item = (ItemParam *)Shop_GetItemAt(shop, idx);
            int id = -1, kind = -1;
            if (item) {
                id = item->category;
                kind = item->id;
            }
            Item_FindOwned(id, kind, (const ItemParam **)&item, &number);
        } else if (b) {
            ItemParam *item = (ItemParam *)Shop_GetEquipAt(shop, idx);
            int id = -1, kind = -1;
            if (item) {
                id = item->category;
                kind = item->id;
            }
            Equip_FindOwned(id, kind, (const EquipParam **)&item, &number);
        }
    } else if (params->selling == 1) {
        if (isState) {
            ItemParam *item = 0;
            Item_GetOwned(idx, (const ItemParam **)&item, &number);
        } else if (b) {
            ItemParam *item = 0;
            Equip_GetOwned(idx, (const EquipParam **)&item, (Addr)&number);
        }
    }
    Layout *lay = &shop->listLayout;
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, (Addr)(void *)Layout_FindPart(lay, g_ShopSharNo0106Part), (Vec2 *)&pos);
    pos.x += g_DigitWidth;
    pos.x += 3.0f;
    pos.y -= 2.0f;
    LayoutColor partColor = Layout_GetPartColorNamed(lay, g_ShopSharNo0106Part);
    Number_DrawEx((int *)g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&pos, number, 1, 1,
        partColor.word, 1, 15, 0, 0);
}

void Shop_SetModeImage(Shop *shop)
{
    Layout *layout = &shop->listLayout;
    if (shop->helpTab == 0) {
        Layout_SetPartNamed(layout, g_ShopEqpHelp01Part, 0x1300007);
        return;
    }
    Layout_SetPartNamed(layout, g_ShopEqpHelp01Part, 0x1300008);
}

void Shop_ApplyTransaction(ShopSlot *slot)
{
    if (slot->category >= 0 && slot->id >= 0) {
        int change = slot->money - g_Save.money;
        Money_Add(change);
        Inventory_Add(slot->category, slot->id, slot->count);
        Var_AddClamp(VAR_MONEY_SPENT, abs(change), 0, 0x7FFFFFFE);
        slot->category = -1;
        slot->id = -1;
        slot->count = 0;
        slot->money = 0;
    }
}

struct SurfB {
    char p[0x44];
    VTABLE
    VIRTUAL_DTOR(SurfB);
    VIRTUAL(2, void, Draw, (), (void *), (self));
};

struct Surf : SurfB {
    char q[8];
};

#ifdef CCC_PORT
// From these phases on a box has taken the place of the list.
static bool HasBox(Shop *shop)
{
    return (Shop_IsState(&shop->state, Shop_UpdateItemList_method) && shop->state.phase >= 10) ||
           (Shop_IsState(&shop->state, Shop_UpdateEquipList_method) && shop->state.phase >= 8 &&
               !shop->params.choosingSlot);
}
#endif

void Shop_Draw(Shop *shop)
{
#ifdef CCC_PORT
    WidePlace page(shop->params.choosingSlot ? LABEL_MENU_NUMBERS : HasBox(shop) ? LABEL_MENU_BOX : LABEL_MENU_LIST);
#endif
    Layout *layout = &shop->listLayout;
    Layout_ShowPart(layout, 0x55, 0);
    if (!shop->helpTab) {
        Addr item = 0;
        ShopParams *params = &shop->params;
        if (params->menuRow == 1) {
            int index = params->scroll + params->row;
            if (params->selling == 0) {
                if (params->choosingSlot == 1) {
                    Addr slotEquip;
                    if (params->equipSlot == 0)
                        slotEquip = Equip_GetSlot0();
                    else
                        slotEquip = Equip_GetSlot1();
                    item = slotEquip;
                } else {
                    item = (Addr)Shop_GetEquipAt(shop, index);
                }
            } else if (params->selling == 1) {
                int count = 0;
                Equip_GetOwned(index, (const EquipParam **)&item, (Addr)&count);
            }
            if (Equip_GetSkillName((EquipParam *)item)) {
                Layout_ShowPart(layout, 0x55, 1);
                const char *mpCost = (const char *)Equip_GetSkillData08((EquipParam *)item);
                Vec2A pos;
                pos.x = 0.0f;
                pos.y = 0.0f;
                Vec2A *posPtr = &pos;
                Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopMpNoPart), (Vec2 *)posPtr);
                pos.x -= (*(Size2 *)&g_LayoutTextScale).w * 0.5f;
                pos.y += (*(Size2 *)&g_LayoutTextScale).h * 0.75f;
                LayoutColor partColor = Layout_GetPartColorNamed(layout, g_ShopMpNoPart);
                int color = partColor.word;
                memset(g_ShopNumberText, 0, 0x40);
                sprintf(g_ShopNumberText, s_fmt_02d_3, mpCost);
                Layout_DrawText(
                    layout, (const Vec2 *)&pos, (const Vec2 *)&g_LayoutTextScale, g_ShopNumberText, color, 16, 3);
            }
        }
    }
    Shop_DrawMoney(shop);
    Shop_DrawOwnedCount(shop);
    Shop_DrawCenteredText(shop);
    Shop_DrawDetail(shop);
    Shop_DrawTopMenu(shop);
    Shop_DrawCategoryMenu(shop);
    Shop_DrawItemList(shop);
    Shop_DrawEquipList(shop);
    Shop_DrawConfirm(shop);
    FadeRect_Draw(&shop->fade);
    Layout_Draw(&shop->layout);
    Layout_Draw(layout);
    PopupDialog_Draw(&shop->dialog);
    ScrollBar_Draw(&shop->scrollBar);
    MenuIndicator_Draw(&shop->indicator);
    for (int i = 0; i < 3; i++)
        shop->equipIcons[i].Draw();
    for (int i = 0; i < 2; i++)
        shop->equippedMarks[i].Draw();
    for (int i = 0; i < 7; i++) {
        shop->countMarks[i].Draw();
        shop->listIcons[i].Draw();
        shop->rowBacks[i].Draw();
    }
    for (int i = 0; i < 2; i++) {
        shop->effectIcons[i].Draw();
        shop->skillIcons[i].Draw();
    }
    Surface_Draw(&shop->confirmIcon);
}

inline int NoAlpha(int c)
{
    return ((c >> 16) & 0xFF) << 16 | ((c >> 8) & 0xFF) << 8 | (c & 0xFF);
}

inline void Setup(Surface *surface, int id, int layer, int vis = 1)
{
    Surface_SetResource(surface, id);
    surface->priority = layer;
    surface->enabled = vis;
    surface->color = NoAlpha(surface->color);
}

inline void SetupB(Surface *surface, int id, int layer, bool vis = true)
{
    Surface_SetResource(surface, id);
    surface->enabled = vis;
    surface->priority = layer;
    surface->color = NoAlpha(surface->color);
}

void *Shop_LoadAssets(Shop *menu)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = Shop_vtable;
    Layout_Ctor(&menu->indicator);
    FadeRect_Ctor(&menu->fade, 0xC0000000, 6, 0, 0);
    PopupDialog_Ctor(&menu->dialog);
    ListCursor_Ctor(&menu->cursor);
    ListCursor_Ctor(&menu->cursor2);
    ShopSlot_Init(&menu->slot);
    Layout_Init(&menu->layout);
    Layout_Init(&menu->listLayout);
    __vec_new(menu->equipIcons, 3, 0x50, Surface_Ctor);
    __vec_new(menu->equippedMarks, 2, 0x50, Surface_Ctor);
    __vec_new(menu->countMarks, 7, 0x50, Surface_Ctor);
    __vec_new(menu->listIcons, 7, 0x50, Surface_Ctor);
    __vec_new(menu->rowBacks, 7, 0x50, Surface_Ctor);
    __vec_new(menu->effectIcons, 2, 0x50, Surface_Ctor);
    __vec_new(menu->skillIcons, 2, 0x50, Surface_Ctor);
    Surface_Ctor(&menu->confirmIcon);
    ShopState_Ctor((StateOf<ShopParams> *)&menu->state);
    FileBuf_Ctor(&menu->text);
    ScrollBar_Ctor(&menu->scrollBar);
    menu->cursorPart = 0;
    menu->shopkeeper = 0;
    menu->fDC8 = 0;
    menu->helpTab = 0;
    menu->itemListReady = 0;
    menu->equipListReady = 0;
    menu->confirmOpen = 0;
    menu->limitBuzzed = 0;
    menu->repeatDelay = 4;
    menu->fDD4 = 1;
    menu->fDD5 = 1;
    if (!LayoutRes_Load(s_interface_shop_shop_00_all_dat, 0x403, 1))
        return menu;
    if (!LayoutRes_Load(s_interface_shop_shop_01_all_dat, 0x404, 1))
        return menu;
    if (!LayoutRes_CenterScripts(0x403))
        return menu;
    if (!LayoutRes_CenterScripts(0x404))
        return menu;
    if (!ResTable_Add(s_interface_shop_0000_mob, 0x402))
        return menu;
    if (!ResTable_Add(s_interface_shop_0001_mob, 0x403))
        return menu;
    if (!TexBank_Load((char *)s_interface_shop_shop_00_txb, 0x130, 0))
        return menu;
    if (!FileRef_Load(
            (Addr)s_interface_shop_msg_bin, (FileRef *)(int *)&g_ShopFiles.text.data, (Addr)&g_ShopFiles.text.size))
        return menu;
    Sound_LoadBank(g_Sound, 6);
    unsigned int size = 0;
    void *buf = File_Load(s_interface_shop_shopList_bin, 0, (int *)&size, -1, 0, 0);
    if (buf) {
        g_ShopFiles.stockFile = buf;
        g_ShopFiles.stock = (ShopStock *)buf;
        g_ShopFiles.stockCount = size / 0x1C;
    }
    Task_AddChild(g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    FileRef_Set((PopupDialog *)&menu->text, (*(int *)&g_ShopFiles.text.data), g_ShopFiles.text.size);
    Layout_Setup(&menu->layout, 0x403, 0x402, 0x130, 0, 1);
    Layout_Setup(&menu->listLayout, 0x404, 0x403, 0x130, 0, 1);
    for (unsigned int i = 0; i < 2; i++)
        Layout_SetPartNamed(&menu->layout, g_ShopParts[i].name, g_ShopParts[i].id);
    for (unsigned int i = 0; i < 29; i++)
        Layout_SetPartNamed(&menu->listLayout, g_ShopListParts[i].name, g_ShopListParts[i].id);
    for (unsigned int i = 0; i < 1; i++)
        Layout_ShowPartImageNamed(&menu->layout, g_ShopCursorPart[i], 0);
    for (unsigned int i = 0; i < 16; i++)
        Layout_ShowPartImageNamed(&menu->listLayout, g_ShopHiddenParts[i], 0);
    Layout_SetFlags(&menu->layout, g_LayoutHidden);
    Layout_SetFlags(&menu->layout, g_LayoutUseKeyOffsets);
    Layout_SetFlags(&menu->listLayout, g_LayoutHidden);
    Shop_SetModeImage(menu);
    for (int i = 0; i < 3; i++)
        Setup(&menu->equipIcons[i], 0x1340005, 14);
    for (int i = 0; i < 2; i++)
        Setup(&menu->equippedMarks[i], 0x1340004, 14);
    for (int i = 0; i < 7; i++) {
        Setup(&menu->countMarks[i], 0x1340042, 14);
        Setup(&menu->listIcons[i], 0x1340006, 14);
        Surface *surface = &menu->rowBacks[i];
        SetupB(surface, 0x1340058, 13);
        surface->flags |= g_SurfaceAdditive;
    }
    for (int i = 0; i < 2; i++) {
        Setup(&menu->effectIcons[i], 0x1340006, 14);
        Setup(&menu->skillIcons[i], 0x134000E, 14);
    }
    Setup(&menu->confirmIcon, 0x1340004, 14);
    ScrollBar_SetupEx(&menu->scrollBar, 133.0f, 133.0f, 0xFF92C928, 0.0f, 0xFF293E00, 1, 14);
    MenuIndicator_Init(&menu->indicator);
    menu->shopkeeper = Var_Get(VAR_CHAPTER);
    Shop_PlayFirstVoice(menu);
    Shop_SetState(&menu->state, Shop_UpdateTopMenu_method, 0);
    return menu;
}

inline void Leave(Shop *shop)
{
    Shop_SetPhase(&shop->state, 3);
    Layout_PlayMotion(&shop->layout, 8, 1, 0);
    Shop_SelectNext(shop);
}

static inline void LeaveTopMenu(Shop *shop)
{
    ShopParams r = shop->params;
    if (r.leaving == 1) {
        r.closing = 1;
        r.leaving = 0;
    } else {
        switch (r.selling) {
        case 0:
        case 1:
            Shop_SetState(&shop->state, Shop_UpdateCategoryMenu_method, 0);
            break;
        default:
            r.closing = 1;
            break;
        }
    }
    Shop_SetParam(&shop->state, &r);
}

void Shop_UpdateTopMenu(Shop *shop)
{
    switch (shop->state.phase) {
    case 0: {
        Layout_SetPartNamed(&shop->layout, g_ShopShopCgr02Part, 0x130001C);
        Layout_ClearFlags(&shop->layout, g_LayoutHidden);
        Layout_SetFlags(&shop->listLayout, g_LayoutHidden);
        Layout_ResetParts(&shop->layout);
        ShopParams r = shop->params;
        if (Shop_IsPrevState(&shop->state, Shop_UpdateCategoryMenu_method)) {
            Layout_PlayMotion(&shop->layout, 3, 1, 0);
            Shop_SetPhase(&shop->state, 1);
        } else {
            Layout_ClearFlags(&shop->layout, g_LayoutHidden);
            Layout_PlayMotion(&shop->layout, 0, 1, 0);
            r.selling = 0;
            r.menuRow = 0;
            r.f58 = 0;
            Shop_SetPhase(&shop->state, 1);
            FadeRect_FadeIn(&shop->fade);
        }
        Shop_SetParam(&shop->state, &r);
        Pos2W pos(0.0f, r.selling * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&pos);
        shop->cursorPart = g_ShopSharCsr00Part;
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&pos);
        break;
    }
    case 1:
        if (Layout_GetFrame(&shop->layout) == 11)
            Shop_SelectNext(shop);
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 2);
        break;
    case 2: {
        ShopParams r = shop->params;
        int cur = r.selling;
        int moved = MenuInput_SelectUpDownWrap((Selection *)&cur, 2, 0);
        if (moved == 1) {
            Shop_SelectPrev(shop);
            r.selling = cur;
            Layout_PlayMotion(&shop->layout, 5, 1, 0);
        } else if (moved == 2) {
            Shop_SelectNext(shop);
            r.selling = cur;
            Layout_PlayMotion(&shop->layout, 4, 1, 0);
        }
        Pos2W pos(0.0f, cur * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&pos);
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&pos);
        bool ok = false, back = false;
        if (MenuInput_IsCirclePressed(3)) {
            ok = true;
        } else if (MenuInput_IsCrossPressed(1)) {
            back = true;
            r.leaving = 1;
        }
        Shop_SetParam(&shop->state, &r);
        bool voice = false;
        if (back == true) {
            Leave(shop);
            FadeRect_FadeOut(&shop->fade);
            voice = true;
        } else if (ok == true) {
            switch (r.selling) {
            case 0:
                Leave(shop);
                break;
            case 1:
                Leave(shop);
                break;
            default:
                Leave(shop);
                FadeRect_FadeOut(&shop->fade);
                voice = true;
                break;
            }
        }
        if (voice)
            Shop_PlayCategoryVoice(shop);
        break;
    }
    case 3:
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 4);
        break;
    case 4: {
        LeaveTopMenu(shop);
        break;
    }
    }
}

inline void Leave(Shop *shop, int m)
{
    Shop_SetPhase(&shop->state, 3);
    Layout_PlayMotion(&shop->layout, m, 1, 0);
    ShopPanel_SelectNext(shop);
}

void Shop_UpdateCategoryMenu(Shop *shop)
{
    switch (shop->state.phase) {
    case 0: {
        ShopParams r = shop->params;
        Layout_SetPartNamed(&shop->layout, g_ShopShopCgr02Part, 0x1300030);
        Layout_SetPartNamed(&shop->layout, g_ShopShopTtl00Part, r.selling == 0 ? 0x130002D : 0x130002E);
        Layout_ClearFlags(&shop->layout, g_LayoutHidden);
        Layout_SetFlags(&shop->listLayout, g_LayoutHidden);
        int m = 1;
        if (Shop_IsPrevState(&shop->state, Shop_UpdateItemList_method) ||
            Shop_IsPrevState(&shop->state, Shop_UpdateEquipList_method))
            m = 2;
        Layout_ResetParts(&shop->layout);
        Layout_PlayMotion(&shop->layout, m, 1, 0);
        Pos2W pos(0.0f, r.menuRow * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&pos);
        shop->cursorPart = g_ShopSharCsr00Part;
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&pos);
        Shop_SetPhase(&shop->state, 1);
        break;
    }
    case 1: {
        int m = Layout_GetFrame(&shop->layout);
        int motion = shop->layout.motion;
        if (m == 11 && motion == 2)
            ShopPanel_SelectNext(shop);
    }
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 2);
        break;
    case 2: {
        ShopParams r = shop->params;
        int cur = r.menuRow;
        int moved = MenuInput_SelectUpDownWrap((Selection *)&cur, 2, 0);
        if (moved == 1) {
            ShopPanel_SelectPrev(shop);
            r.menuRow = cur;
            Layout_PlayMotion(&shop->layout, 7, 1, 0);
        } else if (moved == 2) {
            ShopPanel_SelectNext(shop);
            r.menuRow = cur;
            Layout_PlayMotion(&shop->layout, 6, 1, 0);
        }
        Pos2W pos(0.0f, cur * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&pos);
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&pos);
        bool ok = false, back = false;
        if (MenuInput_IsCirclePressed(3)) {
            ok = true;
        } else if (MenuInput_IsCrossPressed(1)) {
            back = true;
            r.leavingCategory.v = 1;
        }
        Shop_SetParam(&shop->state, &r);
        if (back == true) {
            Leave(shop, 10);
        } else if (ok == true) {
            switch (r.menuRow) {
            case 0:
                Leave(shop, 9);
                break;
            default:
                Leave(shop, 10);
                break;
            case 1:
                Leave(shop, 9);
                break;
            }
        }
        break;
    }
    case 3:
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 4);
        break;
    case 4: {
        ShopParams r = shop->params;
        if (r.leavingCategory.v == 1) {
            r.menuRow = 0;
            r.leavingCategory.v = 0;
            Shop_SetState(&shop->state, Shop_UpdateTopMenu_method, 0);
        } else {
            switch (r.menuRow) {
            case 0:
                Shop_SetState(&shop->state, Shop_UpdateItemList_method, 0);
                break;
            case 1:
                Shop_SetState(&shop->state, Shop_UpdateEquipList_method, 0);
                break;
            default:
                r.menuRow = 0;
                Shop_SetState(&shop->state, Shop_UpdateTopMenu_method, 0);
                break;
            }
        }
        r.scroll = 0;
        r.row = 0;
        Shop_SetParam(&shop->state, &r);
        break;
    }
    }
}

inline void Hide(Surface *surface)
{
    surface->flags |= g_SurfaceHidden;
}

static inline void MoveItemCursor(Shop *shop, ShopParams &params, int count, int rows, unsigned char &wrapped)
{
    unsigned int direction = ListCursor_Update(&shop->cursor, count, rows, &wrapped);
    if (direction) {
        params.scroll = shop->cursor.index - shop->cursor.row;
        params.row = shop->cursor.row;
        if (direction == 2) {
            if (wrapped)
                ScrollBar_ToTop(&shop->scrollBar);
            else
                ScrollBar_ScrollDown(&shop->scrollBar, 1);
        } else if (direction == 1) {
            if (wrapped)
                ScrollBar_ToEnd(&shop->scrollBar);
            else
                ScrollBar_ScrollUp(&shop->scrollBar, 1);
        }
    }
}

static inline void ChooseItemToSell(Shop *shop, ShopParams &params, ItemParam *&item, int &count)
{
    if (Item_GetOwned(params.scroll + params.row, (const ItemParam **)&item, &count)) {
        if (Shop_CanSellItem(item) == 1) {
            params.itemCategory = item->category;
            params.itemId = item->id;
            params.quantity = 1;
            Se_Play(SE_CONFIRM);
            Shop_SetPhase(&shop->state, 6);
        } else {
            Se_Play(SE_REFUSED);
        }
    }
}

static inline void LeaveItemConfirm(Shop *shop)
{
    shop->confirmOpen = 1;
    if (Layout_IsMotionStop(&shop->listLayout)) {
        ShopParams r = shop->params;
        r.itemCategory = -1;
        r.itemId = -1;
        r.quantity = 1;
        Shop_SetParam(&shop->state, &r);
        Shop_SetPhase(&shop->state, 1);
    }
}

static inline void WaitForItemListOpen(Shop *shop)
{
    shop->itemListReady = 1;
    if (Layout_IsMotionStop(&shop->listLayout)) {
        ShopParams *shopParams = &shop->params;
        if (shopParams->selling == 0)
            Shop_SetPhase(&shop->state, 3);
        else
            Shop_SetPhase(&shop->state, 4);
    }
}

static inline void WaitForItemListMotion(Shop *shop)
{
    shop->itemListReady = 1;
    if (Layout_IsMotionStop(&shop->listLayout)) {
        ShopParams *shopParams = &shop->params;
        if (shopParams->itemCategory < 0 && shopParams->itemId < 0)
            Shop_SetState(&shop->state, Shop_UpdateCategoryMenu_method, 0);
        else
            Shop_SetPhase(&shop->state, 10);
    }
}

static inline void WaitForItemConfirm(Shop *shop)
{
    if (Layout_IsMotionStop(&shop->listLayout)) {
        ShopParams *shopParams = &shop->params;
        if (shopParams->selling == 0)
            Shop_SetPhase(&shop->state, 12);
        else
            Shop_SetPhase(&shop->state, 13);
    }
    shop->confirmOpen = 1;
}

FORCE_INLINE void ConfirmItemSale(Shop *shop)
{
    ShopParams *shopParams = &shop->params;
    ItemParam *item = 0;
    int owned = 0;
    Item_FindOwned(shopParams->itemCategory, shopParams->itemId, (const ItemParam **)&item, &owned);
    bool done = false;
    bool cancel = false;
    if (MenuInput_IsCirclePressed(3)) {
        done = true;
        Se_Play(0x1BC);
        Shop_PlayRandomVoice5(shop);
        int quantity = shopParams->quantity;
        int money = item->sellPrice;
        money *= quantity;
        Save *save = &g_Save;
        money = save->money + money;
        ShopSlot_Set(&shop->slot, money, shopParams->itemCategory, shopParams->itemId, -quantity);
    } else if (MenuInput_IsCrossPressed(1)) {
        done = true;
        cancel = true;
    } else {
        if (item) {
            Shop_UpdateCount(shop, owned, item->sellPrice, item->category, item->id);
            shop->confirmOpen = 1;
        }
    }
    if (done) {
        if (cancel) {
            ShopParams params = shop->params;
            params.itemCategory = -1;
            params.itemId = -1;
            Shop_SetParam(&shop->state, &params);
        }
        Shop_SetPhase(&shop->state, 14);
    }
}

void Shop_UpdateItemList(Shop *shop)
{
    for (int i = 0; i < 7; i++) {
        Hide(&shop->countMarks[i]);
        Hide(&shop->listIcons[i]);
        Hide(&shop->rowBacks[i]);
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
        WaitForItemListOpen(shop);
        break;
    case 3: {
        shop->itemListReady = 1;
        ShopParams params = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            ItemParam *entry = (ItemParam *)Shop_GetItemAt(shop, params.scroll + params.row);
            if (entry) {
                if (Shop_IsItemEntryKind2(shop, entry) == 1) {
                    Se_Play(SE_REFUSED);
                    Shop_SetPhase(&shop->state, 8);
                } else if (Shop_CanBuyItem(entry, params.quantity, 0) == 1) {
                    ItemParam *item = 0;
                    int count = 0;
                    Item_FindOwned(entry->category, entry->id, (const ItemParam **)&item, &count);
                    if (count < 99) {
                        params.itemCategory = entry->category;
                        params.itemId = entry->id;
                        params.quantity = 1;
                        Se_Play(SE_CONFIRM);
                        Shop_SetPhase(&shop->state, 6);
                    }
                } else {
                    if (!Shop_IsStockFull(entry->category, entry->id) && !Shop_IsSoldOut(entry->category, entry->id))
                        Shop_PlayCharacterVoice(shop);
                    Se_Play(SE_REFUSED);
                }
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(&shop->state, 5);
            params.itemCategory = -1;
            params.itemId = -1;
        } else if (MenuInput_IsSquarePressed(1)) {
            shop->helpTab = !shop->helpTab;
            Shop_SetModeImage(shop);
        } else {
            int count = Shop_CountStockedItems(shop);
            int rows = count;
            if (rows >= 8)
                rows = 7;
            if (count < 7) {
                MenuInput_ScrollList(&params.scroll, &params.row, count, rows);
            } else {
                unsigned char wrapped = 0;
                MoveItemCursor(shop, params, count, rows, wrapped);
            }
        }
        Shop_SetParam(&shop->state, &params);
        Pos2 pos(0.0f, params.row * 19.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)&pos);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&pos);
        break;
    }
    case 4: {
        shop->itemListReady = 1;
        ShopParams params = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            ItemParam *entry = 0;
            int count = 0;
            ChooseItemToSell(shop, params, entry, count);
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(&shop->state, 5);
            params.itemCategory = -1;
            params.itemId = -1;
        } else if (MenuInput_IsSquarePressed(1)) {
            shop->helpTab = !shop->helpTab;
            Shop_SetModeImage(shop);
        } else {
            int count = Item_CountOwned();
            int rows = count;
            if (rows >= 8)
                rows = 7;
            if (count < 7) {
                MenuInput_ScrollList(&params.scroll, &params.row, count, rows);
            } else {
                unsigned char wrapped = 0;
                MoveItemCursor(shop, params, count, rows, wrapped);
            }
        }
        Shop_SetParam(&shop->state, &params);
        Pos2 pos(0.0f, params.row * 19.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)&pos);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&pos);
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
        WaitForItemListMotion(shop);
        break;
    case 8: {
        shop->itemListReady = 1;
        PopupDialog_SetNoPause(&shop->dialog, 0);
        PopupDialog_SetLayer(&shop->dialog, 1);
        int id = 10;
        PopupDialog_SetMode(&shop->dialog, 1);
        PopupDialog_SetText(&shop->dialog, (const char *)Chunk_Find(&shop->text, id), 0);
        Shop_SetPhase(&shop->state, 9);
        break;
    }
    case 9:
        shop->itemListReady = 1;
        if (!shop->dialog.state)
            Shop_SetPhase(&shop->state, 3);
        break;
    case 10: {
        Layout_PlayMotion(&shop->listLayout, 1, 1, 0);
        Shop_SetPhase(&shop->state, 11);
        const char *mark = g_ShopSharCsr02Part;
        shop->limitBuzzed = 0;
        shop->cursorPart = mark;
        break;
    }
    case 11:
        WaitForItemConfirm(shop);
        break;
    case 12: {
        ShopParams *shopParams = &shop->params;
        ItemParam *item = 0;
        int count = 0;
        Item_FindOwned(shopParams->itemCategory, shopParams->itemId, (const ItemParam **)&item, &count);
        bool done = false;
        bool cancel = false;
        if (MenuInput_IsCirclePressed(-1)) {
            int cost;
            done = true;
            cost = 0;
            if (Shop_CanBuyItem(item, shopParams->quantity, &cost) == 1) {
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
                int oldQuantity = shopParams->quantity;
                Shop_UpdateCount(shop, count, item->price, item->category, item->id);
                ShopParams params = shop->params;
                int quantity = params.quantity;
                if (g_Save.money - item->price * quantity < 0)
                    params.quantity = oldQuantity;
                Shop_SetParam(&shop->state, &params);
                shop->confirmOpen = 1;
            }
        }
        if (done) {
            if (cancel) {
                ShopParams params = shop->params;
                params.itemCategory = -1;
                params.itemId = -1;
                Shop_SetParam(&shop->state, &params);
            }
            Shop_SetPhase(&shop->state, 14);
        }
        break;
    }
    case 13: {
        ConfirmItemSale(shop);
        break;
    }
    case 14:
        shop->confirmOpen = 1;
        Layout_PlayMotion(&shop->listLayout, 6, 1, 0);
        Shop_SetPhase(&shop->state, 15);
        break;
    case 15:
        LeaveItemConfirm(shop);
        break;
    }
}

static inline void FinishEquipSlotMotion(Shop *shop)
{
    if (Layout_IsMotionStop(&shop->listLayout)) {
        ShopParams r = shop->params;
        r.choosingSlot = 0;
        r.itemCategory = -1;
        r.itemId = -1;
        r.quantity = 1;
        Shop_SetParam(&shop->state, &r);
        Shop_SetPhase(&shop->state, 1);
    } else {
        Shop_DrawEquipSlots(shop);
    }
}

static inline void FinishEquipTransaction(Shop *shop, ShopParams &r)
{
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

FORCE_INLINE void HandleEquipSlotInput(Shop *shop)
{
    if (MenuInput_IsCirclePressed(-1)) {
        ShopParams *shopParams = &shop->params;
        int sel = shopParams->equipSlot;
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
            r.equipSlot = !r.equipSlot;
        Shop_SetParam(&shop->state, &r);
        ShopParams *shopParams = &shop->params;
        Pos2 pos(0.0f, shopParams->equipSlot * 23.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopEquipListShar32x3200Part2, (const Vec2 *)&pos);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&pos);
    }
    Shop_DrawEquipSlots(shop);
}

static inline void MoveEquipListCursor(Shop *shop, ShopParams &params, int count, int rows, unsigned char &wrapped)
{
    unsigned int direction = ListCursor_Update(&shop->cursor2, count, rows, &wrapped);
    if (direction) {
        params.scroll = shop->cursor2.index - shop->cursor2.row;
        params.row = shop->cursor2.row;
        if (direction == 2) {
            if (wrapped)
                ScrollBar_ToTop(&shop->scrollBar);
            else
                ScrollBar_ScrollDown(&shop->scrollBar, 1);
        } else if (direction == 1) {
            if (wrapped)
                ScrollBar_ToEnd(&shop->scrollBar);
            else
                ScrollBar_ScrollUp(&shop->scrollBar, 1);
        }
    }
}

static inline void HideEquipList(Shop *shop)
{
    for (int i = 0; i < 7; i++) {
        Hide(&shop->countMarks[i]);
        Hide(&shop->listIcons[i]);
        Hide(&shop->rowBacks[i]);
    }
    for (int i = 0; i < 3; i++)
        Hide(&shop->equipIcons[i]);
    for (int i = 0; i < 2; i++)
        Hide(&shop->equippedMarks[i]);
    Layout_ClearPartColorOverrideNamed(&shop->listLayout, g_ShopSlot01Part);
    Layout_ClearPartColorOverrideNamed(&shop->listLayout, g_ShopSlot02Part);
    shop->equipListReady = 0;
    shop->confirmOpen = 0;
}

FORCE_INLINE void OpenEquipSlots(Shop *shop)
{
    ShopParams r = shop->params;
    r.equipSlot = 0;
    r.choosingSlot = 1;
    Shop_SetParam(&shop->state, &r);
    shop->cursorPart = g_ShopSharCsr00Part;
    Pos2 pos(0.0f, r.equipSlot * 23.0f);
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopEquipListShar32x3200Part, (const Vec2 *)&pos);
    Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&pos);
    Layout_PlayMotion(&shop->listLayout, 3, 1, 0);
    Shop_SetPhase(&shop->state, 22);
}

static inline void ChooseEquipToSell(Shop *shop, ShopParams &params, EquipParam *&equip, int &count)
{
    if (Equip_GetOwned(params.scroll + params.row, (const EquipParam **)&equip, (Addr)&count)) {
        if (Shop_CanSellEquip(equip)) {
            params.itemCategory = equip->category;
            params.itemId = equip->id;
            params.quantity = 1;
            Se_Play(SE_CONFIRM);
            Shop_SetPhase(&shop->state, 6);
        } else {
            Se_Play(SE_REFUSED);
        }
    }
}

static inline void HandleEquipYesNo(Shop *shop, ShopParams &r)
{
    if (MenuInput_IsCirclePressed(3)) {
        if (r.keepSelected == 0)
            Shop_SetPhase(&shop->state, 17);
        else
            Shop_SetPhase(&shop->state, 18);
    } else if (MenuInput_IsCrossPressed(1)) {
        r.keepSelected = 1;
    } else if (MenuInput_IsUpDownPressed()) {
        r.keepSelected = !r.keepSelected;
    }
}

static inline void WaitForEquipListOpen(Shop *shop)
{
    shop->equipListReady = 1;
    if (Layout_IsMotionStop(&shop->listLayout)) {
        ShopParams *shopParams = &shop->params;
        if (shopParams->selling == 0)
            Shop_SetPhase(&shop->state, 3);
        else
            Shop_SetPhase(&shop->state, 4);
    }
}

static inline void WaitForEquipListMotion(Shop *shop)
{
    shop->equipListReady = 1;
    if (Layout_IsMotionStop(&shop->listLayout)) {
        ShopParams *shopParams = &shop->params;
        if (shopParams->itemCategory < 0 && shopParams->itemId < 0)
            Shop_SetState(&shop->state, Shop_UpdateCategoryMenu_method, 0);
        else
            Shop_SetPhase(&shop->state, 8);
    }
}

static inline void WaitForEquipConfirm(Shop *shop)
{
    if (Layout_IsMotionStop(&shop->listLayout)) {
        ShopParams *shopParams = &shop->params;
        if (shopParams->selling == 0)
            Shop_SetPhase(&shop->state, 10);
        else
            Shop_SetPhase(&shop->state, 11);
    }
    shop->confirmOpen = 1;
}

void Shop_UpdateEquipList(Shop *shop)
{
    HideEquipList(shop);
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
        WaitForEquipListOpen(shop);
        break;
    case 3: {
        shop->equipListReady = 1;
        ShopParams params = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            EquipParam *entry = (EquipParam *)Shop_GetEquipAt(shop, params.scroll + params.row);
            if (entry) {
                if (Shop_CanBuyEquip(entry, params.quantity, 0) == 1) {
                    EquipParam *item = 0;
                    int count = 0;
                    Equip_FindOwned(entry->category, entry->id, (const EquipParam **)&item, &count);
                    if (count < 99) {
                        params.itemCategory = entry->category;
                        params.itemId = entry->id;
                        params.quantity = 1;
                        Se_Play(SE_CONFIRM);
                        Shop_SetPhase(&shop->state, 6);
                    }
                } else {
                    if (!Shop_IsStockFull(entry->category, entry->id) && !Shop_IsSoldOut(entry->category, entry->id))
                        Shop_PlayCharacterVoice(shop);
                    Se_Play(SE_REFUSED);
                }
            }
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(&shop->state, 5);
            params.itemCategory = -1;
            params.itemId = -1;
        } else if (MenuInput_IsSquarePressed(1)) {
            shop->helpTab = !shop->helpTab;
            Shop_SetModeImage(shop);
        } else {
            int count = Shop_CountStockedEquips(shop);
            int rows = count;
            if (rows >= 8)
                rows = 7;
            if (count < 7) {
                MenuInput_ScrollList(&params.scroll, &params.row, count, rows);
            } else {
                unsigned char wrapped = 0;
                MoveEquipListCursor(shop, params, count, rows, wrapped);
            }
        }
        Shop_SetParam(&shop->state, &params);
        Pos2 offset(0.0f, params.row * 19.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)&offset);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&offset);
        break;
    }
    case 4: {
        shop->equipListReady = 1;
        ShopParams params = shop->params;
        if (MenuInput_IsCirclePressed(-1)) {
            EquipParam *entry = 0;
            int count = 0;
            ChooseEquipToSell(shop, params, entry, count);
        } else if (MenuInput_IsCrossPressed(1)) {
            Shop_SetPhase(&shop->state, 5);
            params.itemCategory = -1;
            params.itemId = -1;
            params.quantity = 1;
        } else if (MenuInput_IsSquarePressed(1)) {
            shop->helpTab = !shop->helpTab;
            Shop_SetModeImage(shop);
        } else {
            int count = Equip_CountOwnedAll();
            int rows = count;
            if (rows >= 8)
                rows = 7;
            if (count < 7) {
                MenuInput_ScrollList(&params.scroll, &params.row, count, rows);
            } else {
                unsigned char wrapped = 0;
                MoveEquipListCursor(shop, params, count, rows, wrapped);
            }
        }
        Shop_SetParam(&shop->state, &params);
        Pos2 offset(0.0f, params.row * 19.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)&offset);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&offset);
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
        WaitForEquipListMotion(shop);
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
        WaitForEquipConfirm(shop);
        break;
    case 10: {
        ShopParams params = shop->params;
        EquipParam *item = 0;
        int count = 0;
        Equip_FindOwned(params.itemCategory, params.itemId, (const EquipParam **)&item, &count);
        bool done = false;
        bool cancel = false;
        if (item) {
            if (MenuInput_IsCirclePressed(-1)) {
                int cost;
                done = true;
                cost = 0;
                if (Shop_CanBuyEquip(item, params.quantity, &cost) == 1) {
                    Se_Play(0x1BC);
                    Shop_PlayRandomVoice3(shop);
                    Shop_SetSoldOut(params.itemCategory, params.itemId);
                    ShopSlot_Set(&shop->slot, cost, params.itemCategory, params.itemId, params.quantity);
                }
            } else if (MenuInput_IsCrossPressed(1)) {
                done = true;
                cancel = true;
            } else {
                int oldQuantity = params.quantity;
                Shop_UpdateCount(shop, count, item->price, item->category, item->id);
                ShopParams changed = shop->params;
                int quantity = changed.quantity;
                if (g_Save.money - item->price * quantity < 0)
                    changed.quantity = oldQuantity;
                Shop_SetParam(&shop->state, &changed);
                shop->confirmOpen = 1;
            }
        }
        if (done) {
            if (cancel == true) {
                ShopParams params = shop->params;
                params.itemCategory = -1;
                params.itemId = -1;
                Shop_SetParam(&shop->state, &params);
            }
            Shop_SetPhase(&shop->state, 12);
        }
        break;
    }
    case 11: {
        EquipParam *item = 0;
        ShopParams *shopParams = &shop->params;
        int count = 0;
        Equip_FindOwned(shopParams->itemCategory, shopParams->itemId, (const EquipParam **)&item, &count);
        if (Equip_IsEquipped((EquipEntry *)item))
            count--;
        bool done = false;
        bool cancel = false;
        if (item) {
            if (MenuInput_IsCirclePressed(3)) {
                done = true;
                Se_Play(0x1BC);
                Shop_PlayRandomVoice5(shop);
                int k = shopParams->quantity;
                int finalMoney = item->sellPrice;
                finalMoney *= k;
                Save *save = &g_Save;
                finalMoney = save->money + finalMoney;
                ShopSlot_Set(&shop->slot, finalMoney, shopParams->itemCategory, shopParams->itemId, -k);
            } else if (MenuInput_IsCrossPressed(1)) {
                done = true;
                cancel = true;
            } else {
                Shop_UpdateCount(shop, count, item->sellPrice, item->category, item->id);
                shop->confirmOpen = 1;
            }
        }
        if (done) {
            if (cancel) {
                ShopParams params = shop->params;
                params.itemCategory = -1;
                params.itemId = -1;
                Shop_SetParam(&shop->state, &params);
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
            ShopParams params = shop->params;
            FinishEquipTransaction(shop, params);
        }
        break;
    case 14: {
        ShopParams params = shop->params;
        params.keepSelected = 0;
        Shop_SetParam(&shop->state, &params);
        Pos2 offset(0.0f, params.keepSelected * 19.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3203Part, (const Vec2 *)&offset);
        shop->cursorPart = g_ShopSharCsr01Part;
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&offset);
        Layout_PlayMotion(&shop->listLayout, 2, 1, 0);
        Shop_SetPhase(&shop->state, 15);
        break;
    }
    case 15:
        if (Layout_IsMotionStop(&shop->listLayout))
            Shop_SetPhase(&shop->state, 16);
        break;
    case 16: {
        ShopParams params = shop->params;
        HandleEquipYesNo(shop, params);
        Shop_SetParam(&shop->state, &params);
        Pos2 offset(0.0f, params.keepSelected * 19.0f);
        Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3203Part, (const Vec2 *)&offset);
        Layout_SetPartOffsetNamed(&shop->listLayout, shop->cursorPart, (const Vec2 *)&offset);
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
            if (shopParams->keepSelected == 0)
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
        OpenEquipSlots(shop);
        break;
    }
    case 22:
        Shop_DrawEquipSlots(shop);
        if (Layout_IsMotionStop(&shop->listLayout))
            Shop_SetPhase(&shop->state, 23);
        break;
    case 23:
        HandleEquipSlotInput(shop);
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
        FinishEquipSlotMotion(shop);
        break;
    }
}

void Shop_PlayFirstVoice(Shop *menu)
{
    int voice = -1;
    switch (menu->shopkeeper) {
    case 1:
        if (!Flag_Get(FLAG_SHOPKEEPER1_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER1_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A51 : 0x2A49;
        }
        break;
    case 2:
        if (!Flag_Get(FLAG_SHOPKEEPER2_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER2_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A52 : 0x2A4A;
        }
        break;
    case 3:
        if (!Flag_Get(FLAG_SHOPKEEPER3_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER3_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A53 : 0x2A4B;
        }
        break;
    case 4:
        if (!Flag_Get(FLAG_SHOPKEEPER4_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER4_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A54 : 0x2A4C;
        }
        break;
    case 5:
        if (!Flag_Get(FLAG_SHOPKEEPER5_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER5_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A55 : 0x2A4D;
        }
        break;
    case 6:
        if (!Flag_Get(FLAG_SHOPKEEPER6_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER6_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A56 : (g_Save.playerId == 0 ? 0x2A4E : 0x2A4F);
        }
        break;
    case 7:
        if (!Flag_Get(0x58B))
            return;
        if (!Flag_Get(FLAG_SHOPKEEPER7_GREETED)) {
            Flag_Set(FLAG_SHOPKEEPER7_GREETED, 1);
            voice = g_Save.servantId == CHARA_GILGAMESH ? 0x2A57 : 0x2A50;
        }
        break;
    }
    if (voice < 0) {
        voice = 0x2A58;
        Flag_Set(FLAG_SHOPKEEPER1_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER2_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER3_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER4_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER5_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER6_GREETED, 0);
        Flag_Set(FLAG_SHOPKEEPER7_GREETED, 0);
    }
    int delay = 0;
    Sound_PlayVoice(g_Sound, voice, 1, delay, 0, 127);
}

struct __attribute__((aligned(16))) V3 {
    float x, y, z;

    V3()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

inline void SetColor(Surface *surface, int color)
{
    surface->color = color;
}

inline void SetPos(Surface *surface, const Pos2W &pos)
{
    surface->pos = pos;
}

inline void Show(Surface *surface)
{
    surface->flags &= ~g_SurfaceHidden;
}

inline Pos2W Add(const Pos2W &pos, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Add(&pos, &b);
    return r;
}

inline void Rgb2(LayoutColor &color, int r, int g, int b)
{
    color.rgba[0] = r;
    color.rgba[1] = g;
    color.rgba[2] = b;
}

inline void Rgbu(LayoutColor &color, unsigned int v)
{
    Rgb2(color, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF);
}

static inline void ColorBuyableItemRow(
    Shop *shop, ShopParams *params, int row, ItemParam *item, LayoutColor &color, LayoutColor &countColor)
{
    if (!Shop_CanBuyItem(item, params->quantity, 0) || Shop_IsItemEntryKind2(shop, item) == 1) {
        unsigned int shopDisabledColor = g_ShopDisabledColor;
        Rgbu(color, shopDisabledColor);
        Rgbu(countColor, shopDisabledColor);
        SetColor(&shop->countMarks[row], countColor.word);
        SetColor(&shop->listIcons[row], color.word);
        SetColor(&shop->rowBacks[row], color.word);
    } else {
        SetColor(&shop->listIcons[row], color.word);
        SetColor(&shop->rowBacks[row], color.word);
        if (row == params->row) {
            countColor.rgba[0] = 13;
            color.rgba[0] = 13;
            countColor.rgba[1] = 48;
            color.rgba[1] = 48;
            countColor.rgba[2] = 72;
            color.rgba[2] = 72;
        }
        SetColor(&shop->countMarks[row], countColor.word);
    }
}

static inline void ColorSellableItemRow(
    Shop *shop, ShopParams *shopParams, int row, ItemParam *item, LayoutColor &color, LayoutColor &countColor)
{
    if (!Shop_CanSellItem(item)) {
        unsigned int shopDisabledColor = g_ShopDisabledColor;
        Rgbu(color, shopDisabledColor);
        Rgbu(countColor, shopDisabledColor);
        SetColor(&shop->countMarks[row], countColor.word);
        SetColor(&shop->listIcons[row], color.word);
        SetColor(&shop->rowBacks[row], color.word);
    } else {
        SetColor(&shop->listIcons[row], color.word);
        SetColor(&shop->rowBacks[row], color.word);
        if (row == shopParams->row) {
            countColor.rgba[0] = 13;
            color.rgba[0] = 13;
            countColor.rgba[1] = 48;
            color.rgba[1] = 48;
            countColor.rgba[2] = 72;
            color.rgba[2] = 72;
        }
        SetColor(&shop->countMarks[row], countColor.word);
    }
}

static inline void DrawNoData(Shop *shop, const char *const &part, Pos2W &pos, LayoutColor &color)
{
    Layout_ReadPartPos(&shop->listLayout, part, pos);
    color = Layout_GetPartColorNamed(&shop->listLayout, part);
    Layout_DrawText(
        &shop->listLayout, (const Vec2 *)&pos, (const Vec2 *)&g_LayoutTextScale, "-NO DATA-", color.word, 16, 3);
}

static inline void SubtractPartOffset(Shop *shop, const char *const &part, Pos2W &pos, V3 &offset)
{
    Layout_GetPartOffset3Named(&shop->listLayout, part, (Vec3W *)&offset);
    pos.x -= offset.x;
    pos.y -= offset.y;
}

static inline void ShowRow(Shop *shop, int i)
{
    Show(&shop->countMarks[i]);
    Show(&shop->listIcons[i]);
    Show(&shop->rowBacks[i]);
}

static inline void MoveToFirstDigit(Pos2W &pos)
{
    pos.x -= g_DigitWidth * 7.0f + g_DigitWidth;
    pos.x -= 2.0f;
    pos.y -= 2.0f;
}

static inline void PlaceInRow(Pos2W &pos, Pos2W &firstPos, int i)
{
    pos.x = firstPos.x;
    pos.y = firstPos.y;
    pos.y += i * 19.0f;
}

static inline void DrawRowName(Shop *shop, const char *name, LayoutColor &color, Pos2W &pos, Pos2W &shift)
{
    Layout_DrawText(&shop->listLayout, (const Vec2 *)&pos, (const Vec2 *)&g_LayoutTextScale, name, color.word, 0, 3);
    shift.y += 19.0f;
}

static inline void PlaceDown(Surface *surface, Pos2W &pos)
{
    SetPos(surface, pos);
    pos.y += 19.0f;
}

void Shop_DrawItemList(Shop *shop)
{
    if (!Shop_IsState(&shop->state, Shop_UpdateItemList_method))
        return;
    if (!shop->itemListReady)
        return;
    Pos2W countPos(0.0f, 0.0f);
    Layout_ReadPartPos(&shop->listLayout, g_ShopItemListSharPpt03Part, countPos);
    Pos2W iconPos(0.0f, 0.0f);
    Layout_ReadPartPos(&shop->listLayout, g_ShopItemListItemIcon03Part, iconPos);
    ShopParams *shopParams = &shop->params;
    if (shopParams->selling == 0) {
        Pos2W step(-8.0f, 0.0f);
        Pos2W pricePos(0.0f, 0.0f);
        Layout_ReadPartPos(&shop->listLayout, g_ShopItemListSharNo0108Part, pricePos);
        MoveToFirstDigit(pricePos);
        LayoutColor priceColor = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListSharNo0108Part);
        Pos2W framePos(0.0f, 0.0f);
        Layout_ReadPartPos(&shop->listLayout, g_ShopItemListSharCsr03Part2, framePos);
        V3 offset;
        SubtractPartOffset(shop, g_ShopItemListSharCsr03Part2, framePos, offset);
        int count = Shop_CountStockedItems(shop);
        if (8 <= count)
            count = 7;
        if (count <= 0) {
            Pos2W noDataPos(0.0f, 0.0f);
            LayoutColor noDataColor;
            DrawNoData(shop, g_ShopItemListFont06Part, noDataPos, noDataColor);
        } else {
            ShopParams *params = shopParams;
            for (int i = 0; i < count; i++) {
                ItemParam *item = (ItemParam *)Shop_GetItemAt(shop, params->scroll + i);
                if (item) {
                    Pos2W textPos;
                    Pos2W size;
                    Pos2W namePos(0.0f, 0.0f);
                    Layout_ReadPartPos(&shop->listLayout, g_ShopItemListFont06Part, namePos);
                    LayoutColor color = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListFont06Part);
                    LayoutColor countColor = priceColor;
                    ColorBuyableItemRow(shop, params, i, item, color, countColor);
                    PlaceDown(&shop->countMarks[i], countPos);
                    Surface_SetResource(&shop->listIcons[i], Item_GetIconImage(item->category, item->id));
                    PlaceDown(&shop->listIcons[i], iconPos);
                    PlaceDown(&shop->rowBacks[i], framePos);
                    textPos = Add(namePos, step);
                    DrawRowName(shop, item->name, color, textPos, step);
                    Pos2W digitPos;
                    PlaceInRow(digitPos, pricePos, i);
                    size = DigitSize();
                    Number_DrawEx(g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&digitPos, item->price, 6, 1,
                        countColor.word, 1, 15, 0, 0);
                    ShowRow(shop, i);
                }
            }
        }
    } else if (shopParams->selling == 1) {
        int count = Item_CountOwned();
        if (count >= 8)
            count = 7;
        Pos2W step(-8.0f, 0.0f);
        Pos2W pricePos(0.0f, 0.0f);
        Layout_ReadPartPos(&shop->listLayout, g_ShopItemListSharNo0108Part2, pricePos);
        MoveToFirstDigit(pricePos);
        LayoutColor priceColor = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListSharNo0108Part2);
        Pos2W framePos(0.0f, 0.0f);
        Layout_ReadPartPos(&shop->listLayout, g_ShopItemListSharCsr03Part3, framePos);
        V3 offset;
        SubtractPartOffset(shop, g_ShopItemListSharCsr03Part3, framePos, offset);
        if (count <= 0) {
            Pos2W noDataPos(0.0f, 0.0f);
            LayoutColor noDataColor;
            DrawNoData(shop, g_ShopItemListFont06Part2, noDataPos, noDataColor);
        } else {
            for (int i = 0; i < count; i++) {
                ItemParam *item = 0;
                int quantity = 0;
                if (Item_GetOwned(shopParams->scroll + i, (const ItemParam **)&item, &quantity)) {
                    Pos2W textPos;
                    Pos2W size;
                    Pos2W namePos(0.0f, 0.0f);
                    Layout_ReadPartPos(&shop->listLayout, g_ShopItemListFont06Part2, namePos);
                    LayoutColor color = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListFont06Part2);
                    LayoutColor countColor = priceColor;
                    ColorSellableItemRow(shop, shopParams, i, item, color, countColor);
                    PlaceDown(&shop->countMarks[i], countPos);
                    Surface_SetResource(&shop->listIcons[i], Item_GetIconImage(item->category, item->id));
                    PlaceDown(&shop->listIcons[i], iconPos);
                    PlaceDown(&shop->rowBacks[i], framePos);
                    textPos = Add(namePos, step);
                    DrawRowName(shop, item->name, color, textPos, step);
                    Pos2W digitPos;
                    PlaceInRow(digitPos, pricePos, i);
                    size = DigitSize();
                    Number_DrawEx(g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&digitPos, item->sellPrice, 6, 1,
                        countColor.word, 1, 15, 0, 0);
                    ShowRow(shop, i);
                }
            }
        }
    }
}

inline void Sub(Pos2W &pos, float x, float y)
{
    pos.x -= x;
    pos.y -= y;
}

inline void Sub(Pos2W &d, const Pos2W &o)
{
    d.x -= o.x;
    d.y -= o.y;
}

static inline void ColorBuyableEquipRow(
    Shop *shop, ShopParams *shopParams, int row, EquipParam *equip, LayoutColor &color, LayoutColor &countColor)
{
    if (!Shop_CanBuyEquip(equip, shopParams->quantity, 0)) {
        unsigned int shopDisabledColor = g_ShopDisabledColor;
        Rgbu(color, shopDisabledColor);
        Rgbu(countColor, shopDisabledColor);
        SetColor(&shop->countMarks[row], countColor.word);
        SetColor(&shop->listIcons[row], color.word);
        SetColor(&shop->rowBacks[row], color.word);
    } else {
        SetColor(&shop->listIcons[row], color.word);
        SetColor(&shop->rowBacks[row], color.word);
        if (row == shopParams->row) {
            countColor.rgba[0] = 13;
            color.rgba[0] = 13;
            countColor.rgba[1] = 48;
            color.rgba[1] = 48;
            countColor.rgba[2] = 72;
            color.rgba[2] = 72;
        }
        SetColor(&shop->countMarks[row], countColor.word);
    }
}

static inline void ColorSellableEquipRow(
    Shop *shop, ShopParams *shopParams, int row, EquipParam *equip, LayoutColor &color, LayoutColor &countColor)
{
    if (!Shop_CanSellEquip(equip)) {
        unsigned int shopDisabledColor = g_ShopDisabledColor;
        Rgbu(color, shopDisabledColor);
        Rgbu(countColor, shopDisabledColor);
        SetColor(&shop->countMarks[row], countColor.word);
        SetColor(&shop->listIcons[row], color.word);
        SetColor(&shop->rowBacks[row], color.word);
    } else {
        SetColor(&shop->listIcons[row], color.word);
        SetColor(&shop->rowBacks[row], color.word);
        if (row == shopParams->row) {
            countColor.rgba[0] = 13;
            color.rgba[0] = 13;
            countColor.rgba[1] = 48;
            color.rgba[1] = 48;
            countColor.rgba[2] = 72;
            color.rgba[2] = 72;
        }
        SetColor(&shop->countMarks[row], countColor.word);
    }
}

void Shop_DrawEquipList(Shop *shop)
{
    if (!Shop_IsState(&shop->state, Shop_UpdateEquipList_method))
        return;
    if (!shop->equipListReady)
        return;
    Pos2W countPos(0.0f, 0.0f);
    Layout_ReadPartPos(&shop->listLayout, g_ShopEquipListSharPpt03Part, countPos);
    Pos2W iconPos(0.0f, 0.0f);
    Layout_ReadPartPos(&shop->listLayout, g_ShopEquipListItemIcon03Part, iconPos);
    ShopParams *shopParams = &shop->params;
    if (shopParams->selling == 0) {
        Pos2W step(-8.0f, 0.0f);
        Pos2W pricePos(0.0f, 0.0f);
        Layout_ReadPartPos(&shop->listLayout, g_ShopEquipListSharNo0108Part, pricePos);
        MoveToFirstDigit(pricePos);
        LayoutColor priceColor = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListSharNo0108Part);
        Pos2W framePos(0.0f, 0.0f);
        Layout_ReadPartPos(&shop->listLayout, g_ShopEquipListSharCsr03Part, framePos);
        V3 offset;
        SubtractPartOffset(shop, g_ShopEquipListSharCsr03Part, framePos, offset);
        int count = Shop_CountStockedEquips(shop);
        if (count >= 8)
            count = 7;
        if (count <= 0) {
            Pos2W noDataPos(0.0f, 0.0f);
            LayoutColor noDataColor;
            DrawNoData(shop, g_ShopEquipListFont06Part, noDataPos, noDataColor);
        } else {
            for (int i = 0; i < count; i++) {
                EquipParam *equip = (EquipParam *)Shop_GetEquipAt(shop, shopParams->scroll + i);
                if (equip) {
                    Pos2W textPos;
                    Pos2W size;
                    Pos2W namePos(0.0f, 0.0f);
                    Layout_ReadPartPos(&shop->listLayout, g_ShopEquipListFont06Part, namePos);
                    LayoutColor color = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListFont06Part);
                    LayoutColor countColor = priceColor;
                    ColorBuyableEquipRow(shop, shopParams, i, equip, color, countColor);
                    PlaceDown(&shop->countMarks[i], countPos);
                    Surface_SetResource(&shop->listIcons[i], 0x1340005);
                    PlaceDown(&shop->listIcons[i], iconPos);
                    PlaceDown(&shop->rowBacks[i], framePos);
                    textPos = Add(namePos, step);
                    DrawRowName(shop, equip->name, color, textPos, step);
                    Pos2W digitPos;
                    PlaceInRow(digitPos, pricePos, i);
                    size = DigitSize();
                    Number_DrawEx(g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&digitPos, equip->price, 6, 1,
                        countColor.word, 1, 15, 0, 0);
                    ShowRow(shop, i);
                }
            }
        }
    } else if (shopParams->selling == 1) {
        Pos2W step(-8.0f, 0.0f);
        Pos2W pricePos(0.0f, 0.0f);
        Layout_ReadPartPos(&shop->listLayout, g_ShopEquipListSharNo0108Part2, pricePos);
        MoveToFirstDigit(pricePos);
        LayoutColor priceColor = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListSharNo0108Part2);
        Pos2W framePos(0.0f, 0.0f);
        Layout_ReadPartPos(&shop->listLayout, g_ShopEquipListSharCsr03Part2, framePos);
        V3 offset;
        SubtractPartOffset(shop, g_ShopEquipListSharCsr03Part2, framePos, offset);
        int count = Equip_CountOwnedAll();
        if (count >= 8)
            count = 7;
        if (count <= 0) {
            Pos2W noDataPos(0.0f, 0.0f);
            LayoutColor noDataColor;
            DrawNoData(shop, g_ShopEquipListFont06Part2, noDataPos, noDataColor);
        } else {
            for (int i = 0; i < count; i++) {
                EquipParam *equip = 0;
                int quantity = 0;
                if (Equip_GetOwned(shopParams->scroll + i, (const EquipParam **)&equip, (Addr)&quantity)) {
                    Pos2W textPos;
                    Pos2W size;
                    Pos2W namePos(0.0f, 0.0f);
                    Layout_ReadPartPos(&shop->listLayout, g_ShopEquipListFont06Part2, namePos);
                    LayoutColor color = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListFont06Part2);
                    LayoutColor countColor = priceColor;
                    ColorSellableEquipRow(shop, shopParams, i, equip, color, countColor);
                    PlaceDown(&shop->countMarks[i], countPos);
                    Surface_SetResource(&shop->listIcons[i], 0x1340005);
                    PlaceDown(&shop->listIcons[i], iconPos);
                    PlaceDown(&shop->rowBacks[i], framePos);
                    textPos = Add(namePos, step);
                    DrawRowName(shop, equip->name, color, textPos, step);
                    Pos2W digitPos;
                    PlaceInRow(digitPos, pricePos, i);
                    size = DigitSize();
                    Number_DrawEx(g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&digitPos, equip->sellPrice, 6, 1,
                        countColor.word, 1, 15, 0, 0);
                    ShowRow(shop, i);
                }
            }
        }
    }
}

struct __attribute__((aligned(16))) VZ : Pos2W {
    VZ()
    {
        x = 0.0f;
        y = 0.0f;
    }
};

void Shop_DrawConfirmText(Shop *shop, int quantity, int owned, int cost, int moneyLeft, int textId, const char *extra)
{
    const char *text = (const char *)Chunk_Find(&shop->text, textId);
    Pos2W size;
    VZ textPos;
    textPos.x = -Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY;
    Layout *layout = &shop->listLayout;
    Layout_DrawTextNamed(
        layout, g_ShopFont04Part, (const Vec2 *)&g_LayoutTextScale, text, (const Vec2 *)&textPos, 0, 3, -1, 0);
    if (extra) {
        Pos2W extraPos;
        extraPos.x = 0;
        const char *part = g_ShopFont05Part;
        extraPos.y = 0;
        Layout_DrawTextNamed(
            layout, part, (const Vec2 *)&g_LayoutTextScale, extra, (const Vec2 *)&extraPos, 0, 3, -1, 0);
    }
    VZ iconPos;
    Layout_ReadPartPos(layout, g_ShopItemIcon02Part, iconPos);
    LayoutColor partColor = Layout_GetPartColorNamed(layout, g_ShopItemIcon02Part);
    shop->confirmIcon.flags &= ~g_SurfaceHidden;
    shop->confirmIcon.pos = iconPos;
    shop->confirmIcon.color = partColor.word;
    ShopParams *params = &shop->params;
    Surface_SetResource(&shop->confirmIcon, Item_GetIconImage(params->itemCategory, params->itemId));
    VZ numberPos;
    Layout_ReadPartPos(layout, g_ShopSharNo0100Part, numberPos);
    numberPos.x += 8.0f;
    numberPos.y += -2.0f;
    LayoutColor color = Layout_GetPartColorNamed(layout, g_ShopSharNo0100Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&numberPos, quantity, 1, 1, color.word,
        1, 15, 0, 0);
    Layout_ReadPartPos(layout, g_ShopSharNo0101Part, numberPos);
    numberPos.x += 8.0f;
    numberPos.y += -2.0f;
    color = Layout_GetPartColorNamed(layout, g_ShopSharNo0101Part);
    Number_DrawEx(
        g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&numberPos, owned, 1, 1, color.word, 1, 15, 0, 0);
    Layout_ReadPartPos(layout, g_ShopSharNo0104Part, numberPos);
    numberPos.x -= g_DigitWidth * 7.0f + g_DigitWidth;
    numberPos.x -= 2.0f;
    numberPos.y -= 2.0f;
    color = Layout_GetPartColorNamed(layout, g_ShopSharNo0104Part);
    Number_DrawEx(
        g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&numberPos, cost, 6, 1, color.word, 1, 15, 0, 0);
    Layout_ReadPartPos(layout, g_ShopSharNo0105Part, numberPos);
    numberPos.x -= g_DigitWidth * 7.0f + g_DigitWidth;
    numberPos.x -= 2.0f;
    numberPos.y -= 2.0f;
    color = Layout_GetPartColorNamed(layout, g_ShopSharNo0105Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&numberPos, moneyLeft, 6, 1, color.word,
        1, 15, 0, 0);
}

inline int WithAlphaOf(int color, int alphaSource)
{
    return ((alphaSource >> 24) & 0xFF) << 24 | ((color >> 16) & 0xFF) << 16 | ((color >> 8) & 0xFF) << 8 |
           (color & 0xFF);
}

static inline void DrawItemDetailText(Shop *shop, Pos2W &offset, char *entry)
{
    const char *line1 = entry + 0x58;
    const char *line2 = entry + 0x88;
    Layout *layout = &shop->listLayout;
    Layout_DrawTextNamed(
        layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, line1, (const Vec2 *)&offset, 16, 3, -1, 0);
    offset.y += 20.0f;
    Layout_DrawTextNamed(
        layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, line2, (const Vec2 *)&offset, 16, 3, -1, 0);
    Pos2W markPos(0.0f, 0.0f);
    Layout_ReadPartPos(layout, g_ShopItemIcon04Part, markPos);
    LayoutColor partColor = Layout_GetPartColorNamed(layout, g_ShopItemIcon04Part);
    for (int i = 0; i < 1; i++) {
        Surface *mark = &shop->effectIcons[i];
        mark->color = WithAlphaOf(mark->color, partColor.word);
        mark->pos = markPos;
        markPos.y += 19.0f;
    }
}

static inline void DrawEffectMarks(Shop *shop, Pos2W &pos, const LayoutColor &color)
{
    for (int i = 0; i < 1; i++) {
        int id = -1;
        if (shop->helpTab == 0)
            id = 0x1340011;
        else if (shop->helpTab == 1)
            id = 0x1340012;
        Surface *mark = &shop->effectIcons[i];
        Surface_SetResource(mark, id);
        mark->color = WithAlphaOf(mark->color, color.word);
        mark->pos = pos;
        pos.y += 19.0f;
    }
}

static inline void DrawSkillAndEffectIcons(Shop *shop, Layout *layout, Pos2W &effectPos)
{
    Layout_ReadPartPos(layout, g_ShopItemIcon04Part, effectPos);
    LayoutColor effectColor = Layout_GetPartColorNamed(layout, g_ShopItemIcon04Part);
    Pos2W skillPos(0.0f, 0.0f);
    Layout_ReadPartPos(layout, g_ShopEqpColonPart, skillPos);
    LayoutColor skillColor = Layout_GetPartColorNamed(layout, g_ShopEqpColonPart);
    for (int i = 0; i < 2; i++) {
        Surface *icon = &shop->skillIcons[i];
        icon->color = WithAlphaOf(icon->color, skillColor.word);
        icon->pos = skillPos;
        skillPos.y += 20.0f;
        Surface *mark = &shop->effectIcons[i];
        mark->color = WithAlphaOf(mark->color, effectColor.word);
        mark->pos = effectPos;
        effectPos.y += 20.0f;
    }
}

void Shop_DrawDetail(Shop *shop)
{
    for (int i = 0; i < 2; i++) {
        Surface *icon = &shop->effectIcons[i];
        Surface *mark = &shop->skillIcons[i];
        icon->color = NoAlpha(icon->color);
        mark->color = NoAlpha(mark->color);
    }
    if (!Shop_IsState(&shop->state, Shop_UpdateItemList_method) &&
        !Shop_IsState(&shop->state, Shop_UpdateEquipList_method))
        return;
    ShopParams *params = &shop->params;
    int index = params->row + params->scroll;
    Pos2W offset(-8.0f, 0.0f);
    if (params->menuRow == 0) {
        char *entry = 0;
        int count;
        if (params->selling == 0) {
            entry = (char *)Shop_GetItemAt(shop, index);
        } else if (params->selling == 1) {
            count = 0;
            Item_GetOwned(params->scroll + params->row, (const ItemParam **)&entry, &count);
        }
        if (!entry)
            return;
        Pos2W pos(0.0f, 0.0f);
        Layout *layout = &shop->listLayout;
        Layout_ReadPartPos(layout, g_ShopItemIcon04Part, pos);
        LayoutColor color = Layout_GetPartColorNamed(layout, g_ShopItemIcon04Part);
        DrawEffectMarks(shop, pos, color);
        if (shop->helpTab == 0) {
            Layout_DrawTextNamed(layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, entry + 0x64,
                (const Vec2 *)&offset, 16, 3, -1, 0);
        } else if (shop->helpTab == 1) {
            const char *icon1 = entry + 0x94;
            const char *icon2 = entry + 0xC4;
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, icon1, (const Vec2 *)&offset, 16, 3, -1, 0);
            offset.y += 20.0f;
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, icon2, (const Vec2 *)&offset, 16, 3, -1, 0);
        }
    } else if (params->menuRow == 1) {
        char *entry = 0;
        int count;
        if (params->choosingSlot) {
            if (params->equipSlot == 0)
                entry = (char *)Equip_GetSlot0();
            else if (params->equipSlot == 1)
                entry = (char *)Equip_GetSlot1();
        } else if (params->selling == 0) {
            entry = (char *)Shop_GetEquipAt(shop, index);
        } else if (params->selling == 1) {
            count = 0;
            Equip_GetOwned(params->scroll + params->row, (const EquipParam **)&entry, (Addr)&count);
        }
        if (!entry)
            return;
        int icon1 = -1;
        int icon2 = -1;
        Equip_GetEffectIcons((EquipParam *)entry, shop->helpTab, &icon1, &icon2);
        if (shop->helpTab == 1) {
            Surface_SetResource(&shop->effectIcons[0], icon1);
            Surface_SetResource(&shop->effectIcons[1], icon2);
        } else {
            Surface_SetResource(&shop->effectIcons[0], icon2);
            Surface_SetResource(&shop->effectIcons[1], icon1);
        }
        int color = -1;
        int skillIcon2 = -1;
        Equip_GetSkillIcons((EquipParam *)entry, shop->helpTab, (unsigned int *)&color, (unsigned int *)&skillIcon2);
        Surface_SetResource(&shop->skillIcons[0], color);
        Surface_SetResource(&shop->skillIcons[1], skillIcon2);
        if (shop->helpTab == 0) {
            const char *text = (const char *)Command_FormatBoostMp((EquipParam *)entry);
            const char *effect = 0;
            const char *line1 = 0;
            const char *line2 = 0;
            Equip_FormatEffectText((EquipParam *)entry, (char **)&effect, &line1, &line2);
            Layout *layout = &shop->listLayout;
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, text, (const Vec2 *)&offset, 16, 3, -1, 0);
            Layout_DrawTextNamed(layout, g_ShopFont09Part, (const Vec2 *)&g_LayoutTextScale, effect,
                (const Vec2 *)&offset, 16, 3, -1, 0);
            offset.y = 20.0f;
            text = (const char *)Equip_GetSkillName((EquipParam *)entry);
            Equip_GetSkillTexts((EquipParam *)entry, &effect, &line1, &line2);
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, text, (const Vec2 *)&offset, 16, 3, -1, 0);
            Layout_DrawTextNamed(layout, g_ShopFont09Part, (const Vec2 *)&g_LayoutTextScale, effect,
                (const Vec2 *)&offset, 16, 3, -1, 0);
            Pos2W pos(0.0f, 0.0f);
            DrawSkillAndEffectIcons(shop, layout, pos);
        } else if (shop->helpTab == 1) {
            DrawItemDetailText(shop, offset, entry);
        }
    }
}

struct __attribute__((aligned(16))) DrawEquipSlotsView : Vec2WA {
    DrawEquipSlotsView()
    {
        x = 0.0f;
        y = 0.0f;
    }

    DrawEquipSlotsView(float a, float b)
    {
        x = a;
        y = b;
    }
};

struct __attribute__((aligned(16))) VN : Vec2WA {
    VN(float a, float b)
    {
        x = a;
        y = b;
    }
};

inline void SetRgb(LayoutColor &color, int r, int g, int b)
{
    color.rgba[0] = r;
    color.rgba[1] = g;
    color.rgba[2] = b;
}

inline void SetPackedRgb(LayoutColor &color, unsigned int rgb)
{
    SetRgb(color, rgb & 0xFF, (rgb >> 8) & 0xFF, (rgb >> 16) & 0xFF);
}

static inline void DrawSelectedEquip(Shop *shop, ShopParams *sel)
{
    EquipParam *equipParam = 0;
    int qty2 = 0;
    if (Equip_FindOwned(sel->itemCategory, sel->itemId, (const EquipParam **)&equipParam, &qty2)) {
        VN u(-8.0f, 0.0f);
        Layout_DrawTextNamed(&shop->listLayout, g_ShopEquipSlotsFont00Part, &g_LayoutTextScale, equipParam->name,
            (const Vec2 *)&u, 0, 3, -1, 0);
        DrawEquipSlotsView w;
        Layout_ReadPartPos(&shop->listLayout, g_ShopItemIcon01Part, w);
        LayoutColor partColor = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemIcon01Part);
        (*(Vec2WA *)&shop->equipIcons[2]) = w;
        shop->equipIcons[2].color = partColor.word;
        shop->equipIcons[2].flags &= ~g_SurfaceHidden;
    }
}

void Shop_DrawEquipSlots(Shop *shop)
{
#ifdef CCC_PORT
    WidePlace page(LABEL_MENU_NUMBERS);
#endif
    ShopParams *params = &shop->params;
    EquipParam *slot0 = (EquipParam *)Equip_GetSlot0();
    EquipParam *slot1 = (EquipParam *)Equip_GetSlot1();
    const char *name0 = slot0 ? slot0->name : g_EquipSlotEmptyText;
    const char *name1 = slot1 ? slot1->name : g_EquipSlotEmptyText;
    Equip_GetOwnedCount(slot0);
    Equip_GetOwnedCount(slot1);
    int slot = params->equipSlot;
    bool first = slot == 0;
    bool second = slot == 1;
    DrawEquipSlotsView textPos;
    Layout_DrawTextNamed(&shop->listLayout, g_ShopFont07Part, (const Vec2 *)&g_LayoutTextScale, name0,
        (const Vec2 *)&textPos, 0, 3, first ? 0xFF48300D : -1, 1);
    textPos.y += 23.0f;
    Layout_DrawTextNamed(&shop->listLayout, g_ShopFont07Part, (const Vec2 *)&g_LayoutTextScale, name1,
        (const Vec2 *)&textPos, 0, 3, second ? 0xFF48300D : -1, 1);
    if (first) {
        LayoutColor color = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSlot01Part);
        color.rgba[0] = 13;
        color.rgba[1] = 48;
        color.rgba[2] = 72;
        color.rgba[3] = 255;
        Layout_OverridePartColorNamed(&shop->listLayout, g_ShopSlot01Part, color);
    }
    if (second) {
        LayoutColor color = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSlot02Part);
        color.rgba[0] = 13;
        color.rgba[1] = 48;
        color.rgba[2] = 72;
        color.rgba[3] = 255;
        Layout_OverridePartColorNamed(&shop->listLayout, g_ShopSlot02Part, color);
    }
    DrawEquipSlotsView iconPos;
    Layout_ReadPartPos(&shop->listLayout, g_ShopItemIcon00Part, iconPos);
    LayoutColor iconColor = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemIcon00Part);
    (*(Vec2WA *)&shop->equipIcons) = iconPos;
    shop->equipIcons[0].color = iconColor.word;
    shop->equipIcons[0].flags &= ~g_SurfaceHidden;
    (*(Vec2WA *)&shop->equippedMarks) = iconPos;
    shop->equippedMarks[0].color = iconColor.word;
    if (Equip_GetSlot0())
        shop->equippedMarks[0].flags &= ~g_SurfaceHidden;
    iconPos.y += 23.0f;
    (*(Vec2WA *)&shop->equipIcons[1]) = iconPos;
    shop->equipIcons[1].color = iconColor.word;
    shop->equipIcons[1].flags &= ~g_SurfaceHidden;
    (*(Vec2WA *)&shop->equippedMarks[1]) = iconPos;
    shop->equippedMarks[1].color = iconColor.word;
    if (Equip_GetSlot1())
        shop->equippedMarks[1].flags &= ~g_SurfaceHidden;
    int maxMp = 0;
    void *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (actor)
        maxMp = Chara_GetMaxMp((Actor *)actor);
    DrawEquipSlotsView mpPos;
    Layout_ReadPartPos(&shop->listLayout, g_ShopSharNo0600Part, mpPos);
    mpPos.x -= 12.0f;
    LayoutColor mpColor = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSharNo0600Part);
    if (params->equipSlot == 0)
        Shop_DrawCounter(shop, (const Vec2 *)&mpPos, maxMp, mpColor.word);
    else if (params->equipSlot == 1)
        Shop_DrawCounter(shop, (const Vec2 *)&mpPos, maxMp, mpColor.word);
    DrawEquipSlotsView newMpPos;
    Layout_ReadPartPos(&shop->listLayout, g_ShopSharNo0601Part, newMpPos);
    newMpPos.x -= 12.0f;
    LayoutColor newMpColor = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSharNo0601Part);
    EquipParam *equipParam = 0;
    int quantity = 0;
    Equip_FindOwned(params->itemCategory, params->itemId, (const EquipParam **)&equipParam, &quantity);
    if (equipParam) {
        int newMp;
        if (params->equipSlot == 0)
            newMp = Equip_GetBoostedMpSlot0((EquipEntry *)equipParam);
        else
            newMp = Equip_GetBoostedMpSlot1((EquipEntry *)equipParam);
        if (!Equip_IsEquipped((EquipEntry *)equipParam)) {
            if (newMp < maxMp)
                SetPackedRgb(newMpColor, (*(unsigned int *)&g_StatUpColor));
            else if (maxMp < newMp)
                SetPackedRgb(newMpColor, (*(unsigned int *)&g_StatDownColor));
        }
        Shop_DrawCounter(shop, (const Vec2 *)&newMpPos, newMp, newMpColor.word);
    }
    {
        DrawSelectedEquip(shop, params);
    }
}

void Shop_StaticInit(void)
{
    g_ShopFiles.text.data = 0;
    g_ShopFiles.text.size = 0;
    g_ShopFiles.stockFile = 0;
    g_ShopFiles.stock = 0;
    g_ShopFiles.stockCount = 0;
    __record_needed_destruction(&g_ShopGlobalDtorNode, (int *)&g_ShopFiles);
}

int Shop_CanBuyItem(ItemParam *item, int count, int *remaining)
{
    if (item && !Shop_IsSoldOut(item->category, item->id) && Inventory_GetFreeSpace(item->category, item->id) > 0) {
        int price = item->price * count;
        int money = g_Save.money;
        if (remaining)
            *remaining = money - price;
        if (money > 0)
            return money >= price;
    }
    return 0;
}

int Shop_CanBuyEquip(EquipParam *item, int count, int *remaining)
{
    if (item && Inventory_GetFreeSpace(item->category, item->id) > 0 && !Shop_IsSoldOut(item->category, item->id)) {
        int price = item->price * count;
        int money = g_Save.money;
        if (remaining)
            *remaining = money - price;
        if (money > 0)
            return money >= price;
    }
    return 0;
}

int Shop_IsSoldOut(int category, int id)
{
    int soldOutFlag = Shop_GetSoldOutFlag(category, id);
    if (soldOutFlag < 0)
        return 0;
    if (!Flag_Get(soldOutFlag))
        return 0;
    return 1;
}

struct GetSoldOutFlagE {
    int val;
    int key;
};

extern "C" {
extern struct GetSoldOutFlagE g_SoldOutFlags[UNSIZED];
}

int Shop_GetSoldOutFlag(int a, int b)
{
    int k = (a << 16) | b;
    for (unsigned i = 0; i < 22; i++)
        if (k == g_SoldOutFlags[i].key)
            return g_SoldOutFlags[i].val;
    return -1;
}

void Shop_SetSoldOut(int category, int id)
{
    int soldOutFlag = Shop_GetSoldOutFlag(category, id);
    if (soldOutFlag < 0) {
        return;
    }
    Flag_Set(soldOutFlag, 1);
}

int Shop_IsStockFull(int category, int id)
{
    if (Inventory_GetFreeSpace(category, id) > 0)
        return 0;
    return 1;
}

int Shop_CanSellItem(ItemParam *item)
{
    if (!item)
        return 0;
    return item->sellPrice > 0;
}

unsigned char Shop_CanSellEquip(EquipParam *equip)
{
    if (!equip)
        return 0;
    if (Equip_IsEquipped((EquipEntry *)equip) == 1) {
        const EquipParam *owned = 0;
        int count = 0;
        Equip_FindOwned(equip->category, equip->id, (const EquipParam **)&owned, &count);
        return count > 1;
    }
    return equip->sellPrice > 0;
}

void Shop_UpdateTabAndHelpIcons(Shop *shop)
{
    int icon = -1;
    int frame = -1;
    int isNew = 0;
    switch ((*(int *)&shop->fade.bottom)) {
    case 1:
        icon = 0x19009C;
        frame = 0x1900A8;
        isNew = shop->fade.frame;
        break;
    case 2:
        icon = 0x19009D;
        frame = 0x1900A9;
        isNew = shop->dialog.text.flags;
        break;
    }
    int part = Mob_FindPart(shop->mob->layout, "tab");
    if (part != -1)
        Mob_SetPartImage(shop->mob->layout, part, 0, icon);
    part = Mob_FindPart(shop->mob->layout, "tab02");
    if (part != -1)
        Mob_SetPartImage(shop->mob->layout, part, 0, frame);
    part = Mob_FindPart(shop->mob->layout, "help_icon");
    if (part != -1) {
        if (isNew)
            Mob_SetPartImage(shop->mob->layout, part, 0, 0x1340011);
        else
            Mob_SetPartImage(shop->mob->layout, part, 0, -1);
    }
}

void ShopGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

extern "C" {
extern const ScreenStateFunc Shop_NoState_method;

StateOf<ShopParams> *ShopState_Ctor(StateOf<ShopParams> *state)
{
    state->state.current = Shop_NoState_method;
    state->state.previous = Shop_NoState_method;
    state->state.phase = 0;
    state->params.selling = 0;
    state->params.menuRow = 0;
    state->params.keepSelected = 0;
    state->params.equipSlot = 0;
    state->params.scroll = 0;
    state->params.row = 0;
    state->params.quantity = 1;
    state->params.itemCategory = 0;
    state->params.itemId = 0;
    state->params.f24 = 0;
    state->params.f58 = 1;
    state->params.closing = 0;
    state->params.choosingSlot = 0;
    state->params.leaving = 0;
    state->params.leavingCategory = 0;
    memset(state->params.list, 0, sizeof(state->params.list));
    return state;
}
}

void ShopState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void Shop_CallState(const void *state, Shop *menu)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)menu), state);
}

void Shop_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

void Shop_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Shop_SetStateRef(state, &copy, force);
}

void Shop_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

inline bool Same(const ShopParams *shopParams, const ShopParams *b)
{
    return shopParams == b;
}

inline bool Diff(const ShopParams *shopParams, const ShopParams *b)
{
    return !Same(shopParams, b);
}

void Shop_SetParam(void *state, const ShopParams *shopParams)
{
    ShopParams *current = &((StateOf<ShopParams> *)state)->params;
    if (Diff(shopParams, current))
        *current = *shopParams;
}

bool Shop_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool Shop_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Shop_StateRefEquals(state, &copy);
}

bool Shop_PrevStateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->previous == *method;
}

bool Shop_IsPrevState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Shop_PrevStateRefEquals(state, &copy);
}
