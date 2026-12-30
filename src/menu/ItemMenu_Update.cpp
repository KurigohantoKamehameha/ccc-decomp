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

struct Data {
    int a, b, c, d, e, f;
    unsigned char g;

    Data(const Data &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g) {}
};

struct Pair {
    Surface a, b;
};

struct Ind {
    char p[0x24];
    int n;
    char q[0x18];
    Pos2W pos;

    void SetPos(Pos2W v) { pos = v; }

    void SetColor(LayoutColor c);
};

struct ItemMenu {
    char p[0x50];
    char l50[0x7E0];
    Pair pair[2];
    Ind ind;
    char pad[0x30];
    char scrollBar[0x9C];
    char state[0x14];
    Data d;
    int tab, helpTab;
    unsigned char finished;
};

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

inline void Ind::SetColor(LayoutColor c)
{
    for (int i = 0; i < n; i++)
        Layout_SetPartAlpha((Layout *)this, i, c);
}

void ItemMenu_Update(ItemMenu *itemMenu)
{
    ItemMenu_CallState(itemMenu->state, itemMenu);
    if (ItemMenu_IsState((ScreenState *)itemMenu->state, ItemMenu_UpdateOpen_method) ||
        ItemMenu_IsState((ScreenState *)itemMenu->state, ItemMenu_UpdateMain_method) ||
        ItemMenu_IsState((ScreenState *)itemMenu->state, ItemMenu_UpdateClose_method))
        Layout_Update((Layout *)itemMenu->l50);
    MenuIndicator_Update((Layout *)&itemMenu->ind);
    Pos2W out;
    Pos2W pos(0.0f, 0.0f);
    Layout_GetPartPos(
        (Layout *)itemMenu->l50, Layout_FindPart((Layout *)itemMenu->l50, g_ItemMenuSharCsr00Part), (Vec2 *)&pos);
    LayoutColor c = Layout_GetPartColorNamed((Layout *)itemMenu->l50, g_ItemMenuSharCsr00Part);
    Data t = itemMenu->d;
    int row = itemMenu->tab == 0 ? t.b : t.d;
    Pos2W off(-1.0f, (float)row * 21.0f);
    Pos2W at = Vfpu_Vec2Add(&pos, &off);
    out = at;
    itemMenu->ind.pos = out;
    {
        Pos2W z;
    }
    itemMenu->ind.SetColor(c);
    Pos2W p1(0.0f, 0.0f);
    Layout_GetPartPos(
        (Layout *)itemMenu->l50, Layout_FindPart((Layout *)itemMenu->l50, g_ItemMenuCodeIcon01Part), (Vec2 *)&p1);
    LayoutColor c1 = Layout_GetPartColorNamed((Layout *)itemMenu->l50, g_ItemMenuCodeIcon01Part);
    Pos2W p2(0.0f, 0.0f);
    Layout_GetPartPos(
        (Layout *)itemMenu->l50, Layout_FindPart((Layout *)itemMenu->l50, g_ItemMenuSharColonPart), (Vec2 *)&p2);
    LayoutColor c2 = Layout_GetPartColorNamed((Layout *)itemMenu->l50, g_ItemMenuSharColonPart);
    for (int i = 0; i < 2; i++) {
        (*(Pos2W *)&itemMenu->pair[i].a.pos) = p1;
        p1.y += 21.0f;
        SetAlpha(&itemMenu->pair[i].a, c1.word);
        (*(Pos2W *)&itemMenu->pair[i].b.pos) = p2;
        p2.y += 21.0f;
        SetAlpha(&itemMenu->pair[i].b, c2.word);
    }
    LayoutColor c3 = Layout_GetPartColorNamed((Layout *)itemMenu->l50, g_ItemMenuShar32x3206Part);
    ScrollBar_SetAlphaFromColor((ScrollBar *)itemMenu->scrollBar, c3.word);
    Pos2W p3(0.0f, 0.0f);
    Layout_GetPartPos(
        (Layout *)itemMenu->l50, Layout_FindPart((Layout *)itemMenu->l50, g_ItemMenuShar32x3206Part), (Vec2 *)&p3);
    ScrollBar_SetPos((ScrollBar *)itemMenu->scrollBar, &p3);
    ScrollBar_Update((ScrollBar *)itemMenu->scrollBar);
    if (itemMenu->finished == 1)
        ItemMenu_Close();
}
