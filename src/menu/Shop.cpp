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
#include "game/shop_request.h"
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

extern "C" {
extern const char *g_ShopShar32x3214Part;
extern int g_ShopBgParts[3];
extern int g_ShopMenuFontParts[3];
extern const char *g_ShopItemListShopTtl01Part;
extern const char *g_ShopItemListShopCgr03Part;
extern const char *g_ShopEquipListShopTtl01Part;
extern const char *g_ShopEquipListShopCgr03Part;
extern int g_ShopVoices3[1];
extern const char *g_ShopCenteredTextFont01Part;
extern const char *g_ShopCenteredTextFont02Part;
extern const char *g_ShopFont03Part;
extern const char *g_ShopSharNo0107Part;
extern const char *g_ShopSharNo0106Part;
extern const char *g_ShopEqpHelp01Part;
extern PartId g_ShopParts[2];
extern PartId g_ShopListParts[29];
extern const char *g_ShopCursorPart[1];
extern const char *g_ShopHiddenParts[16];
StateOf<ShopParams> *ShopState_Ctor(StateOf<ShopParams> *s);
extern const char *g_ShopShopTtl00Part;
extern const char *g_ShopItemListSharPpt03Part;
extern const char *g_ShopItemListItemIcon03Part;
extern const char *g_ShopItemListSharNo0108Part;
extern const char *g_ShopItemListSharCsr03Part2;
extern const char *g_ShopItemListFont06Part;
extern const char *g_ShopItemListSharNo0108Part2;
extern const char *g_ShopItemListSharCsr03Part3;
extern const char *g_ShopItemListFont06Part2;
extern const char *g_ShopEquipListSharPpt03Part;
extern const char *g_ShopEquipListItemIcon03Part;
extern const char *g_ShopEquipListSharNo0108Part;
extern const char *g_ShopEquipListSharCsr03Part;
extern const char *g_ShopEquipListFont06Part;
extern const char *g_ShopEquipListSharNo0108Part2;
extern const char *g_ShopEquipListSharCsr03Part2;
extern const char *g_ShopEquipListFont06Part2;
int __record_needed_destruction(int *, int *);
extern int g_ShopGlobalDtorNode;
extern const char *g_ShopTopMenuFont00Part;
extern const char *g_ShopTopMenuFont01Part;
extern const char *g_ShopTopMenuFont02Part;
extern const char *g_ShopCategoryMenuFont00Part;
extern const char *g_ShopCategoryMenuFont01Part;
extern const char *g_ShopCategoryMenuFont02Part;
extern const char *g_ShopMpNoPart;
extern char g_ShopNumberText[0x40];
extern const char *g_ShopShar32x3203Part;
extern const char *g_ShopSharCsr01Part;
extern const char *g_ShopEquipListShar32x3200Part;
extern const char *g_ShopEquipListShar32x3200Part2;
extern const char *g_ShopFont04Part;
extern const char *g_ShopFont05Part;
extern const char *g_ShopItemIcon02Part;
extern const char *g_ShopSharNo0100Part;
extern const char *g_ShopSharNo0101Part;
extern const char *g_ShopSharNo0104Part;
extern const char *g_ShopSharNo0105Part;
extern const char *g_ShopItemIcon04Part;
extern const char *g_ShopEqpColonPart;
extern const char *g_ShopFont08Part;
extern const char *g_ShopFont09Part;
extern const char *g_ShopFont07Part;
extern const char *g_ShopItemIcon00Part;
extern const char *g_ShopSharNo0600Part;
extern const char *g_ShopSharNo0601Part;
extern const char *g_ShopEquipSlotsFont00Part;
extern const char *g_ShopItemIcon01Part;
extern char s_pack_shop[1], s_pack_shop_pak[];
extern const ScreenStateFunc Shop_UpdateTopMenu_method, Shop_UpdateCategoryMenu_method, Shop_UpdateItemList_method,
    Shop_UpdateEquipList_method;
extern const char s_interface_shop_shop_00_all_dat[1], s_interface_shop_shop_01_all_dat[1],
    s_interface_shop_0000_mob[1], s_interface_shop_0001_mob[1], s_interface_shop_shop_00_txb[1],
    s_interface_shop_msg_bin[1], s_interface_shop_shopList_bin[1], s_shar_32x32_00_6[1], s_shop_cgr_05[1],
    s_shop_cgr_07[1], s_shop_cgr_09_00[1], s_shop_cgr_06[1], s_shop_cgr_08[1], s_shop_cgr_09_01[1], s_fmt_02d_3[1];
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
    Pak_ReleaseByName((int)(&s_pack_shop_pak));
    Pak_Release((int)(&s_pack_shop_pak));
}

int Shop_Open(void)
{
    if (g_Shop == 0) {
        g_GameState.flags |= 0x100000;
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

int Shop_GetInstance(void)
{
    return (int)g_Shop;
}

struct Menu {
    char pad[0x50];
    Layout icons;
    char widget[0x30];
    char list[0x160];
    Layout first;
    Layout second;
    char gap300[0x9B0];
    char sequence[0x14];

    struct Control {
        char pad[0x59];
        unsigned char active;
    } control;

    char gapD1E[0x12];
    char label[0x90];
    const char *part;
};

inline void tint(Menu *self, LayoutColor color)
{
    for (int i = 0; i < self->icons.partCount; ++i)
        Layout_SetPartColor(&self->icons, i, color);
}

void Shop_Update(Menu *menu)
{
    Shop_CallState(menu->sequence, menu);
    FadeRect_Update((Rect *)menu->widget);
    Layout_Update(&menu->first);
    Layout_Update(&menu->second);
    PopupDialog_Update((SvtSelect *)menu->list);
    LayoutColor label = Layout_GetPartColorNamed(&menu->second, g_ShopShar32x3214Part);
    ScrollBar_SetAlphaFromColor((ScrollBar *)menu->label, label.word);
    Pos2W anchor(0.0f, 0.0f);
    Layout_GetPartPos(&menu->second, Layout_FindPart(&menu->second, g_ShopShar32x3214Part), (Vec2 *)&anchor);
    ScrollBar_SetPos((ScrollBar *)menu->label, &anchor);
    ScrollBar_Update((ScrollBar *)menu->label);

    Pos2W pos(0.0f, 0.0f);
    LayoutColor color;
    color.word = 0;
    if (Shop_IsState((ScreenState *)menu->sequence, Shop_UpdateTopMenu_method) ||
        Shop_IsState((ScreenState *)menu->sequence, Shop_UpdateCategoryMenu_method)) {
        Layout_GetPartPos(&menu->first, Layout_FindPart(&menu->first, menu->part), (Vec2 *)&pos);
        color = Layout_GetPartColorNamed(&menu->first, menu->part);
    } else if (Shop_IsState((ScreenState *)menu->sequence, Shop_UpdateItemList_method) ||
               Shop_IsState((ScreenState *)menu->sequence, Shop_UpdateEquipList_method)) {
        Layout_GetPartPos(&menu->second, Layout_FindPart(&menu->second, menu->part), (Vec2 *)&pos);
        pos.x -= 1.0f;
        color = Layout_GetPartColorNamed(&menu->second, menu->part);
    }
    Layout_SetAllPartOffsets(&menu->icons, (const Vec2 *)&pos);
    MenuIndicator_Update(&menu->icons);
    tint(menu, color);
    Menu::Control *control = &menu->control;
    if (control->active == 1)
        Shop_Close();
}

void ShopScreen_Dtor(Shop *screen, int flags)
{
    if (!screen)
        return;
    screen->vtable = Shop_vtable;
    MenuIndicator_Release(&screen->indicator);
    ScrollBar_Release((ScrollBar *)((char *)&screen->scrollBar));
    Layout_Release(&screen->listLayout);
    Layout_Release(&screen->layout);
    ShopFiles *resources = &g_ShopFiles;
    if (resources->stockFile) {
        File_Free((void *)resources->stockFile);
        resources->stockFile = 0;
    }
    Sound_FreeBank(g_Sound, 6);
    FileRef_Free((FileRef *)resources);
    TexBank_Free(0x130);
    ResTable_Remove(0x403);
    ResTable_Remove(0x402);
    LayoutRes_Unload(0x404);
    LayoutRes_Unload(0x403);
    ScrollBar_Dtor((ScrollBar *)((char *)&screen->scrollBar), 2);
    FileBuf_Dtor((int)((char *)&screen->text), 2);
    ShopState_Dtor(((char *)&screen->state), 2);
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
    ListCursor_Dtor(((char *)&screen->cursor2), 2);
    ListCursor_Dtor(((char *)&screen->cursor), 2);
    PopupDialog_Dtor(&screen->dialog, 2);
    FadeRect_Dtor(((char *)&screen->fade), 2);
    Layout_Dtor(&screen->indicator, 2);
    Task_Dtor((Task *)screen, 0);
    if (flags & 1)
        Mem_Free(screen);
}

static inline void SelectNextBindPart(Shop *shop, const int *ids, int slot, int index)
{
    int id = ids[index];
    int a = Layout_FindPart(&shop->layout, (const char *)ids[slot]);
    int b = Layout_FindPart(&shop->layout, (const char *)id);
    Layout_BindSwapX(&shop->layout, a, b);
}

void Shop_SelectNext(Shop *shop)
{
    ShopParams *selection = (&shop->params);
    int current = selection->selling;
    int candidate = current + 1;
    int next = 0;
    if (candidate < 3)
        next = candidate;
    Layout_ResetParts(&shop->layout);
    if (current == 1) {
        SelectNextBindPart(shop, g_ShopBgParts, 1, next);
        SelectNextBindPart(shop, g_ShopBgParts, 0, current);
        SelectNextBindPart(shop, g_ShopMenuFontParts, 1, next);
        SelectNextBindPart(shop, g_ShopMenuFontParts, 0, current);
    } else {
        SelectNextBindPart(shop, g_ShopBgParts, 0, current);
        SelectNextBindPart(shop, g_ShopBgParts, 1, next);
        SelectNextBindPart(shop, g_ShopMenuFontParts, 0, current);
        SelectNextBindPart(shop, g_ShopMenuFontParts, 1, next);
    }
}

static inline void SelectPrevBindPart(Shop *shop, const int *ids, int slot, int index)
{
    int id = ids[index];
    int a = Layout_FindPart(&shop->layout, (const char *)ids[slot]);
    int b = Layout_FindPart(&shop->layout, (const char *)id);
    Layout_BindSwapX(&shop->layout, a, b);
}

void Shop_SelectPrev(Shop *shop)
{
    ShopParams *selection = (&shop->params);
    int current = selection->selling;
    int candidate = current - 1;
    int next = 2;
    if (candidate >= 0)
        next = candidate;
    Layout_ResetParts(&shop->layout);
    if (current == 2) {
        SelectPrevBindPart(shop, g_ShopBgParts, 1, current);
        SelectPrevBindPart(shop, g_ShopBgParts, 0, next);
        SelectPrevBindPart(shop, g_ShopMenuFontParts, 1, current);
        SelectPrevBindPart(shop, g_ShopMenuFontParts, 0, next);
    } else {
        SelectPrevBindPart(shop, g_ShopBgParts, 0, next);
        SelectPrevBindPart(shop, g_ShopBgParts, 1, current);
        SelectPrevBindPart(shop, g_ShopMenuFontParts, 0, next);
        SelectPrevBindPart(shop, g_ShopMenuFontParts, 1, current);
    }
}

struct SelectNextView {
    char p[0x240];
    char lay[0xA84];

    struct Sub {
        int a, cur;
    } sub;
};

inline void Swap(Layout *layout, const char *a, const char *b)
{
    int x = Layout_FindPart(layout, a);
    int y = Layout_FindPart(layout, b);
    Layout_BindSwapX(layout, x, y);
}

void ShopPanel_SelectNext(Shop *shop)
{
    SelectNextView *s = (SelectNextView *)shop;
    SelectNextView::Sub *sub = &s->sub;
    int cur = sub->cur;
    int nx = cur + 1;
    int next = 0;
    bool ok = nx < 3;
    Layout *layout = (Layout *)s->lay;
    if (ok)
        next = nx;
    Layout_ResetParts(layout);
    if (cur == 1) {
        Swap(layout, (const char *)g_ShopBgParts[1], (const char *)g_ShopBgParts[next]);
        Swap(layout, (const char *)g_ShopBgParts[0], (const char *)g_ShopBgParts[cur]);
        Swap(layout, (const char *)g_ShopMenuFontParts[1], (const char *)g_ShopMenuFontParts[next]);
        Swap(layout, (const char *)g_ShopMenuFontParts[0], (const char *)g_ShopMenuFontParts[cur]);
        Swap(layout, g_ShopPanelParts[1], g_ShopPanelParts[next]);
        Swap(layout, g_ShopPanelParts[0], g_ShopPanelParts[cur]);
    } else {
        Swap(layout, (const char *)g_ShopBgParts[0], (const char *)g_ShopBgParts[cur]);
        Swap(layout, (const char *)g_ShopBgParts[1], (const char *)g_ShopBgParts[next]);
        Swap(layout, (const char *)g_ShopMenuFontParts[0], (const char *)g_ShopMenuFontParts[cur]);
        Swap(layout, (const char *)g_ShopMenuFontParts[1], (const char *)g_ShopMenuFontParts[next]);
        Swap(layout, g_ShopPanelParts[0], g_ShopPanelParts[cur]);
        Swap(layout, g_ShopPanelParts[1], g_ShopPanelParts[next]);
    }
}

struct R {
    int a, b, c, d;
    int e[3];
};

int Shop_CountOwnedItems(Shop *shop)
{
    struct R *list = (R *)g_ShopFiles.stock;
    int n = g_ShopFiles.stockCount;
    int i;
    int c = 0;
    for (i = 0; i < n; i++) {
        if (Shop_IsEntryAvailable(shop, i) && Item_Find(list[i].a, list[i].b))
            c++;
    }
    return c;
}

int Shop_CountOwnedEquips(Shop *shop)
{
    struct R *list = (R *)g_ShopFiles.stock;
    int n = g_ShopFiles.stockCount;
    int i;
    int c = 0;
    for (i = 0; i < n; i++) {
        if (Shop_IsEntryAvailable(shop, i) && Equip_Find(list[i].a, list[i].b))
            c++;
    }
    return c;
}

typedef struct E {
    int kind, id;
    char p[0x14];
} E;

void *Shop_GetItemAt(Shop *cat, int n)
{
    int count = g_ShopFiles.stockCount;
    E *e = (E *)g_ShopFiles.stock;
    int i, k = 0;
    for (i = 0; i < count; i++) {
        if (Shop_IsEntryAvailable(cat, i)) {
            void *r = Item_Find(e[i].kind, e[i].id);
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
    E *e = (E *)g_ShopFiles.stock;
    int i, k = 0;
    for (i = 0; i < count; i++) {
        if (Shop_IsEntryAvailable(cat, i)) {
            void *r = Equip_Find(e[i].kind, e[i].id);
            if (r) {
                if (k == n)
                    return r;
                k++;
            }
        }
    }
    return 0;
}

struct IsEntryAvailableE {
    char p[0x10];
    short no[2], yes[2], var, value;
};

int Shop_IsEntryAvailable(void *self, int index)
{
    int count = g_ShopFiles.stockCount;
    IsEntryAvailableE *stock = (IsEntryAvailableE *)g_ShopFiles.stock;
    if (index < 0 || index >= count)
        return 0;
    IsEntryAvailableE *entry = &stock[index];
    int total = 0;
    int on = 0;
    for (unsigned int i = 0; i < 2; i++) {
        if (entry->yes[i] >= 0) {
            if (Flag_Get(entry->yes[i]))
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
            if (entry->no[i] >= 0) {
                if (Flag_Get(entry->no[i]))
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
    struct R *list = (R *)g_ShopFiles.stock;
    int n = g_ShopFiles.stockCount;
    int i;
    for (i = 0; i < n; i++) {
        if (Shop_IsEntryAvailable(shop, i)) {
            struct R *r = &list[i];
            if (Item_Find(r->a, r->b) == item)
                return r->d == 2;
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
    ShopParams st = shop->params;
    ListCursor_Reset(&shop->cursor);
    st.scroll = 0;
    st.row = 0;
    int a = 0x130002D, b = 0x130001D;
    if (*(int *)&st == 1) {
        a = 0x130002E;
        b = 0x130001E;
    }
    Layout_SetPartNamed(&shop->listLayout, g_ShopItemListShopTtl01Part, a);
    Layout_SetPartNamed(&shop->listLayout, g_ShopItemListShopCgr03Part, b);
    Vec2A p;
    p.y = st.row * 19.0f;
    p.x = 0;
    Vec2A *work = &p;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)work);
    shop->cursorPart = g_ShopItemListSharCsr03Part;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopItemListSharCsr03Part, (const Vec2 *)&p);
    if (st.selling == 0) {
        SetBar(shop, Shop_CountOwnedItems(shop));
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x1300027);
    } else if (st.selling == 1) {
        SetBar(shop, Item_CountOwned());
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x130002A);
    }
    Shop_SetParam(((char *)&shop->state), &st);
}

void Shop_SetupEquipList(Shop *shop, int motion)
{
    shop->equipListReady = 0;
    Layout_SetFlags(&shop->layout, (unsigned int)g_LayoutHidden);
    Layout_ClearFlags(&shop->listLayout, (unsigned int)g_LayoutHidden);
    Layout_PlayMotion(&shop->listLayout, motion, 1, 0);
    int a = 0x130002D, b = 0x130001D;
    ShopParams st = shop->params;
    ListCursor_Reset(&shop->cursor2);
    st.scroll = 0;
    st.row = 0;
    if (*(int *)&st == 1) {
        a = 0x130002E;
        b = 0x130001E;
    }
    Layout_SetPartNamed(&shop->listLayout, g_ShopEquipListShopTtl01Part, a);
    Layout_SetPartNamed(&shop->listLayout, g_ShopEquipListShopCgr03Part, b);
    Vec2A p;
    p.y = st.row * 19.0f;
    p.x = 0;
    Vec2A *work = &p;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopShar32x3212Part, (const Vec2 *)work);
    shop->cursorPart = g_ShopItemListSharCsr03Part;
    Layout_SetPartOffsetNamed(&shop->listLayout, g_ShopItemListSharCsr03Part, (const Vec2 *)&p);
    if (*(int *)&st == 0) {
        SetBar(shop, Shop_CountOwnedEquips(shop));
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x1300027);
    } else if (*(int *)&st == 1) {
        SetBar(shop, Equip_CountOwnedAll());
        Layout_SetPartNamed(&shop->listLayout, g_ShopShopHelp00Part, 0x130002A);
    }
    Shop_SetParam(((char *)&shop->state), &st);
}

void Shop_UpdateCount(Shop *shop, int have, int price, int x, int y)
{
    ShopParams st = shop->params;
    int max = 1;
    if (st.selling == 0) {
        max = 99 - have;
        if (Shop_GetSoldOutFlag(x, y) >= 0)
            max = 1;
    } else if (st.selling == 1)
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
            int n = st.quantity + d;
            st.quantity = n;
            int cost = price * st.quantity;
            int left = 0;
            if (st.selling == 0)
                left = g_Save.money - cost;
            if (max < n || left < 0) {
                st.quantity = max;
                if (!shop->limitBuzzed) {
                    Se_Play(SE_REFUSED);
                    shop->limitBuzzed = 1;
                }
            } else {
                Se_Play(0x1BB);
                shop->limitBuzzed = 0;
            }
        } else if (d < 0) {
            int n = st.quantity + d;
            st.quantity = n;
            if (n <= 0) {
                st.quantity = 1;
                if (!shop->limitBuzzed) {
                    Se_Play(SE_REFUSED);
                    shop->limitBuzzed = 1;
                }
            } else {
                Se_Play(0x1BB);
                shop->limitBuzzed = 0;
            }
        }
        Shop_SetParam(((char *)&shop->state), &st);
    }
}

inline unsigned short rnd()
{
    unsigned int s = (rand() * 0x343FD) + 0x269EC3;
    return (s >> 16) & 0x7FFF;
}

void Shop_PlayRandomVoice3(Shop *shop)
{
    unsigned int i = rnd() % 3u;
    int resume = 0;
    Sound_PlayVoice(g_Sound, g_ShopVoices3[i], 1, resume, 0, 0x7F);
}

extern char g_ShopVoices5[1];

void Shop_PlayRandomVoice5(Shop *shop)
{
    unsigned int new_var;
    int iVar1;
    iVar1 = rand();
    new_var = 0;
    Sound_PlayVoice(g_Sound,
        *((unsigned int *)((((((((iVar1 * 0x343fd) + 0x269ec3U) >> 0x10) & 0x7fff) & 0xFFFF) % 5) * 4) +
                           ((int)g_ShopVoices5))),
        1, new_var, 0, 0x7f);
}

void Shop_PlayCharacterVoice(Shop *shop)
{
    int id = 0x2A61;
    int z = 0;
    if (g_Save.servantId == CHARA_GILGAMESH)
        id = 0x2A62;
    Sound_PlayVoice(g_Sound, (int)((char *)id), 1, z, 0, 0x7F);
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
        Sound_PlayVoice(g_Sound, (int)((char *)id), 1, z, 0, 0x7F);
    }
}

inline void Item(Layout *lay, const char *const &name, const Size2 *size, const char *text, int on, const char *part)
{
    int color = on ? 0xFF48300D : -1;
    Pos2 p(0, 0);
    Layout_DrawTextNamed(lay, name, (const Vec2 *)size, text, (const Vec2 *)&p, 0, 3, color, 1);
    if (on) {
        LayoutColor tint;
        tint.word = color;
        Layout_SetPartRgbNamed(lay, part, tint);
    }
}

inline void Item2(Layout *lay, const char *const &name, const Size2 *size, const char *text, int on, const char *part)
{
    int color = on ? 0xFF48300D : -1;
    Pos2 p(0, 0);
    Layout_DrawTextNamed(lay, name, (const Vec2 *)size, text, (const Vec2 *)&p, 0, 3, color, 1);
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
        const char *text = (const char *)Chunk_Find(((char *)&shop->text), 0);
        if (text)
            Item(&shop->layout, g_ShopTopMenuFont00Part, (const Size2 *)&g_LayoutTextScale, text, sel[0] == 0,
                s_shop_cgr_05);
        text = (const char *)Chunk_Find(((char *)&shop->text), 1);
        if (text)
            Item2(&shop->layout, g_ShopTopMenuFont01Part, (const Size2 *)&g_LayoutTextScale, text, sel[0] == 1,
                s_shop_cgr_07);
        text = (const char *)Chunk_Find(((char *)&shop->text), 2);
        if (text)
            Item2(&shop->layout, g_ShopTopMenuFont02Part, (const Size2 *)&g_LayoutTextScale, text, sel[0] == 2,
                s_shop_cgr_09_00);
    }
}

void Shop_DrawCategoryMenu(Shop *shop)
{
    if (Shop_IsState(&shop->state, Shop_UpdateCategoryMenu_method)) {
        int *sel = ((int *)&shop->params);
        const char *text = (const char *)Chunk_Find(((char *)&shop->text), 3);
        if (text)
            Item(&shop->layout, g_ShopCategoryMenuFont00Part, (const Size2 *)&g_LayoutTextScale, text, sel[1] == 0,
                s_shop_cgr_06);
        text = (const char *)Chunk_Find(((char *)&shop->text), 4);
        if (text)
            Item(&shop->layout, g_ShopCategoryMenuFont01Part, (const Size2 *)&g_LayoutTextScale, text, sel[1] == 1,
                s_shop_cgr_08);
        text = (const char *)Chunk_Find(((char *)&shop->text), 2);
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
    ShopParams *pick = (&shop->params);
    Pos2W offset(0.0f, 0.0f);
    const char *text = (const char *)(Chunk_Find((int *)(((char *)&shop->text)), 7));
    offset.x = -(Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY);
    Layout_DrawTextNamed(&shop->listLayout, g_ShopCenteredTextFont01Part, (const Vec2 *)&g_LayoutTextScale, text,
        (const Vec2 *)&offset, 0, 3, 0xFFFFFFFF, 0);
    text = (const char *)(Chunk_Find((int *)(((char *)&shop->text)), 9));
    offset.x = -(Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY);
    Layout_DrawTextNamed(&shop->listLayout, g_ShopFont03Part, (const Vec2 *)&g_LayoutTextScale, text,
        (const Vec2 *)&offset, 0, 3, pick->f8 == 1 ? 0xFF48300D : 0xFFA3B33E, 1);
    text = (const char *)(Chunk_Find((int *)(((char *)&shop->text)), 8));
    Layout_DrawTextNamed(&shop->listLayout, g_ShopCenteredTextFont02Part, (const Vec2 *)&g_LayoutTextScale, text,
        (const Vec2 *)&offset, 0, 3, pick->f8 == 0 ? 0xFF48300D : 0xFFA3B33E, 1);
}

void Shop_DrawConfirm(Shop *shop)
{
    shop->confirmIcon.flags |= g_SurfaceHidden;
    if (shop->confirmOpen) {
        if (Shop_IsState(&shop->state, Shop_UpdateItemList_method))
            Shop_DrawItemConfirm((ShopMenu *)shop);
        else if (Shop_IsState(&shop->state, Shop_UpdateEquipList_method))
            Shop_DrawEquipConfirm((ShopMenu *)shop);
    }
}

void Shop_DrawItemConfirm(ShopMenu *menu)
{
    ShopRequest request = menu->request;
    ItemParam *entry = 0;
    int count = 0;
    Item_FindOwned(request.item, request.kind, (const ItemParam **)&entry, &count);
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
        Shop_DrawConfirmText((Shop *)menu, request.quantity, count, total, balance, message, entry->name);
    }
}

void Shop_DrawEquipConfirm(ShopMenu *menu)
{
    ShopRequest request = menu->request;
    EquipParam *entry = 0;
    int count = 0;
    Equip_FindOwned(request.item, request.kind, (const EquipParam **)&entry, &count);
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
        Shop_DrawConfirmText((Shop *)menu, request.quantity, count, total, balance, message, entry->name);
    }
}

inline Pos2W Size()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void Shop_DrawMoney(Shop *menu)
{
    Pos2W size;
    Layout *lay = (Layout *)((char *)&menu->listLayout);
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, (int)(void *)Layout_FindPart(lay, g_ShopSharNo0107Part), (Vec2 *)&pos);
    pos.x -= 7.0f * g_DigitWidth + g_DigitWidth;
    pos.x -= 3.0f;
    pos.y -= 2.0f;
    LayoutColor c = Layout_GetPartColorNamed(lay, g_ShopSharNo0107Part);
    int money = g_Save.money;
    Number_DrawEx(
        (int *)g_ShopDigitImages, (Vec2A *)(&(size = Size())), (Vec2A *)&pos, money, 6, 1, c.word, 1, 15, 0, 0);
}

inline Pos2W DrawOwnedCountSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void Shop_DrawOwnedCount(Shop *shop)
{
    Pos2W size;
    ShopParams *st = (&shop->params);
    int idx = st->scroll + st->row;
    int number = 0;
    int a = Shop_IsState(&shop->state, Shop_UpdateItemList_method);
    int b = Shop_IsState(&shop->state, Shop_UpdateEquipList_method);
    if (st->selling == 0) {
        if (a) {
            ItemParam *it = (ItemParam *)Shop_GetItemAt(shop, idx);
            int id = -1, kind = -1;
            if (it) {
                id = it->category;
                kind = it->id;
            }
            Item_FindOwned(id, kind, (const ItemParam **)&it, &number);
        } else if (b) {
            ItemParam *it = (ItemParam *)Shop_GetEquipAt(shop, idx);
            int id = -1, kind = -1;
            if (it) {
                id = it->category;
                kind = it->id;
            }
            Equip_FindOwned(id, kind, (const EquipParam **)&it, &number);
        }
    } else if (st->selling == 1) {
        if (a) {
            ItemParam *it = 0;
            Item_GetOwned(idx, (const ItemParam **)&it, &number);
        } else if (b) {
            ItemParam *it = 0;
            Equip_GetOwned(idx, (const EquipParam **)&it, (int)&number);
        }
    }
    Layout *lay = &shop->listLayout;
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(lay, (int)(void *)Layout_FindPart(lay, g_ShopSharNo0106Part), (Vec2 *)&pos);
    pos.x += g_DigitWidth;
    pos.x += 3.0f;
    pos.y -= 2.0f;
    LayoutColor c = Layout_GetPartColorNamed(lay, g_ShopSharNo0106Part);
    Number_DrawEx((int *)g_ShopDigitImages, (Vec2A *)(&(size = DrawOwnedCountSize())), (Vec2A *)&pos, number, 1, 1,
        c.word, 1, 15, 0, 0);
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
    virtual ~SurfB();
    virtual void Draw();
};

struct Surf : SurfB {
    char q[8];
};

void Shop_Draw(void *shopArg)
{
    Shop *shop = (Shop *)shopArg;
    Layout *layout = (Layout *)&shop->listLayout;
    Layout_ShowPart(layout, 0x55, 0);
    if (!shop->helpTab) {
        int item = 0;
        ShopParams *sub = &shop->params;
        if (sub->menuRow == 1) {
            int idx = sub->scroll + sub->row;
            if (sub->selling == 0) {
                if (sub->f5A == 1) {
                    int t;
                    if (sub->fC == 0)
                        t = Equip_GetSlot0();
                    else
                        t = Equip_GetSlot1();
                    item = t;
                } else {
                    item = (int)Shop_GetEquipAt((Shop *)shop, idx);
                }
            } else if (sub->selling == 1) {
                int n = 0;
                Equip_GetOwned(idx, (const EquipParam **)&item, (int)&n);
            }
            if (Equip_GetSkillName((EquipParam *)item)) {
                Layout_ShowPart(layout, 0x55, 1);
                const char *name = (const char *)Equip_GetSkillData08((EquipParam *)item);
                Vec2A pos;
                pos.x = 0.0f;
                pos.y = 0.0f;
                Vec2A *pp = &pos;
                Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopMpNoPart), (Vec2 *)pp);
                pos.x -= (*(Size2 *)&g_LayoutTextScale).w * 0.5f;
                pos.y += (*(Size2 *)&g_LayoutTextScale).h * 0.75f;
                LayoutColor c = Layout_GetPartColorNamed(layout, g_ShopMpNoPart);
                int v = c.word;
                memset(g_ShopNumberText, 0, 0x40);
                sprintf(g_ShopNumberText, s_fmt_02d_3, name);
                Layout_DrawText(
                    layout, (const Vec2 *)&pos, (const Vec2 *)&g_LayoutTextScale, g_ShopNumberText, v, 16, 3);
            }
        }
    }
    Shop_DrawMoney((Shop *)shop);
    Shop_DrawOwnedCount((Shop *)shop);
    Shop_DrawCenteredText((Shop *)shop);
    Shop_DrawDetail((Shop *)shop);
    Shop_DrawTopMenu((Shop *)shop);
    Shop_DrawCategoryMenu((Shop *)shop);
    Shop_DrawItemList((Shop *)shop);
    Shop_DrawEquipList((Shop *)shop);
    Shop_DrawConfirm((Shop *)shop);
    FadeRect_Draw((FadeRect *)&shop->fade);
    Layout_Draw((Layout *)&shop->layout);
    Layout_Draw(layout);
    PopupDialog_Draw((PopupDialog *)&shop->dialog);
    ScrollBar_Draw((ScrollBar *)&shop->scrollBar);
    MenuIndicator_Draw((Layout *)&shop->indicator);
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
    Surface_Draw((Surface *)&shop->confirmIcon);
}

struct S {
    char p[0x44];
    void *vt;
    char q[8];
    char ind[0x60];
    char fade[0x30];
    char dialog[0x130];
    char cursor[0xC], cursor2[0xC], slot[0x18];
    char l240[0x60], l2A0[0x60];
    Surface a300[3], a3F0[2], a490[7], a6C0[7], a8F0[7], aB20[2], aBC0[2], aC60;
    char seq[0x74];
    char text[0xC];
    char bar[0x90];
    int cursorPart, shopkeeper, fDC8, helpTab, repeatDelay;
    unsigned char fDD4, fDD5, itemListReady, equipListReady, confirmOpen, limitBuzzed;
};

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

void *Shop_LoadAssets(void *menuArg)
{
    S *menu = (S *)menuArg;
    Task_Ctor((Task *)menu, 0);
    menu->vt = Shop_vtable;
    Layout_Ctor((Layout *)menu->ind);
    FadeRect_Ctor((FadeRect *)menu->fade, 0xC0000000, 6, 0, 0);
    PopupDialog_Ctor((PopupDialog *)menu->dialog);
    ListCursor_Ctor(menu->cursor);
    ListCursor_Ctor(menu->cursor2);
    ShopSlot_Init((ShopSlot *)menu->slot);
    Layout_Init((Layout *)menu->l240);
    Layout_Init((Layout *)menu->l2A0);
    __vec_new(menu->a300, 3, 0x50, Surface_Ctor);
    __vec_new(menu->a3F0, 2, 0x50, Surface_Ctor);
    __vec_new(menu->a490, 7, 0x50, Surface_Ctor);
    __vec_new(menu->a6C0, 7, 0x50, Surface_Ctor);
    __vec_new(menu->a8F0, 7, 0x50, Surface_Ctor);
    __vec_new(menu->aB20, 2, 0x50, Surface_Ctor);
    __vec_new(menu->aBC0, 2, 0x50, Surface_Ctor);
    Surface_Ctor(&menu->aC60);
    ShopState_Ctor((StateOf<ShopParams> *)menu->seq);
    FileBuf_Ctor((FileRef *)menu->text);
    ScrollBar_Ctor((ScrollBar *)menu->bar);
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
            (int)s_interface_shop_msg_bin, (FileRef *)(int *)&g_ShopFiles.text.data, (int)&g_ShopFiles.text.size))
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
    FileRef_Set((PopupDialog *)menu->text, (*(int *)&g_ShopFiles.text.data), g_ShopFiles.text.size);
    Layout_Setup((Layout *)menu->l240, 0x403, 0x402, 0x130, 0, 1);
    Layout_Setup((Layout *)menu->l2A0, 0x404, 0x403, 0x130, 0, 1);
    for (unsigned int i = 0; i < 2; i++)
        Layout_SetPartNamed((Layout *)menu->l240, g_ShopParts[i].name, g_ShopParts[i].id);
    for (unsigned int i = 0; i < 29; i++)
        Layout_SetPartNamed((Layout *)menu->l2A0, g_ShopListParts[i].name, g_ShopListParts[i].id);
    for (unsigned int i = 0; i < 1; i++)
        Layout_ShowPartImageNamed((Layout *)menu->l240, g_ShopCursorPart[i], 0);
    for (unsigned int i = 0; i < 16; i++)
        Layout_ShowPartImageNamed((Layout *)menu->l2A0, g_ShopHiddenParts[i], 0);
    Layout_SetFlags((Layout *)menu->l240, g_LayoutHidden);
    Layout_SetFlags((Layout *)menu->l240, g_LayoutUseKeyOffsets);
    Layout_SetFlags((Layout *)menu->l2A0, g_LayoutHidden);
    Shop_SetModeImage((Shop *)menu);
    for (int i = 0; i < 3; i++)
        Setup(&menu->a300[i], 0x1340005, 14);
    for (int i = 0; i < 2; i++)
        Setup(&menu->a3F0[i], 0x1340004, 14);
    for (int i = 0; i < 7; i++) {
        Setup(&menu->a490[i], 0x1340042, 14);
        Setup(&menu->a6C0[i], 0x1340006, 14);
        Surface *surface = &menu->a8F0[i];
        SetupB(surface, 0x1340058, 13);
        surface->flags |= g_SurfaceAdditive;
    }
    for (int i = 0; i < 2; i++) {
        Setup(&menu->aB20[i], 0x1340006, 14);
        Setup(&menu->aBC0[i], 0x134000E, 14);
    }
    Setup(&menu->aC60, 0x1340004, 14);
    ScrollBar_SetupEx((ScrollBar *)menu->bar, 133.0f, 133.0f, 0xFF92C928, 0.0f, 0xFF293E00, 1, 14);
    MenuIndicator_Init((Layout *)menu->ind);
    menu->shopkeeper = Var_Get(VAR_CHAPTER);
    Shop_PlayFirstVoice((Shop *)menu);
    Shop_SetState((ScreenState *)menu->seq, Shop_UpdateTopMenu_method, 0);
    return menu;
}

inline void Leave(Shop *shop)
{
    Shop_SetPhase(&shop->state, 3);
    Layout_PlayMotion(&shop->layout, 8, 1, 0);
    Shop_SelectNext(shop);
}

void Shop_UpdateTopMenu(Shop *shop)
{
    switch (shop->state.phase) {
    case 0:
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
        Pos2W p(0.0f, r.selling * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&p);
        shop->cursorPart = g_ShopSharCsr00Part;
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&p);
        break;
    case 1:
        if (Layout_GetFrame(&shop->layout) == 11)
            Shop_SelectNext(shop);
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 2);
        break;
    case 2: {
        ShopParams r = shop->params;
        int cur = r.selling;
        int k = MenuInput_SelectUpDownWrap((Selection *)&cur, 2, 0);
        if (k == 1) {
            Shop_SelectPrev(shop);
            r.selling = cur;
            Layout_PlayMotion(&shop->layout, 5, 1, 0);
        } else if (k == 2) {
            Shop_SelectNext(shop);
            r.selling = cur;
            Layout_PlayMotion(&shop->layout, 4, 1, 0);
        }
        Pos2W p(0.0f, cur * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&p);
        bool ok = false, back = false;
        if (MenuInput_IsCirclePressed(3)) {
            ok = true;
        } else if (MenuInput_IsCrossPressed(1)) {
            back = true;
            r.f5B = 1;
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
        ShopParams r = shop->params;
        if (r.f5B == 1) {
            r.f59 = 1;
            r.f5B = 0;
        } else {
            switch (r.selling) {
            case 0:
            case 1:
                Shop_SetState(&shop->state, Shop_UpdateCategoryMenu_method, 0);
                break;
            default:
                r.f59 = 1;
                break;
            }
        }
        Shop_SetParam(&shop->state, &r);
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
    case 0:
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
        Pos2W p(0.0f, r.menuRow * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&p);
        shop->cursorPart = g_ShopSharCsr00Part;
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&p);
        Shop_SetPhase(&shop->state, 1);
        break;
    case 1: {
        int m = Layout_GetFrame(&shop->layout);
        int st = shop->layout.motion;
        if (m == 11 && st == 2)
            ShopPanel_SelectNext(shop);
    }
        if (Layout_IsMotionStop(&shop->layout))
            Shop_SetPhase(&shop->state, 2);
        break;
    case 2: {
        ShopParams r = shop->params;
        int cur = r.menuRow;
        int k = MenuInput_SelectUpDownWrap((Selection *)&cur, 2, 0);
        if (k == 1) {
            ShopPanel_SelectPrev(shop);
            r.menuRow = cur;
            Layout_PlayMotion(&shop->layout, 7, 1, 0);
        } else if (k == 2) {
            ShopPanel_SelectNext(shop);
            r.menuRow = cur;
            Layout_PlayMotion(&shop->layout, 6, 1, 0);
        }
        Pos2W p(0.0f, cur * 21.0f);
        Layout_SetPartOffsetNamed(&shop->layout, s_shar_32x32_00_6, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed(&shop->layout, shop->cursorPart, (const Vec2 *)&p);
        bool ok = false, back = false;
        if (MenuInput_IsCirclePressed(3)) {
            ok = true;
        } else if (MenuInput_IsCrossPressed(1)) {
            back = true;
            r.f5C.v = 1;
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
        if (r.f5C.v == 1) {
            r.menuRow = 0;
            r.f5C.v = 0;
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

inline void UpdateItemListOff(Surface *surface)
{
    surface->flags |= g_SurfaceHidden;
}

void Shop_UpdateItemList(Shop *shop)
{
    for (int i = 0; i < 7; i++) {
        UpdateItemListOff(&shop->countMarks[i]);
        UpdateItemListOff(&shop->listIcons[i]);
        UpdateItemListOff(&shop->rowBacks[i]);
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
        PopupDialog_SetLayer(&shop->dialog, 1);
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

inline void UpdateEquipListOff(Surface *surface)
{
    surface->flags |= g_SurfaceHidden;
}

void Shop_UpdateEquipList(Shop *shop)
{
    for (int i = 0; i < 7; i++) {
        UpdateEquipListOff(&shop->countMarks[i]);
        UpdateEquipListOff(&shop->listIcons[i]);
        UpdateEquipListOff(&shop->rowBacks[i]);
    }
    for (int i = 0; i < 3; i++)
        UpdateEquipListOff(&shop->equipIcons[i]);
    for (int i = 0; i < 2; i++)
        UpdateEquipListOff(&shop->equippedMarks[i]);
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
    Sound_PlayVoice(g_Sound, (int)((char *)voice), 1, delay, 0, 127);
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

inline void Col(Surface *surface, int c)
{
    surface->color = c;
}

inline void SetPos(Surface *surface, const Pos2W &v)
{
    surface->pos = v;
}

inline void Off(Surface *surface)
{
    surface->flags &= ~g_SurfaceHidden;
}

inline Pos2W DrawItemListDigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    Pos2W r = Vfpu_Vec2Add(&a, &b);
    return r;
}

inline void Rgb2(LayoutColor &c, int r, int g, int b)
{
    c.rgba[0] = r;
    c.rgba[1] = g;
    c.rgba[2] = b;
}

inline void Rgbu(LayoutColor &c, unsigned int v)
{
    Rgb2(c, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF);
}

void Shop_DrawItemList(Shop *shop)
{
    if (!Shop_IsState(&shop->state, Shop_UpdateItemList_method))
        return;
    if (!shop->itemListReady)
        return;
    Pos2W cur(0.0f, 0.0f);
    Layout_GetPartPos(&shop->listLayout,
        Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopItemListSharPpt03Part), (Vec2 *)&cur);
    Pos2W ic(0.0f, 0.0f);
    Layout_GetPartPos(&shop->listLayout,
        Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopItemListItemIcon03Part), (Vec2 *)&ic);
    ShopParams *shopParams = &shop->params;
    if (shopParams->selling == 0) {
        Pos2W step(-8.0f, 0.0f);
        Pos2W num(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopItemListSharNo0108Part), (Vec2 *)&num);
        num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
        num.x -= 2.0f;
        num.y -= 2.0f;
        LayoutColor cn = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListSharNo0108Part);
        Pos2W fr(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopItemListSharCsr03Part2), (Vec2 *)&fr);
        V3 z;
        Layout_GetPartOffset3Named(&shop->listLayout, g_ShopItemListSharCsr03Part2, (Vec3W *)&z);
        fr.x -= z.x;
        fr.y -= z.y;
        int n = Shop_CountOwnedItems(shop);
        if (8 <= n)
            n = 7;
        if (n <= 0) {
            Pos2W e(0.0f, 0.0f);
            Layout_GetPartPos(&shop->listLayout,
                Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopItemListFont06Part), (Vec2 *)&e);
            LayoutColor ec = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListFont06Part);
            Layout_DrawText(&shop->listLayout, (const Vec2 *)&e, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                "-NO DATA-", ec.word, 16, 3);
        } else {
            ShopParams *params = shopParams;
            for (int i = 0; i < n; i++) {
                ItemParam *it = (ItemParam *)Shop_GetItemAt(shop, params->scroll + i);
                if (it) {
                    Pos2W x_to;
                    Pos2W size;
                    Pos2W tp(0.0f, 0.0f);
                    Layout_GetPartPos(&shop->listLayout,
                        Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopItemListFont06Part), (Vec2 *)&tp);
                    LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListFont06Part);
                    LayoutColor c2 = cn;
                    if (!Shop_CanBuyItem(it, params->quantity, 0) || Shop_IsItemEntryKind2(shop, it) == 1) {
                        unsigned int k = g_ShopDisabledColor;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&shop->countMarks[i], c2.word);
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                    } else {
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                        if (i == params->row) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&shop->countMarks[i], c2.word);
                    }
                    SetPos(&shop->countMarks[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&shop->listIcons[i], Item_GetIconImage(it->category, it->id));
                    SetPos(&shop->listIcons[i], ic);
                    ic.y += 19.0f;
                    SetPos(&shop->rowBacks[i], fr);
                    fr.y += 19.0f;
                    x_to = Add(tp, step);
                    Layout_DrawText(&shop->listLayout, (const Vec2 *)&x_to, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                        it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    Pos2W np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DrawItemListDigitSize();
                    Number_DrawEx(
                        g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&np, it->price, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&shop->countMarks[i]);
                    Off(&shop->listIcons[i]);
                    Off(&shop->rowBacks[i]);
                }
            }
        }
    } else if (shopParams->selling == 1) {
        int n = Item_CountOwned();
        if (n >= 8)
            n = 7;
        Pos2W step(-8.0f, 0.0f);
        Pos2W num(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopItemListSharNo0108Part2), (Vec2 *)&num);
        num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
        num.x -= 2.0f;
        num.y -= 2.0f;
        LayoutColor cn = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListSharNo0108Part2);
        Pos2W fr(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopItemListSharCsr03Part3), (Vec2 *)&fr);
        V3 z;
        Layout_GetPartOffset3Named(&shop->listLayout, g_ShopItemListSharCsr03Part3, (Vec3W *)&z);
        fr.x -= z.x;
        fr.y -= z.y;
        if (n <= 0) {
            Pos2W e(0.0f, 0.0f);
            Layout_GetPartPos(&shop->listLayout,
                Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopItemListFont06Part2), (Vec2 *)&e);
            LayoutColor ec = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListFont06Part2);
            Layout_DrawText(&shop->listLayout, (const Vec2 *)&e, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                "-NO DATA-", ec.word, 16, 3);
        } else {
            for (int i = 0; i < n; i++) {
                ItemParam *it = 0;
                int qty = 0;
                if (Item_GetOwned(shopParams->scroll + i, &it, &qty)) {
                    Pos2W x_to;
                    Pos2W size;
                    Pos2W tp(0.0f, 0.0f);
                    Layout_GetPartPos(&shop->listLayout,
                        Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopItemListFont06Part2), (Vec2 *)&tp);
                    LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemListFont06Part2);
                    LayoutColor c2 = cn;
                    if (!Shop_CanSellItem(it)) {
                        unsigned int k = g_ShopDisabledColor;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&shop->countMarks[i], c2.word);
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                    } else {
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                        if (i == shopParams->row) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&shop->countMarks[i], c2.word);
                    }
                    SetPos(&shop->countMarks[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&shop->listIcons[i], Item_GetIconImage(it->category, it->id));
                    SetPos(&shop->listIcons[i], ic);
                    ic.y += 19.0f;
                    SetPos(&shop->rowBacks[i], fr);
                    fr.y += 19.0f;
                    x_to = Add(tp, step);
                    Layout_DrawText(&shop->listLayout, (const Vec2 *)&x_to, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                        it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    Pos2W np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DrawItemListDigitSize();
                    Number_DrawEx(
                        g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&np, it->sellPrice, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&shop->countMarks[i]);
                    Off(&shop->listIcons[i]);
                    Off(&shop->rowBacks[i]);
                }
            }
        }
    }
}

inline Pos2W DrawEquipListDigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

inline void Sub(Pos2W &d, float x, float y)
{
    d.x -= x;
    d.y -= y;
}

inline void Sub(Pos2W &d, const Pos2W &o)
{
    d.x -= o.x;
    d.y -= o.y;
}

void Shop_DrawEquipList(Shop *shop)
{
    if (!Shop_IsState(&shop->state, Shop_UpdateEquipList_method))
        return;
    if (!shop->equipListReady)
        return;
    Pos2W cur(0.0f, 0.0f);
    Layout_GetPartPos(&shop->listLayout,
        Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopEquipListSharPpt03Part), (Vec2 *)&cur);
    Pos2W ic(0.0f, 0.0f);
    Layout_GetPartPos(&shop->listLayout,
        Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopEquipListItemIcon03Part), (Vec2 *)&ic);
    ShopParams *shopParams = &shop->params;
    if (shopParams->selling == 0) {
        Pos2W step(-8.0f, 0.0f);
        Pos2W num(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopEquipListSharNo0108Part), (Vec2 *)&num);
        num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
        num.x -= 2.0f;
        num.y -= 2.0f;
        LayoutColor cn = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListSharNo0108Part);
        Pos2W fr(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopEquipListSharCsr03Part), (Vec2 *)&fr);
        V3 z;
        Layout_GetPartOffset3Named(&shop->listLayout, g_ShopEquipListSharCsr03Part, (Vec3W *)&z);
        fr.x -= z.x;
        fr.y -= z.y;
        int n = Shop_CountOwnedEquips(shop);
        if (n >= 8)
            n = 7;
        if (n <= 0) {
            Pos2W e(0.0f, 0.0f);
            Layout_GetPartPos(&shop->listLayout,
                Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopEquipListFont06Part), (Vec2 *)&e);
            LayoutColor ec = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListFont06Part);
            Layout_DrawText(&shop->listLayout, (const Vec2 *)&e, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                "-NO DATA-", ec.word, 16, 3);
        } else {
            for (int i = 0; i < n; i++) {
                EquipParam *it = (EquipParam *)Shop_GetEquipAt(shop, shopParams->scroll + i);
                if (it) {
                    Pos2W to;
                    Pos2W size;
                    Pos2W tp(0.0f, 0.0f);
                    Layout_GetPartPos(&shop->listLayout,
                        Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopEquipListFont06Part), (Vec2 *)&tp);
                    LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListFont06Part);
                    LayoutColor c2 = cn;
                    if (!Shop_CanBuyEquip((EquipParam *)it, shopParams->quantity, 0)) {
                        unsigned int k = g_ShopDisabledColor;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&shop->countMarks[i], c2.word);
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                    } else {
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                        if (i == shopParams->row) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&shop->countMarks[i], c2.word);
                    }
                    SetPos(&shop->countMarks[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&shop->listIcons[i], 0x1340005);
                    SetPos(&shop->listIcons[i], ic);
                    ic.y += 19.0f;
                    SetPos(&shop->rowBacks[i], fr);
                    fr.y += 19.0f;
                    to = Add(tp, step);
                    Layout_DrawText(&shop->listLayout, (const Vec2 *)&to, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                        it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    Pos2W np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DrawEquipListDigitSize();
                    Number_DrawEx(
                        g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&np, it->price, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&shop->countMarks[i]);
                    Off(&shop->listIcons[i]);
                    Off(&shop->rowBacks[i]);
                }
            }
        }
    } else if (shopParams->selling == 1) {
        Pos2W step(-8.0f, 0.0f);
        Pos2W num(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopEquipListSharNo0108Part2), (Vec2 *)&num);
        num.x -= g_DigitWidth * 7.0f + g_DigitWidth;
        num.x -= 2.0f;
        num.y -= 2.0f;
        LayoutColor cn = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListSharNo0108Part2);
        Pos2W fr(0.0f, 0.0f);
        Layout_GetPartPos(&shop->listLayout,
            Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopEquipListSharCsr03Part2), (Vec2 *)&fr);
        V3 z;
        Layout_GetPartOffset3Named(&shop->listLayout, g_ShopEquipListSharCsr03Part2, (Vec3W *)&z);
        fr.x -= z.x;
        fr.y -= z.y;
        int n = Equip_CountOwnedAll();
        if (n >= 8)
            n = 7;
        if (n <= 0) {
            Pos2W e(0.0f, 0.0f);
            Layout_GetPartPos(&shop->listLayout,
                Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopEquipListFont06Part2), (Vec2 *)&e);
            LayoutColor ec = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListFont06Part2);
            Layout_DrawText(&shop->listLayout, (const Vec2 *)&e, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                "-NO DATA-", ec.word, 16, 3);
        } else {
            for (int i = 0; i < n; i++) {
                EquipParam *it = 0;
                int qty = 0;
                if (Equip_GetOwned(shopParams->scroll + i, (const EquipParam **)&it, (int)&qty)) {
                    Pos2W to;
                    Pos2W size;
                    Pos2W tp(0.0f, 0.0f);
                    Layout_GetPartPos(&shop->listLayout,
                        Layout_FindPart((Layout *)((char *)&shop->listLayout), g_ShopEquipListFont06Part2),
                        (Vec2 *)&tp);
                    LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopEquipListFont06Part2);
                    LayoutColor c2 = cn;
                    if (!Shop_CanSellEquip((int *)it)) {
                        unsigned int k = g_ShopDisabledColor;
                        Rgbu(c, k);
                        Rgbu(c2, k);
                        Col(&shop->countMarks[i], c2.word);
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                    } else {
                        Col(&shop->listIcons[i], c.word);
                        Col(&shop->rowBacks[i], c.word);
                        if (i == shopParams->row) {
                            c2.rgba[0] = 13;
                            c.rgba[0] = 13;
                            c2.rgba[1] = 48;
                            c.rgba[1] = 48;
                            c2.rgba[2] = 72;
                            c.rgba[2] = 72;
                        }
                        Col(&shop->countMarks[i], c2.word);
                    }
                    SetPos(&shop->countMarks[i], cur);
                    cur.y += 19.0f;
                    Surface_SetResource(&shop->listIcons[i], 0x1340005);
                    SetPos(&shop->listIcons[i], ic);
                    ic.y += 19.0f;
                    SetPos(&shop->rowBacks[i], fr);
                    fr.y += 19.0f;
                    to = Add(tp, step);
                    Layout_DrawText(&shop->listLayout, (const Vec2 *)&to, (const Vec2 *)((Pos2W *)&g_LayoutTextScale),
                        it->name, c.word, 0, 3);
                    step.y += 19.0f;
                    Pos2W np;
                    np.x = num.x;
                    np.y = num.y;
                    np.y += i * 19.0f;
                    size = DrawEquipListDigitSize();
                    Number_DrawEx(
                        g_ShopDigitImages, (Vec2A *)&size, (Vec2A *)&np, it->sellPrice, 6, 1, c2.word, 1, 15, 0, 0);
                    Off(&shop->countMarks[i]);
                    Off(&shop->listIcons[i]);
                    Off(&shop->rowBacks[i]);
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

inline Pos2W DigitSize()
{
    Pos2W r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void Shop_DrawConfirmText(Shop *shop, int val, int b, int c, int d, int id, const char *extra)
{
    const char *text = (const char *)Chunk_Find(((char *)&shop->text), id);
    Pos2W size;
    VZ p;
    p.x = -Text_MeasureExpanded((unsigned char *)text, -1) * g_LayoutTextOffsetY;
    Layout *layout = (Layout *)((char *)&shop->listLayout);
    Layout_DrawTextNamed(
        layout, g_ShopFont04Part, (const Vec2 *)&g_LayoutTextScale, text, (const Vec2 *)&p, 0, 3, -1, 0);
    if (extra) {
        Pos2W e;
        e.x = 0;
        const char *n = g_ShopFont05Part;
        e.y = 0;
        Layout_DrawTextNamed(layout, n, (const Vec2 *)&g_LayoutTextScale, extra, (const Vec2 *)&e, 0, 3, -1, 0);
    }
    VZ r;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopItemIcon02Part), (Vec2 *)&r);
    LayoutColor cr = Layout_GetPartColorNamed(layout, g_ShopItemIcon02Part);
    shop->confirmIcon.flags &= ~g_SurfaceHidden;
    shop->confirmIcon.pos = r;
    shop->confirmIcon.color = cr.word;
    ShopParams *sel = ((ShopParams *)&shop->params);
    Surface_SetResource(&shop->confirmIcon, Item_GetIconImage(sel->itemCategory, sel->itemId));
    VZ t;
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopSharNo0100Part), (Vec2 *)&t);
    t.x += 8.0f;
    t.y += -2.0f;
    LayoutColor k = Layout_GetPartColorNamed(layout, g_ShopSharNo0100Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, val, 1, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopSharNo0101Part), (Vec2 *)&t);
    t.x += 8.0f;
    t.y += -2.0f;
    k = Layout_GetPartColorNamed(layout, g_ShopSharNo0101Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, b, 1, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopSharNo0104Part), (Vec2 *)&t);
    t.x -= g_DigitWidth * 7.0f + g_DigitWidth;
    t.x -= 2.0f;
    t.y -= 2.0f;
    k = Layout_GetPartColorNamed(layout, g_ShopSharNo0104Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, c, 6, 1, k.word, 1, 15, 0, 0);
    Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopSharNo0105Part), (Vec2 *)&t);
    t.x -= g_DigitWidth * 7.0f + g_DigitWidth;
    t.x -= 2.0f;
    t.y -= 2.0f;
    k = Layout_GetPartColorNamed(layout, g_ShopSharNo0105Part);
    Number_DrawEx(g_ShopDigitImages, (Vec2A *)(&(size = DigitSize())), (Vec2A *)&t, d, 6, 1, k.word, 1, 15, 0, 0);
}

inline int Fade(int c, int k)
{
    return ((k >> 24) & 0xFF) << 24 | ((c >> 16) & 0xFF) << 16 | ((c >> 8) & 0xFF) << 8 | (c & 0xFF);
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
    int idx = params->row + params->scroll;
    Pos2W o(-8.0f, 0.0f);
    if (params->menuRow == 0) {
        char *e = 0;
        int n;
        if (params->selling == 0) {
            e = (char *)Shop_GetItemAt(shop, idx);
        } else if (params->selling == 1) {
            n = 0;
            Item_GetOwned(params->scroll + params->row, (const ItemParam **)&e, &n);
        }
        if (!e)
            return;
        Pos2W p(0.0f, 0.0f);
        Layout *layout = (Layout *)((char *)&shop->listLayout);
        Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopItemIcon04Part), (Vec2 *)&p);
        LayoutColor c = Layout_GetPartColorNamed(layout, g_ShopItemIcon04Part);
        for (int i = 0; i < 1; i++) {
            int id = -1;
            if (shop->helpTab == 0)
                id = 0x1340011;
            else if (shop->helpTab == 1)
                id = 0x1340012;
            Surface *mark = &shop->effectIcons[i];
            Surface_SetResource(mark, id);
            mark->color = Fade(mark->color, c.word);
            mark->pos = p;
            p.y += 19.0f;
        }
        if (shop->helpTab == 0) {
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, e + 0x64, (const Vec2 *)&o, 16, 3, -1, 0);
        } else if (shop->helpTab == 1) {
            const char *a = e + 0x94;
            const char *b = e + 0xC4;
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, a, (const Vec2 *)&o, 16, 3, -1, 0);
            o.y += 20.0f;
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, b, (const Vec2 *)&o, 16, 3, -1, 0);
        }
    } else if (params->menuRow == 1) {
        char *e = 0;
        int n;
        if (params->f5A) {
            if (params->fC == 0)
                e = (char *)Equip_GetSlot0();
            else if (params->fC == 1)
                e = (char *)Equip_GetSlot1();
        } else if (params->selling == 0) {
            e = (char *)Shop_GetEquipAt(shop, idx);
        } else if (params->selling == 1) {
            n = 0;
            Equip_GetOwned(params->scroll + params->row, (const EquipParam **)&e, (int)&n);
        }
        if (!e)
            return;
        int a = -1;
        int b = -1;
        Equip_GetEffectIcons((EquipParam *)e, shop->helpTab, &a, &b);
        if (shop->helpTab == 1) {
            Surface_SetResource(&shop->effectIcons[0], a);
            Surface_SetResource(&shop->effectIcons[1], b);
        } else {
            Surface_SetResource(&shop->effectIcons[0], b);
            Surface_SetResource(&shop->effectIcons[1], a);
        }
        int c = -1;
        int d = -1;
        Equip_GetSkillIcons((EquipParam *)e, shop->helpTab, (unsigned int *)&c, (unsigned int *)&d);
        Surface_SetResource(&shop->skillIcons[0], c);
        Surface_SetResource(&shop->skillIcons[1], d);
        if (shop->helpTab == 0) {
            const char *t = (const char *)Command_FormatBoostMp((EquipParam *)e);
            const char *x = 0;
            const char *y = 0;
            const char *z = 0;
            Equip_FormatEffectText((EquipParam *)e, (char **)&x, &y, &z);
            Layout *layout = (Layout *)((char *)&shop->listLayout);
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, t, (const Vec2 *)&o, 16, 3, -1, 0);
            Layout_DrawTextNamed(
                layout, g_ShopFont09Part, (const Vec2 *)&g_LayoutTextScale, x, (const Vec2 *)&o, 16, 3, -1, 0);
            o.y = 20.0f;
            t = (const char *)Equip_GetSkillName((EquipParam *)e);
            Equip_GetSkillTexts((EquipParam *)e, &x, &y, &z);
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, t, (const Vec2 *)&o, 16, 3, -1, 0);
            Layout_DrawTextNamed(
                layout, g_ShopFont09Part, (const Vec2 *)&g_LayoutTextScale, x, (const Vec2 *)&o, 16, 3, -1, 0);
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopItemIcon04Part), (Vec2 *)&p);
            LayoutColor c1 = Layout_GetPartColorNamed(layout, g_ShopItemIcon04Part);
            Pos2W q(0.0f, 0.0f);
            Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopEqpColonPart), (Vec2 *)&q);
            LayoutColor c2 = Layout_GetPartColorNamed(layout, g_ShopEqpColonPart);
            for (int i = 0; i < 2; i++) {
                Surface *icon = &shop->skillIcons[i];
                icon->color = Fade(icon->color, c2.word);
                icon->pos = q;
                q.y += 20.0f;
                Surface *mark = &shop->effectIcons[i];
                mark->color = Fade(mark->color, c1.word);
                mark->pos = p;
                p.y += 20.0f;
            }
        } else if (shop->helpTab == 1) {
            const char *a = e + 0x58;
            const char *b = e + 0x88;
            Layout *layout = (Layout *)((char *)&shop->listLayout);
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, a, (const Vec2 *)&o, 16, 3, -1, 0);
            o.y += 20.0f;
            Layout_DrawTextNamed(
                layout, g_ShopFont08Part, (const Vec2 *)&g_LayoutTextScale, b, (const Vec2 *)&o, 16, 3, -1, 0);
            Pos2W p(0.0f, 0.0f);
            Layout_GetPartPos(layout, Layout_FindPart(layout, g_ShopItemIcon04Part), (Vec2 *)&p);
            LayoutColor c1 = Layout_GetPartColorNamed(layout, g_ShopItemIcon04Part);
            for (int i = 0; i < 1; i++) {
                Surface *mark = &shop->effectIcons[i];
                mark->color = Fade(mark->color, c1.word);
                mark->pos = p;
                p.y += 19.0f;
            }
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

inline void SetRgb(LayoutColor &c, int r, int g, int b)
{
    c.rgba[0] = r;
    c.rgba[1] = g;
    c.rgba[2] = b;
}

inline void Rgb(LayoutColor &c, unsigned int v)
{
    SetRgb(c, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF);
}

void Shop_DrawEquipSlots(Shop *shop)
{
    ShopParams *sel = (ShopParams *)&shop->params;
    EquipParam *e1 = (EquipParam *)Equip_GetSlot0();
    EquipParam *e2 = (EquipParam *)Equip_GetSlot1();
    const char *n1 = e1 ? e1->name : g_EquipSlotEmptyText;
    const char *n2 = e2 ? e2->name : g_EquipSlotEmptyText;
    Equip_GetOwnedCount((EquipParam *)e1);
    Equip_GetOwnedCount((EquipParam *)e2);
    int cur = sel->fC;
    bool first = cur == 0;
    bool second = cur == 1;
    DrawEquipSlotsView p;
    Layout_DrawTextNamed(&shop->listLayout, g_ShopFont07Part, (const Vec2 *)&g_LayoutTextScale, n1, (const Vec2 *)&p, 0,
        3, first ? 0xFF48300D : -1, 1);
    p.y += 23.0f;
    Layout_DrawTextNamed(&shop->listLayout, g_ShopFont07Part, (const Vec2 *)&g_LayoutTextScale, n2, (const Vec2 *)&p, 0,
        3, second ? 0xFF48300D : -1, 1);
    if (first) {
        LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSlot01Part);
        c.rgba[0] = 13;
        c.rgba[1] = 48;
        c.rgba[2] = 72;
        c.rgba[3] = 255;
        Layout_OverridePartColorNamed(&shop->listLayout, g_ShopSlot01Part, c);
    }
    if (second) {
        LayoutColor c = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSlot02Part);
        c.rgba[0] = 13;
        c.rgba[1] = 48;
        c.rgba[2] = 72;
        c.rgba[3] = 255;
        Layout_OverridePartColorNamed(&shop->listLayout, g_ShopSlot02Part, c);
    }
    DrawEquipSlotsView q;
    Layout_GetPartPos(
        &shop->listLayout, Layout_FindPart((Layout *)(&shop->listLayout), g_ShopItemIcon00Part), (Vec2 *)&q);
    LayoutColor cq = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemIcon00Part);
    (*(Vec2WA *)&shop->equipIcons) = q;
    shop->equipIcons[0].color = cq.word;
    shop->equipIcons[0].flags &= ~g_SurfaceHidden;
    (*(Vec2WA *)&shop->equippedMarks) = q;
    shop->equippedMarks[0].color = cq.word;
    if (Equip_GetSlot0())
        shop->equippedMarks[0].flags &= ~g_SurfaceHidden;
    q.y += 23.0f;
    (*(Vec2WA *)&shop->equipIcons[1]) = q;
    shop->equipIcons[1].color = cq.word;
    shop->equipIcons[1].flags &= ~g_SurfaceHidden;
    (*(Vec2WA *)&shop->equippedMarks[1]) = q;
    shop->equippedMarks[1].color = cq.word;
    if (Equip_GetSlot1())
        shop->equippedMarks[1].flags &= ~g_SurfaceHidden;
    int hp = 0;
    void *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (actor)
        hp = Chara_GetMaxMp((Actor *)actor);
    DrawEquipSlotsView r;
    Layout_GetPartPos(
        &shop->listLayout, Layout_FindPart((Layout *)(&shop->listLayout), g_ShopSharNo0600Part), (Vec2 *)&r);
    r.x -= 12.0f;
    LayoutColor cr = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSharNo0600Part);
    if (sel->fC == 0)
        Shop_DrawCounter(shop, (const Vec2 *)&r, hp, cr.word);
    else if (sel->fC == 1)
        Shop_DrawCounter(shop, (const Vec2 *)&r, hp, cr.word);
    DrawEquipSlotsView t;
    Layout_GetPartPos(
        &shop->listLayout, Layout_FindPart((Layout *)(&shop->listLayout), g_ShopSharNo0601Part), (Vec2 *)&t);
    t.x -= 12.0f;
    LayoutColor ct = Layout_GetPartColorNamed(&shop->listLayout, g_ShopSharNo0601Part);
    EquipParam *equipParam = 0;
    int qty = 0;
    Equip_FindOwned(sel->itemCategory, sel->itemId, (const EquipParam **)&equipParam, &qty);
    if (equipParam) {
        int n;
        if (sel->fC == 0)
            n = Equip_GetBoostedMpSlot0((EquipEntry *)equipParam);
        else
            n = Equip_GetBoostedMpSlot1((EquipEntry *)equipParam);
        if (!Equip_IsEquipped((EquipEntry *)equipParam)) {
            if (n < hp)
                Rgb(ct, (*(unsigned int *)&g_StatUpColor));
            else if (hp < n)
                Rgb(ct, (*(unsigned int *)&g_StatDownColor));
        }
        Shop_DrawCounter(shop, (const Vec2 *)&t, n, ct.word);
    }
    {
        EquipParam *equipParam = 0;
        int qty2 = 0;
        if (Equip_FindOwned(sel->itemCategory, sel->itemId, (const EquipParam **)&equipParam, &qty2)) {
            VN u(-8.0f, 0.0f);
            Layout_DrawTextNamed(&shop->listLayout, g_ShopEquipSlotsFont00Part, (const Vec2 *)&g_LayoutTextScale,
                equipParam->name, (const Vec2 *)&u, 0, 3, -1, 0);
            DrawEquipSlotsView w;
            Layout_GetPartPos(
                &shop->listLayout, Layout_FindPart((Layout *)(&shop->listLayout), g_ShopItemIcon01Part), (Vec2 *)&w);
            LayoutColor cw = Layout_GetPartColorNamed(&shop->listLayout, g_ShopItemIcon01Part);
            (*(Vec2WA *)&shop->equipIcons[2]) = w;
            shop->equipIcons[2].color = cw.word;
            shop->equipIcons[2].flags &= ~g_SurfaceHidden;
        }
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

int Shop_IsSoldOut(int arg0, int arg1)
{
    int r0 = Shop_GetSoldOutFlag(arg0, arg1);
    if (r0 < 0) {
        return 0;
    }
    int r1 = Flag_Get(r0);
    if (r1 == 0) {
        return 0;
    }
    return 1;
}

struct GetSoldOutFlagE {
    int val;
    int key;
};

extern "C" {
extern struct GetSoldOutFlagE g_SoldOutFlags[1];
}

int Shop_GetSoldOutFlag(int a, int b)
{
    int k = (a << 16) | b;
    for (unsigned i = 0; i < 22; i++)
        if (k == g_SoldOutFlags[i].key)
            return g_SoldOutFlags[i].val;
    return -1;
}

void Shop_SetSoldOut(int arg0, int arg1)
{
    int result = Shop_GetSoldOutFlag(arg0, arg1);
    if (result < 0) {
        return;
    }
    Flag_Set(result, 1);
}

int Shop_IsStockFull(int arg0, int arg1)
{
    int result = Inventory_GetFreeSpace(arg0, arg1);
    if (result > 0) {
        return 0;
    }
    return 1;
}

int Shop_CanSellItem(ItemParam *item)
{
    if (item == 0) {
        return 0;
    }
    return (0 < item->sellPrice);
}

unsigned char Shop_CanSellEquip(int *param_1)
{
    int iVar1;
    unsigned int local_10;
    int local_c;
    if (param_1 == (int *)0x0) {
        return 0;
    }
    iVar1 = Equip_IsEquipped((EquipEntry *)param_1);
    if (iVar1 == 1) {
        local_10 = 0;
        local_c = 0;
        Equip_FindOwned(*param_1, param_1[1], (const EquipParam **)&local_10, &local_c);
        return local_c > 1;
    }
    return 0 < param_1[0x15];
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
    int part = Mob_FindPart(((Mob *)shop->mob)->layout, "tab");
    if (part != -1)
        Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, icon);
    part = Mob_FindPart(((Mob *)shop->mob)->layout, "tab02");
    if (part != -1)
        Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, frame);
    part = Mob_FindPart(((Mob *)shop->mob)->layout, "help_icon");
    if (part != -1) {
        if (isNew)
            Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, 0x1340011);
        else
            Mob_SetPartImage(((Mob *)shop->mob)->layout, part, 0, -1);
    }
}

void ShopGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

extern "C" {
extern const ScreenStateFunc Shop_NoState_method;

StateOf<ShopParams> *ShopState_Ctor(StateOf<ShopParams> *s)
{
    s->state.current = Shop_NoState_method;
    s->state.previous = Shop_NoState_method;
    s->state.phase = 0;
    s->params.selling = 0;
    s->params.menuRow = 0;
    s->params.f8 = 0;
    s->params.fC = 0;
    s->params.scroll = 0;
    s->params.row = 0;
    s->params.quantity = 1;
    s->params.itemCategory = 0;
    s->params.itemId = 0;
    s->params.f24 = 0;
    s->params.f58 = 1;
    s->params.f59 = 0;
    s->params.f5A = 0;
    s->params.f5B = 0;
    s->params.f5C = 0;
    memset(s->params.list, 0, sizeof(s->params.list));
    return s;
}
}

void ShopState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void Shop_CallState(const void *f, Menu *menu)
{
    if (*((const Fn *)f))
        (((O *)menu)->**((const Fn *)f))();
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

struct O {
    char p[0x14];
    ShopParams cur;
};

inline bool Same(const ShopParams *shopParams, const ShopParams *b)
{
    return shopParams == b;
}

inline bool Diff(const ShopParams *shopParams, const ShopParams *b)
{
    return !Same(shopParams, b);
}

void Shop_SetParam(void *o, const ShopParams *shopParams)
{
    ShopParams *current = &((O *)o)->cur;
    if (Diff(shopParams, current))
        *current = *(shopParams);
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
