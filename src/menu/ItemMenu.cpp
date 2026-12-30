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

extern "C" {
extern const PartId g_ItemMenuParts[7];
extern const char *g_ItemMenuOpenParts[4];
extern const char *g_ItemMenuShar32x32CsrPart;
extern const char *g_ItemMenuItemTab00Part;
extern const char *g_ItemMenuItemTtl02Part;
extern const char *g_ItemMenuFont00Part;
extern const char *g_ItemMenuListSharCsr00Part;
extern const char *g_ItemMenuSharX00Part;
extern const char *g_ItemMenuSharNo01Part;
extern const char *g_ItemMenuItemIcon00Part;
extern const char g_ItemDigitImages[1];
extern const char *g_ItemMenuFont01Part;
extern const char *g_ItemMenuFont02Part;
extern const char *g_ItemMenuMpNoPart;
extern const char *g_ItemMenuItemHelp00Part;
extern char g_ItemDetailMpText[0x40];
extern const char *g_ItemMenuSharCsr00Part;
extern const char *g_ItemMenuCodeIcon01Part;
extern const char *g_ItemMenuSharColonPart;
extern const char *g_ItemMenuShar32x3206Part;
extern ScreenStateFunc ItemMenu_NoState_method;
extern const ScreenStateFunc ItemMenu_UpdateOpen_method, ItemMenu_LoadAssets_method, ItemMenu_Unload_method,
    ItemMenu_ReleasePack_method, ItemMenu_Finish_method, ItemMenu_UpdateMain_method, ItemMenu_UpdateClose_method;
extern char s_pack_itemmenu[1], s_interface_item_msg_bin[1], s_interface_item_item_all_00_dat[1],
    s_interface_item_0000_mob[1], s_interface_item_item_00_txb[1], s_pack_itemmenu_pak[];
extern const char s_fmt_02d_2[1];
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
        struct ItemMenuParams p;
        p.itemScroll = itemMenu->params.itemScroll;
        p.itemRow = itemMenu->params.itemRow;
        p.equipScroll = itemMenu->params.equipScroll;
        p.equipRow = itemMenu->params.equipRow;
        p.f10 = itemMenu->params.f10;
        p.f14 = itemMenu->params.f14;
        p.started.v = 1;
        ItemMenu_SetParam(((char *)&itemMenu->state), (const ItemMenuParams *)&p);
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
    int i;
    ItemMenu_DrawDetail(itemMenu);
    Layout_Draw(&itemMenu->layout);
    MenuIndicator_Draw(&itemMenu->indicator);
    ScrollBar_Draw(&itemMenu->scrollBar);
    ItemMenu_DrawList(itemMenu);
    {
        int j;
        for (j = 0; j < 6; j++) {
            Surface_Draw((&itemMenu->rows[j].icon));
            Surface_Draw((&itemMenu->rows[j].surfaceF0));
            Surface_Draw((&itemMenu->rows[j].icon2));
            Surface_Draw((&itemMenu->rows[j].equippedMark));
        }
    }
    for (i = 0; i < 2; i++) {
        Surface_Draw((&itemMenu->icons[i].surface0));
        Surface_Draw((&itemMenu->icons[i].surface50));
    }
}

void ItemMenu_Dtor(ItemMenu *menu, int f)
{
    if (menu) {
        menu->vtable = (void *)ItemMenu_vtable;
        ItemMenuState_Dtor(((char *)&menu->state), 2);
        FileBuf_Dtor((int)((char *)&menu->text), 2);
        ScrollBar_Dtor(&menu->scrollBar, 2);
        ListCursor_Dtor(((char *)&menu->equipCursor), 2);
        ListCursor_Dtor(((char *)&menu->itemCursor), 2);
        Layout_Dtor(&menu->indicator, 2);
        __vec_delete(((char *)&menu->icons), 2, 0xA0, ItemMenuIcon_Dtor, 0, 0);
        __vec_delete(((char *)&menu->rows), 6, 0x140, ItemMenuRow_Dtor, 0, 0);
        Layout_Delete(&menu->layout, 2);
        Task_Dtor((Task *)menu, 0);
        if (f & 1)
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
        if (!FileRef_Load((int)s_interface_item_msg_bin, (FileRef *)&g_ItemMenuText.data, (int)&g_ItemMenuText.size)) {
            ItemMenu_SetState(&menu->state, ItemMenu_Unload_method, 0);
        } else {
            FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (int)g_ItemMenuText.data, g_ItemMenuText.size);
            ItemMenu_SetState(&menu->state, ItemMenu_UpdateOpen_method, 0);
        }
        break;
    }
}

void ItemMenu_UpdateClose(void *sArg)
{
    ItemMenu *itemMenu = (ItemMenu *)sArg;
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
    Layout_Release((Layout *)(void *)(((char *)&menu->layout)));
    FileRef_Free((FileRef *)(&g_ItemMenuText));
    TexBank_Free(0x135);
    ResTable_Remove(0x406);
    LayoutRes_Unload(0x406);
    ItemMenu_SetState(&menu->state, ItemMenu_ReleasePack_method, 0);
}

void ItemMenu_ReleasePack(ItemMenu *menu)
{
    Pak_Release((int)((&s_pack_itemmenu_pak)));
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

int ItemMenu_GetItemAt(int p0, int p1, int *arg2)
{
    int result = (int)Item_GetOwnedInCategory(p1, 2, arg2);
    return result;
}

int ItemMenu_GetEquipAt(int p0, int p1, int count)
{
    int result = (int)Equip_GetOwnedAt(p1, (int *)count);
    return result;
}

inline void Dark(Surface *self)
{
    int c = self->color;
    self->color = (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF);
}

struct Row {
    Surface a, b, c, d;
};

struct Pair {
    Surface a, b;
};

struct Data {
    int a, b, c, d, e, f;
    unsigned char g;
};

struct UpdateOpenView {
    char p[0x50];
    char l50[0x60];
    Row row[6];
    Pair pair[2];
    char indicator[0x80];
    char scrollBar[0x9C];
    char state[0x10];
    int phase;
    Data d;
    int tab;
};

inline void I13(Surface *surface, int id)
{
    Surface_SetResource(surface, id);
    surface->enabled = 1;
    surface->priority = 13;
    Dark(surface);
}

inline void I14(Surface *surface, int id)
{
    Surface_SetResource(surface, id);
    surface->enabled = 1;
    surface->priority = 14;
    Dark(surface);
}

inline void Kd(Surface *surface, int k)
{
    surface->priority = k;
}

inline void Rs(Surface *surface, int id)
{
    Surface_SetResource(surface, id);
    surface->enabled = 1;
}

inline void K2(Surface *surface, int id, int k)
{
    Rs(surface, id);
    Kd(surface, k);
    Dark(surface);
}

inline void Kl(Surface *surface, int id)
{
    int k = 13;
    Surface_SetResource(surface, id);
    surface->enabled = 1;
    surface->priority = k;
    Dark(surface);
}

inline void Fl(Surface *surface, int k)
{
    surface->flags |= k;
}

inline int Count(UpdateOpenView *menu)
{
    return menu->tab == 0 ? ItemMenu_CountItems((ItemMenu *)menu) : ItemMenu_CountEquips((ItemMenu *)menu);
}

void ItemMenu_UpdateOpen(void *sArg)
{
    UpdateOpenView *menu = (UpdateOpenView *)sArg;
    switch (menu->phase) {
    case 0: {
        Data *data = &menu->d;
        if (data->g == 1)
            ItemMenu_SetPhase((ScreenState *)menu->state, 1);
        break;
    }
    case 1: {
        Layout_Setup((Layout *)menu->l50, 0x406, 0x406, 0x135, true, true);
        for (unsigned int i = 0; i < 7; i++)
            Layout_SetPartNamed((Layout *)menu->l50, g_ItemMenuParts[i].name, g_ItemMenuParts[i].id);
        for (unsigned int i = 0; i < 4; i++)
            Layout_ShowPartNamed((Layout *)menu->l50, g_ItemMenuOpenParts[i], false);
        Layout_PlayMotion((Layout *)menu->l50, 0, 0, 0);
        for (int i = 0; i < 6; i++) {
            K2(&menu->row[i].a, 0x1350015, 13);
            Fl(&menu->row[i].a, g_SurfaceAdditive);
            I13(&menu->row[i].b, 0x1340005);
            I13(&menu->row[i].c, 0x1340004);
            Kl(&menu->row[i].d, 0x1340044);
        }
        for (int i = 0; i < 2; i++) {
            I14(&menu->pair[i].a, 0x1340000);
            I14(&menu->pair[i].b, 0x134000E);
        }
        MenuIndicator_Init((Layout *)menu->indicator);
        Layout_SetPriority((Layout *)menu->indicator, 14);
        int n = Count(menu);
        float h = (float)n;
        ScrollBar_SetupEx((ScrollBar *)menu->scrollBar, 126.0f, h * 21.0f, 0xFFBA8914, h, 0xFF293E00, 1, 14);
        ScrollBar_SetAdditive((ScrollBar *)menu->scrollBar);
        ItemMenu_SetPhase((ScreenState *)menu->state, 2);
        break;
    }
    case 2:
        if (Layout_IsMotionStop((Layout *)menu->l50) == 1)
            ItemMenu_SetState((ScreenState *)menu->state, ItemMenu_UpdateMain_method, false);
        break;
    }
}

inline int Count(ItemMenu *itemMenu)
{
    return itemMenu->tab == 0 ? ItemMenu_CountItems(itemMenu) : ItemMenu_CountEquips(itemMenu);
}

inline int Min(int a, int b)
{
    return a < b ? a : b;
}

void ItemMenu_UpdateMain(ItemMenu *menu)
{
    int n = Count(menu);
    ItemMenuParams t = menu->params;
    if (MenuInput_IsCrossPressed(true))
        ItemMenu_SetState(&menu->state, ItemMenu_UpdateClose_method, false);
    else if (MenuInput_IsLeftRightShoulderPressed(0)) {
        Se_Play(SE_SWITCH_TAB);
        menu->tab = menu->tab == 0;
        Layout_SetPartNamed(&menu->layout, g_ItemMenuItemTab00Part, menu->tab == 0 ? 0x1350008 : 0x1350009);
        Layout_SetPartNamed(&menu->layout, g_ItemMenuItemTtl02Part, menu->tab == 0 ? 0x135000C : 0x135000D);
        if (!menu->scrollBar.hasSaved) {
            ScrollBar_SaveState((&menu->scrollBar));
            int c = Count(menu);
            ScrollBar_SetupEx((&menu->scrollBar), 126.0f, (float)c * 21.0f, 0xFFBA8914, (float)c, 0xFF211803, 1, 14);
        } else
            ScrollBar_SwapState((&menu->scrollBar));
    } else if (MenuInput_IsSquarePressed(0)) {
        menu->helpTab = menu->helpTab == 0;
        Se_Play(0x1F);
    } else {
        int vis = Min(n, 6);
        if (n < 6) {
            int x = menu->tab == 0 ? t.itemScroll : t.equipScroll;
            int y = menu->tab == 0 ? t.itemRow : t.equipRow;
            MenuInput_ScrollList(&x, &y, n, vis);
            if (menu->tab == 0) {
                t.itemScroll = x;
                t.itemRow = y;
            } else {
                t.equipScroll = x;
                t.equipRow = y;
            }
        } else if (menu->tab == 0) {
            bool dir = false;
            int r = ListCursor_Update(&menu->itemCursor, n, vis, (unsigned char *)&dir);
            if (r) {
                t.itemScroll = menu->itemCursor.index - menu->itemCursor.row;
                t.itemRow = menu->itemCursor.row;
                if (r == 2) {
                    if (dir)
                        ScrollBar_ToTop((&menu->scrollBar));
                    else
                        ScrollBar_ScrollDown((&menu->scrollBar), true);
                } else if (r == 1) {
                    if (dir)
                        ScrollBar_ToEnd((&menu->scrollBar));
                    else
                        ScrollBar_ScrollUp((&menu->scrollBar), true);
                }
            }
        } else {
            bool dir = false;
            int r = ListCursor_Update(&menu->equipCursor, n, vis, (unsigned char *)&dir);
            if (r) {
                t.equipScroll = menu->equipCursor.index - menu->equipCursor.row;
                t.equipRow = menu->equipCursor.row;
                if (r == 2) {
                    if (dir)
                        ScrollBar_ToTop((&menu->scrollBar));
                    else
                        ScrollBar_ScrollDown((&menu->scrollBar), true);
                } else if (r == 1) {
                    if (dir)
                        ScrollBar_ToEnd((&menu->scrollBar));
                    else
                        ScrollBar_ScrollUp((&menu->scrollBar), true);
                }
            }
        }
    }
    int row = menu->tab == 0 ? t.itemRow : t.equipRow;
    Pos2 pos(0.0f, (float)row * 21.0f);
    Layout_SetPartOffsetNamed(&menu->layout, g_ItemMenuShar32x32CsrPart, (const Vec2 *)&pos);
    ItemMenu_SetParam(((char *)&menu->state), &t);
}

void ItemMenu_StaticInit(void)
{
    g_ItemMenuText.data = 0;
    g_ItemMenuText.size = 0;
}

extern "C" {
StateOf<ItemMenuParams> *ItemMenuState_Ctor(StateOf<ItemMenuParams> *s)
{
    s->state.current = ItemMenu_NoState_method;
    s->state.previous = ItemMenu_NoState_method;
    s->state.phase = 0;
    s->params.itemScroll = 0;
    s->params.itemRow = 0;
    s->params.equipScroll = 0;
    s->params.equipRow = 0;
    s->params.f10 = -1;
    s->params.f14 = -1;
    s->params.started = 0;
    return s;
}
}

void ItemMenuState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void ItemMenu_CallState(const void *f, void *o)
{
    if (*((const Fn *)f))
        (((O *)o)->**((const Fn *)f))();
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

int ItemMenu_Ctor(ItemMenu *menu)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = &ItemMenu_vtable;
    Layout_Init((Layout *)((char *)&menu->layout));
    __vec_new((char *)menu->rows, 6, 0x140, ItemMenuRow_Ctor);
    __vec_new((char *)menu->icons, 2, 0xa0, ItemMenuIcon_Ctor);
    Layout_Ctor((Layout *)((char *)&menu->indicator));
    ListCursor_Ctor((char *)&menu->itemCursor);
    ListCursor_Ctor((char *)&menu->equipCursor);
    ScrollBar_Ctor(&menu->scrollBar);
    FileBuf_Ctor(&menu->text);
    ItemMenuState_Ctor((StateOf<ItemMenuParams> *)&menu->state);
    menu->tab = 0;
    menu->helpTab = 0;
    menu->finished = 0;
    Task_AddChild(g_RootTask, (Task *)menu);
    Task_SetPriority((Task *)menu, 7);
    ItemMenu_SetState(&menu->state, ItemMenu_LoadPack_method, 0);
    return (int)menu;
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

inline void SetCol(Surface *surface, int c)
{
    surface->color = c;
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
    return itemMenu->tab == 0 ? ItemMenu_CountItems((ItemMenu *)itemMenu) : ItemMenu_CountEquips((ItemMenu *)itemMenu);
}

inline Pos2 Scale()
{
    Pos2 r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void ItemMenu_DrawList(ItemMenu *itemMenu)
{
    ItemMenuParams *data = &(*(ItemMenuParams *)&((ItemMenu *)itemMenu)->params);
    int n = DrawListCount((ItemMenu *)itemMenu);
    if (n > 6)
        n = 6;
    for (int i = 0; i < 6; i++)
        Hide(&((ItemMenu *)itemMenu)->rows[i].equippedMark);
    Pos2 p0(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&((ItemMenu *)itemMenu)->layout),
        Layout_FindPart((Layout *)(((char *)&((ItemMenu *)itemMenu)->layout)), g_ItemMenuFont00Part), (Vec2 *)&p0);
    p0.x -= 8.0f;
    LayoutColor c0 =
        Layout_GetPartColorNamed((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), g_ItemMenuFont00Part);
    Pos2 p1(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&((ItemMenu *)itemMenu)->layout),
        Layout_FindPart((Layout *)(((char *)&((ItemMenu *)itemMenu)->layout)), g_ItemMenuListSharCsr00Part),
        (Vec2 *)&p1);
    LayoutColor c1 =
        Layout_GetPartColorNamed((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), g_ItemMenuListSharCsr00Part);
    Pos2 p2(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&((ItemMenu *)itemMenu)->layout),
        Layout_FindPart((Layout *)(((char *)&((ItemMenu *)itemMenu)->layout)), g_ItemMenuSharX00Part), (Vec2 *)&p2);
    LayoutColor c2 =
        Layout_GetPartColorNamed((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), g_ItemMenuSharX00Part);
    Pos2 p3(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&((ItemMenu *)itemMenu)->layout),
        Layout_FindPart((Layout *)(((char *)&((ItemMenu *)itemMenu)->layout)), g_ItemMenuSharNo01Part), (Vec2 *)&p3);
    p3.x += g_SmallDigitWidth;
    p3.y -= 2.0f;
    LayoutColor c3 =
        Layout_GetPartColorNamed((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), g_ItemMenuSharNo01Part);
    Pos2 p4(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)((char *)&((ItemMenu *)itemMenu)->layout),
        Layout_FindPart((Layout *)(((char *)&((ItemMenu *)itemMenu)->layout)), g_ItemMenuItemIcon00Part), (Vec2 *)&p4);
    p4.x -= 2.0f;
    LayoutColor c4 =
        Layout_GetPartColorNamed((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), g_ItemMenuItemIcon00Part);
    for (int i = 0; i < 6; i++) {
        Hide(&((ItemMenu *)itemMenu)->rows[i].icon);
        Hide(&((ItemMenu *)itemMenu)->rows[i].icon2);
        Hide(&((ItemMenu *)itemMenu)->rows[i].equippedMark);
        Hide(&((ItemMenu *)itemMenu)->rows[i].surfaceF0);
    }
    if (n == 0)
        Layout_DrawText((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), (const Vec2 *)&p0, &g_LayoutTextScale,
            "-NO DATA-", c0.word, 16, 3);
    else if (((ItemMenu *)itemMenu)->tab == 0) {
        for (int i = 0; i < n; i++) {
            int e = 0;
            EquipEntry *item = (EquipEntry *)ItemMenu_GetItemAt((int)((ItemMenu *)itemMenu), data->itemScroll + i, &e);
            if (!item)
                continue;
            int k0 = c0.word, k1 = c2.word, k2 = c3.word;
            if (i == data->itemRow) {
                k0 = (c0.a << 24) | 0x4C4C06;
                k1 = (c2.a << 24) | 0x4C4C06;
                k2 = (c3.a << 24) | 0x4C4C06;
            }
            Layout_DrawText((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), (const Vec2 *)&p0, &g_LayoutTextScale,
                item->param.name, k0, 0, 3);
            p0.y += 21.0f;
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].icon.pos) = p1;
            SetAlpha(&((ItemMenu *)itemMenu)->rows[i].icon, c1);
            Show(&((ItemMenu *)itemMenu)->rows[i].icon);
            p1.y += 21.0f;
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].surfaceF0.pos) = p2;
            SetCol(&((ItemMenu *)itemMenu)->rows[i].surfaceF0, k1);
            Show(&((ItemMenu *)itemMenu)->rows[i].surfaceF0);
            p2.y += 21.0f;
            SetRes(&((ItemMenu *)itemMenu)->rows[i].icon2, Item_GetIconImage(item->param.category, item->param.id));
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].icon2.pos) = p4;
            SetAlpha(&((ItemMenu *)itemMenu)->rows[i].icon2, c4);
            Show(&((ItemMenu *)itemMenu)->rows[i].icon2);
            p4.y += 21.0f;
            Pos2 sc = Scale();
            Number_DrawEx((int *)g_ItemDigitImages, (Vec2A *)&sc, (Vec2A *)&p3, e, 1, 1, k2, 1, 15, 0, 0);
            p3.y += 21.0f;
        }
    } else if (((ItemMenu *)itemMenu)->tab == 1) {
        for (int i = 0; i < n; i++) {
            int e = 0;
            EquipEntry *item =
                (EquipEntry *)ItemMenu_GetEquipAt((int)((ItemMenu *)itemMenu), data->equipScroll + i, (int)&e);
            if (!item)
                continue;
            int k0 = c0.word, k1 = c2.word, k2 = c3.word;
            if (i == data->equipRow) {
                k0 = (c0.a << 24) | 0x4C4C06;
                k1 = (c2.a << 24) | 0x4C4C06;
                k2 = (c3.a << 24) | 0x4C4C06;
            }
            Layout_DrawText((Layout *)((char *)&((ItemMenu *)itemMenu)->layout), (const Vec2 *)&p0, &g_LayoutTextScale,
                item->param.name, k0, 0, 3);
            p0.y += 21.0f;
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].icon.pos) = p1;
            SetAlpha(&((ItemMenu *)itemMenu)->rows[i].icon, c1);
            Show(&((ItemMenu *)itemMenu)->rows[i].icon);
            p1.y += 21.0f;
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].surfaceF0.pos) = p2;
            SetCol(&((ItemMenu *)itemMenu)->rows[i].surfaceF0, k1);
            Show(&((ItemMenu *)itemMenu)->rows[i].surfaceF0);
            p2.y += 21.0f;
            SetRes(&((ItemMenu *)itemMenu)->rows[i].icon2, 0x1340005);
            (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].icon2.pos) = p4;
            SetAlpha(&((ItemMenu *)itemMenu)->rows[i].icon2, c4);
            Show(&((ItemMenu *)itemMenu)->rows[i].icon2);
            if (Equip_IsEquipped((EquipEntry *)item)) {
                Show(&((ItemMenu *)itemMenu)->rows[i].equippedMark);
                (*(Pos2 *)&((ItemMenu *)itemMenu)->rows[i].equippedMark.pos) = p4;
                SetAlpha(&((ItemMenu *)itemMenu)->rows[i].equippedMark, c4);
                Show(&((ItemMenu *)itemMenu)->rows[i].equippedMark);
            }
            p4.y += 21.0f;
            Pos2 sc = Scale();
            Number_DrawEx((int *)g_ItemDigitImages, (Vec2A *)&sc, (Vec2A *)&p3, e, 1, 1, k2, 1, 15, 0, 0);
            p3.y += 21.0f;
        }
    }
}

inline void DrawDetailSetRes(Surface *self, int r)
{
    Surface_SetResource(self, r);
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

inline int Res(int m)
{
    int r = -1;
    if (m == 0)
        r = 0x1340011;
    else if (m == 1)
        r = 0x1340012;
    return r;
}

void ItemMenu_DrawDetail(ItemMenu *itemMenu)
{
    ItemMenuParams *data = (ItemMenuParams *)&itemMenu->params;
    Pos2 pos;
    Pos2 *pp = &pos;
    int x, y;
    x = itemMenu->tab == 0 ? data->itemScroll : data->equipScroll;
    y = itemMenu->tab == 0 ? data->itemRow : data->equipRow;
    int idx = x + y;
    if (itemMenu->tab == 0) {
        for (int i = 0; i < 2; i++)
            Surface_SetResource(&itemMenu->icons[i].surface50, -1);
    } else {
        int e = 0;
        char *h = (char *)ItemMenu_GetEquipAt((int)itemMenu, idx, (int)&e);
        int a = -1, b = -1;
        Equip_GetSkillIcons((EquipParam *)h, itemMenu->helpTab, (unsigned int *)&a, (unsigned int *)&b);
        Surface_SetResource(&itemMenu->icons[0].surface50, a);
        Surface_SetResource(&itemMenu->icons[1].surface50, b);
    }
    int mp = 0;
    pos.x = -8.0f;
    pos.y = 0.0f;
    if (itemMenu->tab == 0) {
        int e = 0;
        char *h = (char *)ItemMenu_GetItemAt((int)itemMenu, idx, &e);
        if (h) {
            if (itemMenu->helpTab == 0)
                Layout_DrawTextNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale,
                    ((Eq *)h)->a, (const Vec2 *)&pos, 16, 3, -1, 0);
            else {
                const char *t1 = h + 0x94;
                h += 0xC4;
                Layout_DrawTextNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale,
                    t1, (const Vec2 *)&pos, 16, 3, -1, 0);
                pos.y += 21.0f;
                Layout_DrawTextNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale, h,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
            }
        }
        mp = -1;
    } else {
        int e = 0;
        char *h = (char *)ItemMenu_GetEquipAt((int)itemMenu, idx, (int)&e);
        if (h) {
            if (itemMenu->helpTab == 0) {
                const char *t = (const char *)Command_FormatBoostMp((EquipParam *)h);
                const char *u = 0;
                int v = 0, w = 0;
                Equip_FormatEffectText((EquipParam *)h, (char **)&u, (const char **)&v, (const char **)&w);
                Layout_DrawTextNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale, t,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
                Layout_DrawTextNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuFont02Part, &g_LayoutTextScale, u,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
                pos.y = 21.0f;
                t = (const char *)Equip_GetSkillName((EquipParam *)h);
                Equip_GetSkillTexts((EquipParam *)h, &u, &v, &w);
                Layout_DrawTextNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale, t,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
                Layout_DrawTextNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuFont02Part, &g_LayoutTextScale, u,
                    (const Vec2 *)&pos, 16, 3, -1, 0);
            } else {
                const char *t2 = h + 0x58, *t3 = h + 0x88;
                Layout_DrawTextNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale,
                    ((It *)h)->a, (const Vec2 *)&pos, 16, 3, -1, 0);
                pos.y += 21.0f;
                Layout_DrawTextNamed((Layout *)((char *)&itemMenu->layout), g_ItemMenuFont01Part, &g_LayoutTextScale,
                    t3, (const Vec2 *)&pos, 16, 3, -1, 0);
            }
            if (itemMenu->helpTab == 0)
                mp = Equip_GetSkillData08((EquipParam *)h);
        }
        if (ItemMenu_CountEquips(itemMenu) <= 0)
            mp = -1;
    }
    if (mp < 0) {
        Layout_ShowPart((Layout *)&itemMenu->layout, 0x1B, false);
        for (int i = 0; i < 2; i++)
            DrawDetailHide(&itemMenu->icons[i].surface0);
        if (itemMenu->tab == 0 && ItemMenu_CountItems(itemMenu) > 0) {
            DrawDetailSetRes(&itemMenu->icons[0].surface0, Res(itemMenu->helpTab));
            itemMenu->icons[0].surface0.flags &= ~g_SurfaceHidden;
        }
    } else {
        for (int i = 0; i < 2; i++) {
            DrawDetailShow(&itemMenu->icons[i].surface0);
            if (itemMenu->tab == 0)
                DrawDetailSetRes(&itemMenu->icons[i].surface0, Res(itemMenu->helpTab));
        }
        if (itemMenu->tab == 1) {
            int j = data->equipScroll + data->equipRow;
            int e = 0;
            char *h = (char *)ItemMenu_GetEquipAt((int)itemMenu, j, (int)&e);
            int a = -1, b = -1;
            Equip_GetEffectIcons((EquipParam *)h, itemMenu->helpTab, &a, &b);
            if (itemMenu->helpTab == 1) {
                Surface_SetResource(&itemMenu->icons[0].surface0, a);
                Surface_SetResource(&itemMenu->icons[1].surface0, b);
            } else {
                Surface_SetResource(&itemMenu->icons[0].surface0, b);
                Surface_SetResource(&itemMenu->icons[1].surface0, a);
            }
        }
        if (itemMenu->helpTab == 0 && itemMenu->icons[1].surface50.image >= 0) {
            Layout_ShowPart((Layout *)&itemMenu->layout, 0x1B, true);
            Pos2 p(0.0f, 0.0f);
            Layout_GetPartPos((Layout *)&itemMenu->layout,
                Layout_FindPart((Layout *)&itemMenu->layout, g_ItemMenuMpNoPart), (Vec2 *)&p);
            p.x -= g_LayoutTextScale.x * 0.5f;
            p.y += g_LayoutTextScale.y * 0.75f;
            LayoutColor c = Layout_GetPartColorNamed((Layout *)&itemMenu->layout, g_ItemMenuMpNoPart);
            memset(g_ItemDetailMpText, 0, 0x40);
            sprintf(g_ItemDetailMpText, s_fmt_02d_2, mp);
            Layout_DrawText(
                (Layout *)&itemMenu->layout, (const Vec2 *)&p, &g_LayoutTextScale, g_ItemDetailMpText, c.word, 16, 3);
        } else
            Layout_ShowPart((Layout *)&itemMenu->layout, 0x1B, false);
    }
    if (itemMenu->helpTab == 0)
        Layout_SetPartNamed((Layout *)&itemMenu->layout, g_ItemMenuItemHelp00Part, 0x1350005);
    else if (itemMenu->helpTab == 1)
        Layout_SetPartNamed((Layout *)&itemMenu->layout, g_ItemMenuItemHelp00Part, 0x1350006);
}

inline void SetAlpha(Surface *surface, int c)
{
    int v = surface->color;
    surface->color = (((c >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline Pos2W operator+(const Pos2W &a, const Pos2W &b)
{
    return Vfpu_Vec2Add(&a, &b);
}

inline void SetPartsAlpha(Layout *layout, LayoutColor c)
{
    for (int i = 0; i < layout->partCount; i++)
        Layout_SetPartAlpha(layout, i, c);
}

void ItemMenu_Update(ItemMenu *itemMenu)
{
    ItemMenu_CallState(&itemMenu->state, itemMenu);
    if (ItemMenu_IsState((ScreenState *)&itemMenu->state, ItemMenu_UpdateOpen_method) ||
        ItemMenu_IsState((ScreenState *)&itemMenu->state, ItemMenu_UpdateMain_method) ||
        ItemMenu_IsState((ScreenState *)&itemMenu->state, ItemMenu_UpdateClose_method))
        Layout_Update((Layout *)&itemMenu->layout);
    MenuIndicator_Update((Layout *)&itemMenu->indicator);
    Pos2W out;
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)&itemMenu->layout,
        Layout_FindPart((Layout *)&itemMenu->layout, g_ItemMenuSharCsr00Part), (Vec2 *)&pos);
    LayoutColor c = Layout_GetPartColorNamed((Layout *)&itemMenu->layout, g_ItemMenuSharCsr00Part);
    ItemMenuParams t = itemMenu->params;
    int row = itemMenu->tab == 0 ? t.itemRow : t.equipRow;
    Pos2W off(-1.0f, (float)row * 21.0f);
    Pos2W at = Vfpu_Vec2Add(&pos, &off);
    out = at;
    *(Pos2W *)&itemMenu->indicator.pos = out;
    {
        Pos2W z;
    }
    SetPartsAlpha(&itemMenu->indicator, c);
    Pos2W p1(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)&itemMenu->layout,
        Layout_FindPart((Layout *)&itemMenu->layout, g_ItemMenuCodeIcon01Part), (Vec2 *)&p1);
    LayoutColor c1 = Layout_GetPartColorNamed((Layout *)&itemMenu->layout, g_ItemMenuCodeIcon01Part);
    Pos2W p2(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)&itemMenu->layout,
        Layout_FindPart((Layout *)&itemMenu->layout, g_ItemMenuSharColonPart), (Vec2 *)&p2);
    LayoutColor c2 = Layout_GetPartColorNamed((Layout *)&itemMenu->layout, g_ItemMenuSharColonPart);
    for (int i = 0; i < 2; i++) {
        (*(Pos2W *)&itemMenu->icons[i].surface0.pos) = p1;
        p1.y += 21.0f;
        SetAlpha(&itemMenu->icons[i].surface0, c1.word);
        (*(Pos2W *)&itemMenu->icons[i].surface50.pos) = p2;
        p2.y += 21.0f;
        SetAlpha(&itemMenu->icons[i].surface50, c2.word);
    }
    LayoutColor c3 = Layout_GetPartColorNamed((Layout *)&itemMenu->layout, g_ItemMenuShar32x3206Part);
    ScrollBar_SetAlphaFromColor((ScrollBar *)&itemMenu->scrollBar, c3.word);
    Pos2W p3(0.0f, 0.0f);
    Layout_GetPartPos((Layout *)&itemMenu->layout,
        Layout_FindPart((Layout *)&itemMenu->layout, g_ItemMenuShar32x3206Part), (Vec2 *)&p3);
    ScrollBar_SetPos((ScrollBar *)&itemMenu->scrollBar, &p3);
    ScrollBar_Update((ScrollBar *)&itemMenu->scrollBar);
    if (itemMenu->finished == 1)
        ItemMenu_Close();
}
