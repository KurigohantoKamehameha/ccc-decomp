#include "game/screen_state.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/state_prop.h"
#include "game/item_menu_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/selection_parts.h"
#include "game/menu_indicator_funcs.h"
#include "game/layout_funcs.h"

struct Surface {
    Pos2 pos;
    char p[0x10];
    int col;
    int layer, priority, image, f30, flags, enabled;
    char q[0x14];

    void SetAlpha(int c)
    {
        int v = col;
        col = (((c >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
    }
};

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
    Pos2 pos;

    void SetPos(Pos2 v) { pos = v; }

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
Pos2 Vfpu_Vec2Add(const Pos2 &, const Pos2 &);
}

inline Pos2 operator+(const Pos2 &a, const Pos2 &b)
{
    return Vfpu_Vec2Add(a, b);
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
    Pos2 out;
    Pos2 pos(0.0f, 0.0f);
    Layout_GetPartPos(
        (Layout *)itemMenu->l50, Layout_FindPart(itemMenu->l50, (int)g_ItemMenuSharCsr00Part), (Vec2 *)&pos);
    LayoutColor c = Layout_GetPartColorNamed((Layout *)itemMenu->l50, g_ItemMenuSharCsr00Part);
    Data t = itemMenu->d;
    int row = itemMenu->tab == 0 ? t.b : t.d;
    Pos2 off(-1.0f, (float)row * 21.0f);
    Pos2 at = Vfpu_Vec2Add(pos, off);
    out = at;
    itemMenu->ind.pos = out;
    {
        Pos2 z;
    }
    itemMenu->ind.SetColor(c);
    Pos2 p1(0.0f, 0.0f);
    Layout_GetPartPos(
        (Layout *)itemMenu->l50, Layout_FindPart(itemMenu->l50, (int)g_ItemMenuCodeIcon01Part), (Vec2 *)&p1);
    LayoutColor c1 = Layout_GetPartColorNamed((Layout *)itemMenu->l50, g_ItemMenuCodeIcon01Part);
    Pos2 p2(0.0f, 0.0f);
    Layout_GetPartPos(
        (Layout *)itemMenu->l50, Layout_FindPart(itemMenu->l50, (int)g_ItemMenuSharColonPart), (Vec2 *)&p2);
    LayoutColor c2 = Layout_GetPartColorNamed((Layout *)itemMenu->l50, g_ItemMenuSharColonPart);
    for (int i = 0; i < 2; i++) {
        itemMenu->pair[i].a.pos = p1;
        p1.y += 21.0f;
        itemMenu->pair[i].a.SetAlpha(c1.word);
        itemMenu->pair[i].b.pos = p2;
        p2.y += 21.0f;
        itemMenu->pair[i].b.SetAlpha(c2.word);
    }
    LayoutColor c3 = Layout_GetPartColorNamed((Layout *)itemMenu->l50, g_ItemMenuShar32x3206Part);
    ScrollBar_SetAlphaFromColor((ScrollBar *)itemMenu->scrollBar, c3.word);
    Pos2 p3(0.0f, 0.0f);
    Layout_GetPartPos(
        (Layout *)itemMenu->l50, Layout_FindPart(itemMenu->l50, (int)g_ItemMenuShar32x3206Part), (Vec2 *)&p3);
    ScrollBar_SetPos((ScrollBar *)itemMenu->scrollBar, &p3);
    ScrollBar_Update((ScrollBar *)itemMenu->scrollBar);
    if (itemMenu->finished == 1)
        ItemMenu_Close();
}
