#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/layout_part_pos.h"
#include "game/force_inline.h"
#include "game/item_menu.h"
#include "game/array_funcs.h"
#include "game/command_funcs.h"
#include "game/day_result_globals.h"
#include "game/dungeon_menu_globals.h"
#include "game/equip_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/item_funcs.h"
#include "game/item_menu_funcs.h"
#include "game/item_menu_globals.h"
#include "game/item_menu_icon_funcs.h"
#include "game/item_menu_row_funcs.h"
#include "game/item_menu_state_funcs.h"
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
#include "game/number_funcs.h"
#include "game/pak_funcs.h"
#include "game/panel_surface.h"
#include "game/part_id.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/scroll_bar_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/selection_parts.h"
#include "game/shop_globals.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_globals.h"
#include "game/vec.h"
#include "game/vec_copy.h"
#include "game/vfpu_funcs.h"
#ifdef CCC_PORT
#include "wide.h"
#endif

extern "C" {
extern const PartId g_ItemMenuParts[7];
extern REF(const char) g_ItemMenuOpenParts[4];
extern REF(const char) g_ItemMenuShar32x32CsrPart;
extern REF(const char) g_ItemMenuItemTab00Part;
extern REF(const char) g_ItemMenuItemTtl02Part;
extern REF(const char) g_ItemMenuFont00Part;
extern REF(const char) g_ItemMenuListSharCsr00Part;
extern REF(const char) g_ItemMenuSharX00Part;
extern REF(const char) g_ItemMenuSharNo01Part;
extern REF(const char) g_ItemMenuItemIcon00Part;
extern const char g_ItemDigitImages[UNSIZED];
extern REF(const char) g_ItemMenuFont01Part;
extern REF(const char) g_ItemMenuFont02Part;
extern REF(const char) g_ItemMenuMpNoPart;
extern REF(const char) g_ItemMenuItemHelp00Part;
extern char g_ItemDetailMpText[0x40];
extern REF(const char) g_ItemMenuSharCsr00Part;
extern REF(const char) g_ItemMenuCodeIcon01Part;
extern REF(const char) g_ItemMenuSharColonPart;
extern REF(const char) g_ItemMenuShar32x3206Part;
extern ScreenStateFunc ItemMenu_NoState_method;
extern const ScreenStateFunc ItemMenu_UpdateOpen_method, ItemMenu_LoadAssets_method, ItemMenu_Unload_method,
    ItemMenu_ReleasePack_method, ItemMenu_Finish_method, ItemMenu_UpdateMain_method, ItemMenu_UpdateClose_method;
extern char s_pack_itemmenu[UNSIZED], s_interface_item_msg_bin[UNSIZED], s_interface_item_item_all_00_dat[UNSIZED],
    s_interface_item_0000_mob[UNSIZED], s_interface_item_item_00_txb[UNSIZED], s_pack_itemmenu_pak[];
extern const char s_fmt_02d_2[UNSIZED];
}

bool ItemMenu_Open(void)
{
    if (!g_ItemMenu) {
        ItemMenu *r = 0;
        ItemMenu *p = (ItemMenu *)Mem_New(0xAD0);
        if (p) {
            ItemMenu_Ctor(p);
            r = p;
        }
        g_ItemMenu = r;
        g_ItemMenuText.data = 0;
        g_ItemMenuText.size = 0;
    }
    return g_ItemMenu != 0;
}

void ItemMenu_Close(void)
{
    if (g_ItemMenu) {
        g_ItemMenu->done = 1;
        g_ItemMenu = 0;
    }
}

void ItemMenu_Start(void)
{
    struct ItemMenu *itemMenu = g_ItemMenu;
    if (itemMenu) {
        struct ItemMenuParams next;
        next.itemScroll = itemMenu->params.itemScroll;
        next.itemRow = itemMenu->params.itemRow;
        next.equipScroll = itemMenu->params.equipScroll;
        next.equipRow = itemMenu->params.equipRow;
        next.f10 = itemMenu->params.f10;
        next.f14 = itemMenu->params.f14;
        next.started.v = 1;
        ItemMenu_SetParam(&itemMenu->state, &next);
    }
}

int ItemMenu_IsDone(void)
{
    return (*(unsigned int *)&g_ItemMenu) < 1;
}

int ItemMenu_IsReady(void)
{
    if (g_ItemMenu == 0)
        return 0;
    return ItemMenu_IsState(&g_ItemMenu->state, ItemMenu_UpdateOpen_method);
}

void ItemMenu_Draw(ItemMenu *itemMenu)
{
#ifdef CCC_PORT
    WidePlace page(LABEL_MENU_LIST);
#endif
    int i;
    ItemMenu_DrawDetail(itemMenu);
    Layout_Draw(&itemMenu->layout);
    MenuIndicator_Draw(&itemMenu->indicator);
    ScrollBar_Draw(&itemMenu->scrollBar);
    ItemMenu_DrawList(itemMenu);
    {
        int j;
        for (j = 0; j < 6; j++) {
            Surface_Draw(&itemMenu->rows[j].icon);
            Surface_Draw(&itemMenu->rows[j].surfaceF0);
            Surface_Draw(&itemMenu->rows[j].icon2);
            Surface_Draw(&itemMenu->rows[j].equippedMark);
        }
    }
    for (i = 0; i < 2; i++) {
        Surface_Draw(&itemMenu->icons[i].surface0);
        Surface_Draw(&itemMenu->icons[i].surface50);
    }
}

void ItemMenu_Dtor(ItemMenu *menu, int flags)
{
    if (menu) {
        menu->vtable = ItemMenu_vtable;
        ItemMenuState_Dtor(&menu->state, 2);
        FileBuf_Dtor((Addr)&menu->text, 2);
        ScrollBar_Dtor(&menu->scrollBar, 2);
        ListCursor_Dtor(&menu->equipCursor, 2);
        ListCursor_Dtor(&menu->itemCursor, 2);
        Layout_Dtor(&menu->indicator, 2);
        __vec_delete(&menu->icons, 2, 0xA0, ItemMenuIcon_Dtor, 0, 0);
        __vec_delete(&menu->rows, 6, 0x140, ItemMenuRow_Dtor, 0, 0);
        Layout_Delete(&menu->layout, 2);
        Task_Dtor((Task *)menu, 0);
        if (flags & 1)
            Mem_Free(menu);
    }
}

void ItemMenu_LoadPack(ItemMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_itemmenu, 0, -1, 0, 0);
        ItemMenu_SetPhase(&menu->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            ItemMenu_SetState(&menu->state, ItemMenu_LoadAssets_method, false);
        break;
    }
}

void ItemMenu_LoadAssets(ItemMenu *menu)
{
    int step = menu->state.phase;
    switch (step) {
    case 0:
        g_ItemMenuText.data = 0;
        g_ItemMenuText.size = 0;
        if (!LayoutRes_Load(s_interface_item_item_all_00_dat, 0x406, (int)1) ||
            !ResTable_Add(s_interface_item_0000_mob, 0x406) || !TexBank_Load(s_interface_item_item_00_txb, 0x135, 0)) {
            ItemMenu_SetState(&menu->state, ItemMenu_Unload_method, 0);
        } else {
            ItemMenu_SetPhase(&menu->state, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(
                (Addr)s_interface_item_msg_bin, (FileRef *)&g_ItemMenuText.data, (Addr)&g_ItemMenuText.size)) {
            ItemMenu_SetState(&menu->state, ItemMenu_Unload_method, 0);
        } else {
            FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (Addr)g_ItemMenuText.data, g_ItemMenuText.size);
            ItemMenu_SetState(&menu->state, ItemMenu_UpdateOpen_method, 0);
        }
        break;
    }
}

void ItemMenu_UpdateClose(ItemMenu *itemMenu)
{
    switch (itemMenu->state.phase) {
    case 0:
        Layout_PlayMotion(&itemMenu->layout, 1, 1, 0);
        ItemMenu_SetPhase(&itemMenu->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&itemMenu->layout))
            ItemMenu_SetState(&itemMenu->state, ItemMenu_Unload_method, false);
        break;
    }
}

void ItemMenu_Unload(ItemMenu *menu)
{
    ScrollBar_Release(&menu->scrollBar);
    MenuIndicator_Release(&menu->indicator);
    Layout_Release(&menu->layout);
    FileRef_Free((FileRef *)&g_ItemMenuText);
    TexBank_Free(0x135);
    ResTable_Remove(0x406);
    LayoutRes_Unload(0x406);
    ItemMenu_SetState(&menu->state, ItemMenu_ReleasePack_method, 0);
}

void ItemMenu_ReleasePack(ItemMenu *menu)
{
    Pak_Release((Addr)(&s_pack_itemmenu_pak));
    ItemMenu_SetState(&menu->state, ItemMenu_Finish_method, 0);
}

void ItemMenu_Finish(ItemMenu *menu)
{
    menu->finished = 1;
}

int ItemMenu_CountItems(ItemMenu *itemMenu)
{
    return Item_CountOwnedInCategory(2);
}

int ItemMenu_CountEquips(ItemMenu *itemMenu)
{
    return Equip_CountOwned();
}

Addr ItemMenu_GetItemAt(Addr unused, int index, int *count)
{
    Addr result = (Addr)Item_GetOwnedInCategory(index, 2, count);
    return result;
}

Addr ItemMenu_GetEquipAt(Addr unused, int index, Addr count)
{
    Addr result = (Addr)Equip_GetOwnedAt(index, (int *)count);
    return result;
}

inline void MakeTransparent(Surface *self)
{
    int color = self->color;
    self->color = (((color >> 16) & 0xFF) << 16) | (((color >> 8) & 0xFF) << 8) | (color & 0xFF);
}

inline void InitAtPriority13(Surface *surface, int image)
{
    Surface_SetResource(surface, image);
    surface->enabled = 1;
    surface->priority = 13;
    MakeTransparent(surface);
}

inline void InitAtPriority14(Surface *surface, int image)
{
    Surface_SetResource(surface, image);
    surface->enabled = 1;
    surface->priority = 14;
    MakeTransparent(surface);
}

inline void SetPriority(Surface *surface, int priority)
{
    surface->priority = priority;
}

inline void SetImage(Surface *surface, int id)
{
    Surface_SetResource(surface, id);
    surface->enabled = 1;
}

inline void InitSurface(Surface *surface, int image, int priority)
{
    SetImage(surface, image);
    SetPriority(surface, priority);
    MakeTransparent(surface);
}

inline void InitAtPriority13Late(Surface *surface, int image)
{
    int priority = 13;
    Surface_SetResource(surface, image);
    surface->enabled = 1;
    surface->priority = priority;
    MakeTransparent(surface);
}

inline void AddFlags(Surface *surface, int flags)
{
    surface->flags |= flags;
}

inline int Count(ItemMenu *menu)
{
    return menu->tab == 0 ? ItemMenu_CountItems(menu) : ItemMenu_CountEquips(menu);
}

void ItemMenu_UpdateOpen(ItemMenu *menu)
{
    switch (menu->state.phase) {
    case 0: {
        ItemMenuParams *data = &menu->params;
        if (data->started == 1)
            ItemMenu_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        Layout_Setup(&menu->layout, 0x406, 0x406, 0x135, true, true);
        for (unsigned int i = 0; i < 7; i++)
            Layout_SetPartNamed(&menu->layout, g_ItemMenuParts[i].name, g_ItemMenuParts[i].id);
        for (unsigned int i = 0; i < 4; i++)
            Layout_ShowPartNamed(&menu->layout, g_ItemMenuOpenParts[i], false);
        Layout_PlayMotion(&menu->layout, 0, 0, 0);
        for (int i = 0; i < 6; i++) {
            InitSurface(&menu->rows[i].icon, 0x1350015, 13);
            AddFlags(&menu->rows[i].icon, g_SurfaceAdditive);
            InitAtPriority13(&menu->rows[i].icon2, 0x1340005);
            InitAtPriority13(&menu->rows[i].equippedMark, 0x1340004);
            InitAtPriority13Late(&menu->rows[i].surfaceF0, 0x1340044);
        }
        for (int i = 0; i < 2; i++) {
            InitAtPriority14(&menu->icons[i].surface0, 0x1340000);
            InitAtPriority14(&menu->icons[i].surface50, 0x134000E);
        }
        MenuIndicator_Init(&menu->indicator);
        Layout_SetPriority(&menu->indicator, 14);
        int n = Count(menu);
        float h = (float)n;
        ScrollBar_SetupEx(&menu->scrollBar, 126.0f, h * 21.0f, 0xFFBA8914, h, 0xFF293E00, 1, 14);
        ScrollBar_SetAdditive(&menu->scrollBar);
        ItemMenu_SetPhase(&menu->state, 2);
        break;
    }
    case 2:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            ItemMenu_SetState(&menu->state, ItemMenu_UpdateMain_method, false);
        break;
    }
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

void ItemMenu_UpdateMain(ItemMenu *menu)
{
    int count = Count(menu);
    ItemMenuParams params = menu->params;
    if (MenuInput_IsCrossPressed(true))
        ItemMenu_SetState(&menu->state, ItemMenu_UpdateClose_method, false);
    else if (MenuInput_IsLeftRightShoulderPressed(0)) {
        Se_Play(SE_SWITCH_TAB);
        menu->tab = menu->tab == 0;
        Layout_SetPartNamed(&menu->layout, g_ItemMenuItemTab00Part, menu->tab == 0 ? 0x1350008 : 0x1350009);
        Layout_SetPartNamed(&menu->layout, g_ItemMenuItemTtl02Part, menu->tab == 0 ? 0x135000C : 0x135000D);
        if (!menu->scrollBar.hasSaved) {
            ScrollBar_SaveState(&menu->scrollBar);
            int newCount = Count(menu);
            ScrollBar_SetupEx(
                &menu->scrollBar, 126.0f, (float)newCount * 21.0f, 0xFFBA8914, (float)newCount, 0xFF211803, 1, 14);
        } else
            ScrollBar_SwapState(&menu->scrollBar);
    } else if (MenuInput_IsSquarePressed(0)) {
        menu->helpTab = menu->helpTab == 0;
        Se_Play(0x1F);
    } else {
        int visible = Min(count, 6);
        if (count < 6) {
            int scroll = menu->tab == 0 ? params.itemScroll : params.equipScroll;
            int row2 = menu->tab == 0 ? params.itemRow : params.equipRow;
            MenuInput_ScrollList(&scroll, &row2, count, visible);
            if (menu->tab == 0) {
                params.itemScroll = scroll;
                params.itemRow = row2;
            } else {
                params.equipScroll = scroll;
                params.equipRow = row2;
            }
        } else if (menu->tab == 0) {
            bool wrapped = false;
            int moved = ListCursor_Update(&menu->itemCursor, count, visible, (unsigned char *)&wrapped);
            if (moved) {
                params.itemScroll = menu->itemCursor.index - menu->itemCursor.row;
                params.itemRow = menu->itemCursor.row;
                if (moved == 2) {
                    if (wrapped)
                        ScrollBar_ToTop(&menu->scrollBar);
                    else
                        ScrollBar_ScrollDown(&menu->scrollBar, true);
                } else if (moved == 1) {
                    if (wrapped)
                        ScrollBar_ToEnd(&menu->scrollBar);
                    else
                        ScrollBar_ScrollUp(&menu->scrollBar, true);
                }
            }
        } else {
            bool wrapped = false;
            int moved = ListCursor_Update(&menu->equipCursor, count, visible, (unsigned char *)&wrapped);
            if (moved) {
                params.equipScroll = menu->equipCursor.index - menu->equipCursor.row;
                params.equipRow = menu->equipCursor.row;
                if (moved == 2) {
                    if (wrapped)
                        ScrollBar_ToTop(&menu->scrollBar);
                    else
                        ScrollBar_ScrollDown(&menu->scrollBar, true);
                } else if (moved == 1) {
                    if (wrapped)
                        ScrollBar_ToEnd(&menu->scrollBar);
                    else
                        ScrollBar_ScrollUp(&menu->scrollBar, true);
                }
            }
        }
    }
    int row = menu->tab == 0 ? params.itemRow : params.equipRow;
    Pos2 pos(0.0f, (float)row * 21.0f);
    Layout_SetPartOffsetNamed(&menu->layout, g_ItemMenuShar32x32CsrPart, (const Vec2 *)&pos);
    ItemMenu_SetParam(&menu->state, &params);
}

void ItemMenu_StaticInit(void)
{
    g_ItemMenuText.data = 0;
    g_ItemMenuText.size = 0;
}

extern "C" {
StateOf<ItemMenuParams> *ItemMenuState_Ctor(StateOf<ItemMenuParams> *state)
{
    state->state.current = ItemMenu_NoState_method;
    state->state.previous = ItemMenu_NoState_method;
    state->state.phase = 0;
    state->params.itemScroll = 0;
    state->params.itemRow = 0;
    state->params.equipScroll = 0;
    state->params.equipRow = 0;
    state->params.f10 = -1;
    state->params.f14 = -1;
    state->params.started = 0;
    return state;
}
}

void ItemMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void ItemMenu_CallState(const void *state, void *menu)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)menu), state);
}

void ItemMenu_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void ItemMenu_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    ItemMenu_SetStateRef(state, &copy, force);
}

void ItemMenu_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

void ItemMenu_SetParam(void *state, const ItemMenuParams *itemMenuParams)
{
    if (*itemMenuParams != ((StateOf<ItemMenuParams> *)state)->params) {
        ItemMenuParams *params = &((StateOf<ItemMenuParams> *)state)->params;
        *params = *itemMenuParams;
    }
}

bool ItemMenu_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool ItemMenu_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return ItemMenu_StateRefEquals(state, &copy);
}

extern const ScreenStateFunc ItemMenu_LoadPack_method;
extern StateOf<ItemMenuParams> *ItemMenuState_Ctor(StateOf<ItemMenuParams> *s);

Addr ItemMenu_Ctor(ItemMenu *menu)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = &ItemMenu_vtable;
    Layout_Init(&menu->layout);
    __vec_new(menu->rows, 6, 0x140, ItemMenuRow_Ctor);
    __vec_new(menu->icons, 2, 0xa0, ItemMenuIcon_Ctor);
    Layout_Ctor(&menu->indicator);
    ListCursor_Ctor(&menu->itemCursor);
    ListCursor_Ctor(&menu->equipCursor);
    ScrollBar_Ctor(&menu->scrollBar);
    FileBuf_Ctor(&menu->text);
    ItemMenuState_Ctor((StateOf<ItemMenuParams> *)&menu->state);
    menu->tab = 0;
    menu->helpTab = 0;
    menu->finished = 0;
    Task_AddChild(g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    ItemMenu_SetState(&menu->state, ItemMenu_LoadPack_method, 0);
    return (Addr)menu;
}

inline void SetRes(Surface *surface, int r)
{
    Surface_SetResource(surface, r);
}

inline void SetAlpha(Surface *surface, const LayoutColor &c)
{
    int v = surface->color;
    surface->color =
        ((((int)c.word >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void SetCol(Surface *surface, int color)
{
    surface->color = color;
}

inline void Show(Surface *surface)
{
    surface->flags &= ~g_SurfaceHidden;
}

inline void Hide(Surface *surface)
{
    surface->flags |= g_SurfaceHidden;
}

inline int DrawListCount(ItemMenu *itemMenu)
{
    return itemMenu->tab == 0 ? ItemMenu_CountItems(itemMenu) : ItemMenu_CountEquips(itemMenu);
}

inline Pos2 Scale()
{
    Pos2 r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

static inline void HideRows(ItemMenu *itemMenu)
{
    for (int i = 0; i < 6; i++) {
        Hide(&itemMenu->rows[i].icon);
        Hide(&itemMenu->rows[i].icon2);
        Hide(&itemMenu->rows[i].equippedMark);
        Hide(&itemMenu->rows[i].surfaceF0);
    }
}

static inline int VisibleRowCount(ItemMenu *itemMenu)
{
    int count = DrawListCount(itemMenu);
    if (count > 6)
        count = 6;
    return count;
}

void ItemMenu_DrawList(ItemMenu *itemMenu)
{
    ItemMenuParams *params = &itemMenu->params;
    int rowCount = VisibleRowCount(itemMenu);
    for (int i = 0; i < 6; i++)
        Hide(&itemMenu->rows[i].equippedMark);
    Pos2 namePos(0.0f, 0.0f);
    Layout_ReadPartPos(&itemMenu->layout, g_ItemMenuFont00Part, namePos);
    namePos.x -= 8.0f;
    LayoutColor nameColor = Layout_GetPartColorNamed(&itemMenu->layout, g_ItemMenuFont00Part);
    Pos2 iconPos(0.0f, 0.0f);
    Layout_ReadPartPos(&itemMenu->layout, g_ItemMenuListSharCsr00Part, iconPos);
    LayoutColor iconColor = Layout_GetPartColorNamed(&itemMenu->layout, g_ItemMenuListSharCsr00Part);
    Pos2 markPos(0.0f, 0.0f);
    Layout_ReadPartPos(&itemMenu->layout, g_ItemMenuSharX00Part, markPos);
    LayoutColor markColor = Layout_GetPartColorNamed(&itemMenu->layout, g_ItemMenuSharX00Part);
    Pos2 countPos(0.0f, 0.0f);
    Layout_ReadPartPos(&itemMenu->layout, g_ItemMenuSharNo01Part, countPos);
    countPos.x += g_SmallDigitWidth;
    countPos.y -= 2.0f;
    LayoutColor countColor = Layout_GetPartColorNamed(&itemMenu->layout, g_ItemMenuSharNo01Part);
    Pos2 picturePos(0.0f, 0.0f);
    Layout_ReadPartPos(&itemMenu->layout, g_ItemMenuItemIcon00Part, picturePos);
    picturePos.x -= 2.0f;
    LayoutColor pictureColor = Layout_GetPartColorNamed(&itemMenu->layout, g_ItemMenuItemIcon00Part);
    HideRows(itemMenu);
    if (rowCount == 0)
        Layout_DrawText(
            &itemMenu->layout, (const Vec2 *)&namePos, &g_LayoutTextScale, "-NO DATA-", nameColor.word, 16, 3);
    else if (itemMenu->tab == 0) {
        for (int i = 0; i < rowCount; i++) {
            int count = 0;
            EquipEntry *item = (EquipEntry *)ItemMenu_GetItemAt((Addr)itemMenu, params->itemScroll + i, &count);
            if (!item)
                continue;
            int k0 = nameColor.word, k1 = markColor.word, k2 = countColor.word;
            if (i == params->itemRow) {
                k0 = (nameColor.a << 24) | 0x4C4C06;
                k1 = (markColor.a << 24) | 0x4C4C06;
                k2 = (countColor.a << 24) | 0x4C4C06;
            }
            Layout_DrawText(&itemMenu->layout, (const Vec2 *)&namePos, &g_LayoutTextScale, item->param.name, k0, 0, 3);
            namePos.y += 21.0f;
            *(Pos2 *)&itemMenu->rows[i].icon.pos = iconPos;
            SetAlpha(&itemMenu->rows[i].icon, iconColor);
            Show(&itemMenu->rows[i].icon);
            iconPos.y += 21.0f;
            *(Pos2 *)&itemMenu->rows[i].surfaceF0.pos = markPos;
            SetCol(&itemMenu->rows[i].surfaceF0, k1);
            Show(&itemMenu->rows[i].surfaceF0);
            markPos.y += 21.0f;
            SetRes(&itemMenu->rows[i].icon2, Item_GetIconImage(item->param.category, item->param.id));
            *(Pos2 *)&itemMenu->rows[i].icon2.pos = picturePos;
            SetAlpha(&itemMenu->rows[i].icon2, pictureColor);
            Show(&itemMenu->rows[i].icon2);
            picturePos.y += 21.0f;
            Pos2 size = Scale();
            Number_DrawEx((int *)g_ItemDigitImages, (Vec2A *)&size, (Vec2A *)&countPos, count, 1, 1, k2, 1, 15, 0, 0);
            countPos.y += 21.0f;
        }
    } else if (itemMenu->tab == 1) {
        for (int i = 0; i < rowCount; i++) {
            int count = 0;
            EquipEntry *item = (EquipEntry *)ItemMenu_GetEquipAt((Addr)itemMenu, params->equipScroll + i, (Addr)&count);
            if (!item)
                continue;
            int k0 = nameColor.word, k1 = markColor.word, k2 = countColor.word;
            if (i == params->equipRow) {
                k0 = (nameColor.a << 24) | 0x4C4C06;
                k1 = (markColor.a << 24) | 0x4C4C06;
                k2 = (countColor.a << 24) | 0x4C4C06;
            }
            Layout_DrawText(&itemMenu->layout, (const Vec2 *)&namePos, &g_LayoutTextScale, item->param.name, k0, 0, 3);
            namePos.y += 21.0f;
            *(Pos2 *)&itemMenu->rows[i].icon.pos = iconPos;
            SetAlpha(&itemMenu->rows[i].icon, iconColor);
            Show(&itemMenu->rows[i].icon);
            iconPos.y += 21.0f;
            *(Pos2 *)&itemMenu->rows[i].surfaceF0.pos = markPos;
            SetCol(&itemMenu->rows[i].surfaceF0, k1);
            Show(&itemMenu->rows[i].surfaceF0);
            markPos.y += 21.0f;
            SetRes(&itemMenu->rows[i].icon2, 0x1340005);
            *(Pos2 *)&itemMenu->rows[i].icon2.pos = picturePos;
            SetAlpha(&itemMenu->rows[i].icon2, pictureColor);
            Show(&itemMenu->rows[i].icon2);
            if (Equip_IsEquipped(item)) {
                Show(&itemMenu->rows[i].equippedMark);
                *(Pos2 *)&itemMenu->rows[i].equippedMark.pos = picturePos;
                SetAlpha(&itemMenu->rows[i].equippedMark, pictureColor);
                Show(&itemMenu->rows[i].equippedMark);
            }
            picturePos.y += 21.0f;
            Pos2 size = Scale();
            Number_DrawEx((int *)g_ItemDigitImages, (Vec2A *)&size, (Vec2A *)&countPos, count, 1, 1, k2, 1, 15, 0, 0);
            countPos.y += 21.0f;
        }
    }
}

inline void DrawDetailSetRes(Surface *self, int image)
{
    Surface_SetResource(self, image);
}

inline void DrawDetailShow(Surface *self)
{
    self->flags &= ~g_SurfaceHidden;
}

inline void DrawDetailHide(Surface *self)
{
    self->flags |= g_SurfaceHidden;
}

struct Eq {
    char p[0x64];
    char a[0x30], b[0x30], c[0x30];
};

struct It {
    char p[0x58];
    char a[0x30], b[0x30];
};

inline int HelpImageOf(int tab)
{
    int image = -1;
    if (tab == 0)
        image = 0x1340011;
    else if (tab == 1)
        image = 0x1340012;
    return image;
}

FORCE_INLINE void DrawDetailMpCost(ItemMenu *itemMenu, ItemMenuParams *params, Addr mp)
{
    if (mp < 0) {
        Layout_ShowPart(&itemMenu->layout, 0x1B, false);
        for (int i = 0; i < 2; i++)
            DrawDetailHide(&itemMenu->icons[i].surface0);
        if (itemMenu->tab == 0 && ItemMenu_CountItems(itemMenu) > 0) {
            DrawDetailSetRes(&itemMenu->icons[0].surface0, HelpImageOf(itemMenu->helpTab));
            itemMenu->icons[0].surface0.flags &= ~g_SurfaceHidden;
        }
    } else {
        for (int i = 0; i < 2; i++) {
            DrawDetailShow(&itemMenu->icons[i].surface0);
            if (itemMenu->tab == 0)
                DrawDetailSetRes(&itemMenu->icons[i].surface0, HelpImageOf(itemMenu->helpTab));
        }
        if (itemMenu->tab == 1) {
            int index = params->equipScroll + params->equipRow;
            int owned = 0;
            char *equip = (char *)ItemMenu_GetEquipAt((Addr)itemMenu, index, (Addr)&owned);
            int first = -1, second = -1;
            Equip_GetEffectIcons((EquipParam *)equip, itemMenu->helpTab, &first, &second);
            if (itemMenu->helpTab == 1) {
                Surface_SetResource(&itemMenu->icons[0].surface0, first);
                Surface_SetResource(&itemMenu->icons[1].surface0, second);
            } else {
                Surface_SetResource(&itemMenu->icons[0].surface0, second);
                Surface_SetResource(&itemMenu->icons[1].surface0, first);
            }
        }
        if (itemMenu->helpTab == 0 && itemMenu->icons[1].surface50.image >= 0) {
            Layout_ShowPart(&itemMenu->layout, 0x1B, true);
            Pos2 pos(0.0f, 0.0f);
            Layout_ReadPartPos(&itemMenu->layout, g_ItemMenuMpNoPart, pos);
            pos.x -= g_LayoutTextScale.x * 0.5f;
            pos.y += g_LayoutTextScale.y * 0.75f;
            LayoutColor partColor = Layout_GetPartColorNamed(&itemMenu->layout, g_ItemMenuMpNoPart);
            memset(g_ItemDetailMpText, 0, 0x40);
            sprintf(g_ItemDetailMpText, s_fmt_02d_2, mp);
            Layout_DrawText((Layout *)&itemMenu->layout, (const Vec2 *)&pos, &g_LayoutTextScale, g_ItemDetailMpText,
                partColor.word, 16, 3);
        } else
            Layout_ShowPart(&itemMenu->layout, 0x1B, false);
    }
}

void ItemMenu_DrawDetail(ItemMenu *itemMenu)
{
    ItemMenuParams *params = &itemMenu->params;
    Pos2 pos;
    Pos2 *posPtr = &pos;
    int scroll, y;
    scroll = itemMenu->tab == 0 ? params->itemScroll : params->equipScroll;
    y = itemMenu->tab == 0 ? params->itemRow : params->equipRow;
    int index = scroll + y;
    if (itemMenu->tab == 0) {
        for (int i = 0; i < 2; i++)
            Surface_SetResource(&itemMenu->icons[i].surface50, -1);
    } else {
        int count = 0;
        char *entry = (char *)ItemMenu_GetEquipAt((Addr)itemMenu, index, (Addr)&count);
        int icon1 = -1, icon2 = -1;
        Equip_GetSkillIcons((EquipParam *)entry, itemMenu->helpTab, (unsigned int *)&icon1, (unsigned int *)&icon2);
        Surface_SetResource(&itemMenu->icons[0].surface50, icon1);
        Surface_SetResource(&itemMenu->icons[1].surface50, icon2);
    }
    Addr mp = 0;
    pos.x = -8.0f;
    pos.y = 0.0f;
    if (itemMenu->tab == 0) {
        int count = 0;
        char *entry = (char *)ItemMenu_GetItemAt((Addr)itemMenu, index, &count);
        if (entry) {
            if (itemMenu->helpTab == 0)
                Layout_DrawTextNamed(&itemMenu->layout, g_ItemMenuFont01Part, &g_LayoutTextScale, ((Eq *)entry)->a,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
            else {
                const char *help1 = entry + 0x94;
                entry += 0xC4;
                Layout_DrawTextNamed(&itemMenu->layout, g_ItemMenuFont01Part, &g_LayoutTextScale, help1,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
                pos.y += 21.0f;
                Layout_DrawTextNamed(&itemMenu->layout, g_ItemMenuFont01Part, &g_LayoutTextScale, entry,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
            }
        }
        mp = -1;
    } else {
        int count = 0;
        char *entry = (char *)ItemMenu_GetEquipAt((Addr)itemMenu, index, (Addr)&count);
        if (entry) {
            if (itemMenu->helpTab == 0) {
                const char *text = (const char *)Command_FormatBoostMp((EquipParam *)entry);
                const char *effect = 0;
                Addr line1 = 0, line2 = 0;
                Equip_FormatEffectText(
                    (EquipParam *)entry, (char **)&effect, (const char **)&line1, (const char **)&line2);
                Layout_DrawTextNamed(&itemMenu->layout, g_ItemMenuFont01Part, &g_LayoutTextScale, text,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
                Layout_DrawTextNamed(&itemMenu->layout, g_ItemMenuFont02Part, &g_LayoutTextScale, effect,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
                pos.y = 21.0f;
                text = (const char *)Equip_GetSkillName((EquipParam *)entry);
                Equip_GetSkillTexts((EquipParam *)entry, &effect, &line1, &line2);
                Layout_DrawTextNamed(&itemMenu->layout, g_ItemMenuFont01Part, &g_LayoutTextScale, text,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
                Layout_DrawTextNamed(&itemMenu->layout, g_ItemMenuFont02Part, &g_LayoutTextScale, effect,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
            } else {
                const char *help2 = entry + 0x58, *help3 = entry + 0x88;
                Layout_DrawTextNamed(&itemMenu->layout, g_ItemMenuFont01Part, &g_LayoutTextScale, ((It *)entry)->a,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
                pos.y += 21.0f;
                Layout_DrawTextNamed(&itemMenu->layout, g_ItemMenuFont01Part, &g_LayoutTextScale, help3,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
            }
            if (itemMenu->helpTab == 0)
                mp = Equip_GetSkillData08((EquipParam *)entry);
        }
        if (ItemMenu_CountEquips(itemMenu) <= 0)
            mp = -1;
    }
    DrawDetailMpCost(itemMenu, params, mp);
    if (itemMenu->helpTab == 0)
        Layout_SetPartNamed(&itemMenu->layout, g_ItemMenuItemHelp00Part, 0x1350005);
    else if (itemMenu->helpTab == 1)
        Layout_SetPartNamed(&itemMenu->layout, g_ItemMenuItemHelp00Part, 0x1350006);
}

inline void SetAlpha(Surface *surface, int c)
{
    int color = surface->color;
    surface->color =
        (((c >> 24) & 0xFF) << 24) | (((color >> 16) & 0xFF) << 16) | (((color >> 8) & 0xFF) << 8) | (color & 0xFF);
}

inline Pos2W operator+(const Pos2W &a, const Pos2W &b)
{
    return Vfpu_Vec2Add(&a, &b);
}

inline void SetPartsAlpha(Layout *layout, LayoutColor color)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_SetPartAlpha(layout, i, color);
}

void ItemMenu_Update(ItemMenu *itemMenu)
{
    ItemMenu_CallState(&itemMenu->state, itemMenu);
    if (ItemMenu_IsState(&itemMenu->state, ItemMenu_UpdateOpen_method) ||
        ItemMenu_IsState(&itemMenu->state, ItemMenu_UpdateMain_method) ||
        ItemMenu_IsState(&itemMenu->state, ItemMenu_UpdateClose_method))
        Layout_Update(&itemMenu->layout);
    MenuIndicator_Update(&itemMenu->indicator);
    Pos2W out;
    Pos2W pos(0.0f, 0.0f);
    Layout_ReadPartPos(&itemMenu->layout, g_ItemMenuSharCsr00Part, pos);
    LayoutColor cursorColor = Layout_GetPartColorNamed(&itemMenu->layout, g_ItemMenuSharCsr00Part);
    ItemMenuParams params = itemMenu->params;
    int row = itemMenu->tab == 0 ? params.itemRow : params.equipRow;
    Pos2W rowOffset(-1.0f, (float)row * 21.0f);
    Pos2W moved = Vfpu_Vec2Add(&pos, &rowOffset);
    out = moved;
    *(Pos2W *)&itemMenu->indicator.pos = out;
    {
        Pos2W unused;
    }
    SetPartsAlpha(&itemMenu->indicator, cursorColor);
    Pos2W codePos(0.0f, 0.0f);
    Layout_ReadPartPos(&itemMenu->layout, g_ItemMenuCodeIcon01Part, codePos);
    LayoutColor codeColor = Layout_GetPartColorNamed(&itemMenu->layout, g_ItemMenuCodeIcon01Part);
    Pos2W colonPos(0.0f, 0.0f);
    Layout_ReadPartPos(&itemMenu->layout, g_ItemMenuSharColonPart, colonPos);
    LayoutColor colonColor = Layout_GetPartColorNamed(&itemMenu->layout, g_ItemMenuSharColonPart);
    for (int i = 0; i < 2; i++) {
        (itemMenu->icons[i].surface0.pos) = codePos;
        codePos.y += 21.0f;
        SetAlpha(&itemMenu->icons[i].surface0, codeColor.word);
        (itemMenu->icons[i].surface50.pos) = colonPos;
        colonPos.y += 21.0f;
        SetAlpha(&itemMenu->icons[i].surface50, colonColor.word);
    }
    LayoutColor barColor = Layout_GetPartColorNamed(&itemMenu->layout, g_ItemMenuShar32x3206Part);
    ScrollBar_SetAlphaFromColor(&itemMenu->scrollBar, barColor.word);
    Pos2W barPos(0.0f, 0.0f);
    Layout_ReadPartPos(&itemMenu->layout, g_ItemMenuShar32x3206Part, barPos);
    ScrollBar_SetPos(&itemMenu->scrollBar, &barPos);
    ScrollBar_Update(&itemMenu->scrollBar);
    if (itemMenu->finished == 1)
        ItemMenu_Close();
}
