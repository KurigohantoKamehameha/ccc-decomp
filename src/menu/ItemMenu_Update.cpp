#include "game/item_menu.h"
#include "game/vfpu_funcs.h"
#include "game/panel_surface.h"
#include "game/screen_state.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/state_prop.h"
#include "game/item_menu_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/selection_parts.h"
#include "game/menu_indicator_funcs.h"
#include "game/layout_funcs.h"

inline void SetAlpha(Surface *surface, int c)
{
    int v = surface->color;
    surface->color = (((c >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

extern "C" {
extern const ScreenStateFunc ItemMenu_UpdateOpen_method;
extern const ScreenStateFunc ItemMenu_UpdateMain_method;
extern const ScreenStateFunc ItemMenu_UpdateClose_method;
extern const char *g_ItemMenuSharCsr00Part, *g_ItemMenuCodeIcon01Part, *g_ItemMenuSharColonPart,
    *g_ItemMenuShar32x3206Part;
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
