#include "game/item_menu.h"
#include "game/day_result_globals.h"
#include "game/equip_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/item_funcs.h"
#include "game/item_menu_funcs.h"
#include "game/item_menu_globals.h"
#include "game/item_menu_icon_funcs.h"
#include "game/item_menu_row_funcs.h"
#include "game/item_menu_state_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/list_cursor_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/pak_funcs.h"
#include "game/part_id.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/scroll_bar_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/vec_copy.h"

extern "C" {
extern void __vec_delete(void *, int, int, void *, int, int);
extern const PartId D_089B757C[7];
extern const char *g_ItemMenuOpenParts[4];
bool MenuInput_IsCrossPressed(bool);
bool MenuInput_IsLeftRightShoulderPressed(int);
bool MenuInput_IsSquarePressed(int);
extern const char *g_ItemMenuShar32x32CsrPart;
extern const char *g_ItemMenuItemTab00Part;
extern const char *g_ItemMenuItemTtl02Part;
void MenuInput_ScrollList(int *, int *, int, int);
extern ScreenStateFunc D_089B74FC;
extern const ScreenStateFunc ItemMenu_UpdateOpen_method, ItemMenu_LoadAssets_method, ItemMenu_Unload_method,
    ItemMenu_ReleasePack_method, ItemMenu_Finish_method, ItemMenu_UpdateMain_method, ItemMenu_UpdateClose_method;
extern char s_pack_itemmenu[1], s_interface_item_msg_bin[1], s_interface_item_item_all_00_dat[1],
    s_interface_item_0000_mob[1], s_interface_item_item_00_txb[1], s_pack_itemmenu_pak[];
}

void ItemMenu_Close(void)
{
    if (g_ItemMenu) {
        g_ItemMenu->done = 1;
        g_ItemMenu = 0;
    }
}

struct P {
    int a[6];
    unsigned char on;
};

void ItemMenu_Start(void)
{
    struct ItemMenu *itemMenu = g_ItemMenu;
    if (itemMenu) {
        struct P p;
        p.a[0] = itemMenu->params.itemScroll;
        p.a[1] = itemMenu->params.itemRow;
        p.a[2] = itemMenu->params.equipScroll;
        p.a[3] = itemMenu->params.equipRow;
        p.a[4] = itemMenu->params.f10;
        p.a[5] = itemMenu->params.f14;
        p.on = 1;
        ItemMenu_SetParam(((char *)&itemMenu->state), (const ItemMenuParams *)&p);
    }
}

int ItemMenu_IsDone(void)
{
    return (*(unsigned int *)&g_ItemMenu) < 1;
}

int ItemMenu_IsReady(void)
{
    if ((*(int *)&g_ItemMenu) == 0) {
        return 0;
    }
    int result = ItemMenu_IsState((ScreenState *)((*(int *)&g_ItemMenu) + 2700), ItemMenu_UpdateOpen_method);
    return result;
}

struct L {
    char d[0x50];
};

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
            Surface_Draw((Surface *)((L *)&itemMenu->rows[j].icon));
            Surface_Draw((Surface *)((L *)&itemMenu->rows[j].surfaceF0));
            Surface_Draw((Surface *)((L *)&itemMenu->rows[j].icon2));
            Surface_Draw((Surface *)((L *)&itemMenu->rows[j].equippedMark));
        }
    }
    for (i = 0; i < 2; i++) {
        Surface_Draw((Surface *)((L *)&itemMenu->icons[i].surface0));
        Surface_Draw((Surface *)((L *)&itemMenu->icons[i].surface50));
    }
}

void ItemMenu_Dtor(ItemMenu *menu, int f)
{
    if (menu) {
        menu->vtable = (void *)ItemMenu_vtable;
        ItemMenuState_Dtor(((char *)&menu->state), 2);
        FileBuf_Dtor((int)((char *)&menu->text), 2);
        ScrollBar_Dtor(((char *)&menu->scrollBar), 2);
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
        if (!LayoutRes_Load(s_interface_item_item_all_00_dat, 0x406, (void *)1) ||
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

struct S {
    char pad[0x50];
    char m50[(0xB0) + 2444];
    char m100[0x10];
    int st;
};

void ItemMenu_UpdateClose(void *sArg)
{
    S *s = (S *)sArg;
    switch (s->st) {
    case 0:
        Layout_PlayMotion((Layout *)s->m50, 1, 1, 0);
        ItemMenu_SetPhase((ScreenState *)s->m100, 1);
        break;
    case 1:
        if (Layout_IsMotionStop((Layout *)s->m50))
            ItemMenu_SetState((ScreenState *)s->m100, ItemMenu_Unload_method, false);
        break;
    }
}

void ItemMenu_Unload(ItemMenu *menu)
{
    ScrollBar_Release(((char *)&menu->scrollBar));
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

struct UpdateOpenSurface {
    char p[0x20];
    int color;
    int layer, priority, image, f30, flags, enabled;
    char q[0x14];

    void Dark()
    {
        int c = color;
        color = (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF);
    }
};

struct Row {
    UpdateOpenSurface a, b, c, d;
};

struct Pair {
    UpdateOpenSurface a, b;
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

inline void I13(UpdateOpenSurface *surface, int id)
{
    Surface_SetResource((Surface *)surface, id);
    surface->enabled = 1;
    surface->priority = 13;
    surface->Dark();
}

inline void I14(UpdateOpenSurface *surface, int id)
{
    Surface_SetResource((Surface *)surface, id);
    surface->enabled = 1;
    surface->priority = 14;
    surface->Dark();
}

inline void Kd(UpdateOpenSurface *surface, int k)
{
    surface->priority = k;
}

inline void Rs(UpdateOpenSurface *surface, int id)
{
    Surface_SetResource((Surface *)surface, id);
    surface->enabled = 1;
}

inline void K2(UpdateOpenSurface *surface, int id, int k)
{
    Rs(surface, id);
    Kd(surface, k);
    surface->Dark();
}

inline void Kl(UpdateOpenSurface *surface, int id)
{
    int k = 13;
    Surface_SetResource((Surface *)surface, id);
    surface->enabled = 1;
    surface->priority = k;
    surface->Dark();
}

inline void Fl(UpdateOpenSurface *surface, int k)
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
            Layout_SetPartNamed((Layout *)menu->l50, D_089B757C[i].name, D_089B757C[i].id);
        for (unsigned int i = 0; i < 4; i++)
            Layout_ShowPartNamed((Layout *)menu->l50, g_ItemMenuOpenParts[i], false);
        Layout_PlayMotion((Layout *)menu->l50, 0, 0, 0);
        for (int i = 0; i < 6; i++) {
            K2(&menu->row[i].a, 0x1350015, 13);
            Fl(&menu->row[i].a, D_089BB8A8);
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
        ScrollBar_SetupEx((ScrollBar *)menu->scrollBar, 126.0f, h * 21.0f, 0xFFBA8914, 0xFF293E00, h, 1, 14);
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

struct Bar {
    char p[0x80];
    bool f80;
    char q[0x1B];
};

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
            ScrollBar_SaveState((ScrollBar *)((Bar *)&menu->scrollBar));
            int c = Count(menu);
            ScrollBar_SetupEx((ScrollBar *)((Bar *)&menu->scrollBar), 126.0f, (float)c * 21.0f, 0xFFBA8914, 0xFF211803,
                (float)c, 1, 14);
        } else
            ScrollBar_SwapState((ScrollBar *)((Bar *)&menu->scrollBar));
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
                        ScrollBar_ToTop((ScrollBar *)((Bar *)&menu->scrollBar));
                    else
                        ScrollBar_ScrollDown((ScrollBar *)((Bar *)&menu->scrollBar), true);
                } else if (r == 1) {
                    if (dir)
                        ScrollBar_ToEnd((ScrollBar *)((Bar *)&menu->scrollBar));
                    else
                        ScrollBar_ScrollUp((ScrollBar *)((Bar *)&menu->scrollBar), true);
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
                        ScrollBar_ToTop((ScrollBar *)((Bar *)&menu->scrollBar));
                    else
                        ScrollBar_ScrollDown((ScrollBar *)((Bar *)&menu->scrollBar), true);
                } else if (r == 1) {
                    if (dir)
                        ScrollBar_ToEnd((ScrollBar *)((Bar *)&menu->scrollBar));
                    else
                        ScrollBar_ScrollUp((ScrollBar *)((Bar *)&menu->scrollBar), true);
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
    *((int *)(((signed char *)(&g_ItemMenuText)) + 4)) = (*((int *)(((signed char *)(&g_ItemMenuText)) + 0)) = 0);
}

extern "C" {
StateOf<ItemMenuParams> *ItemMenuState_Ctor(StateOf<ItemMenuParams> *s)
{
    s->state.current = D_089B74FC;
    s->state.previous = D_089B74FC;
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
