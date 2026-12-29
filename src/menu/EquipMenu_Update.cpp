#include "game/panel_surface.h"
#include "game/layout.h"
#include "game/item_param.h"
#include "game/vec_copy.h"
#include "game/popup_dialog_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/equip_funcs.h"
#include "game/equip_menu_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/equip_menu_globals.h"

union Color {
    struct {
        unsigned char r, g, b, a;
    };

    int v;
};

inline int Pack(int r, int g, int b, int a)
{
    return (a << 24) | (r << 16) | (g << 8) | b;
}

inline void SetAlpha(Surface *surface, const Color &c)
{
    int v = surface->color;
    surface->color = (((c.v >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void SetA(Surface *surface, int a)
{
    surface->color = Pack((surface->color >> 16) & 0xFF, (surface->color >> 8) & 0xFF, surface->color & 0xFF, a);
}

inline void SetIf(Surface *surface, int on, const Color &c)
{
    int v = surface->color;
    int r = ((v >> 16) & 0xFF) << 16, g = ((v >> 8) & 0xFF) << 8, b = v & 0xFF;
    if (on) {
        int a = ((c.v >> 24) & 0xFF) << 24;
        a |= r;
        a |= g;
        a |= b;
        surface->color = a;
    } else {
        int a = 0;
        a |= r;
        a |= g;
        a |= b;
        surface->color = a;
    }
}

inline void SetIf2(Surface *surface, bool on, const Color &c)
{
    int v = surface->color;
    int a = 0;
    if (on)
        a = (c.v >> 24) & 0xFF;
    surface->color = (a << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void SetB(Surface *surface, int c)
{
    int v = surface->color;
    int a = ((c >> 24) & 0xFF) << 24;
    a |= ((v >> 16) & 0xFF) << 16;
    a |= ((v >> 8) & 0xFF) << 8;
    a |= v & 0xFF;
    surface->color = a;
}

inline void SetC(Surface *surface, Color c)
{
    int v = surface->color;
    int a = ((c.v >> 24) & 0xFF) << 24;
    a |= ((v >> 16) & 0xFF) << 16;
    a |= ((v >> 8) & 0xFF) << 8;
    a |= v & 0xFF;
    surface->color = a;
}

inline void D1(Surface *surface, const Color &c)
{
    int a = (c.v >> 24) & 0xFF;
    int v = surface->color;
    surface->color = (a << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void D2(Surface *surface, Color c)
{
    int v = surface->color;
    surface->color = (((c.v >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void D3(Surface *surface, int c)
{
    int v = surface->color;
    surface->color = (((c >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void D4(Surface *surface, int a)
{
    int v = surface->color;
    int r = ((a & 0xFF) << 24);
    r |= ((v >> 16) & 0xFF) << 16;
    r |= ((v >> 8) & 0xFF) << 8;
    r |= v & 0xFF;
    surface->color = r;
}

inline void D5(Surface *surface, int a)
{
    surface->color = ((a & 0xFF) << 24) | (((surface->color >> 16) & 0xFF) << 16) |
                     (((surface->color >> 8) & 0xFF) << 8) | (surface->color & 0xFF);
}

inline void D6(Surface *surface, const Color &c)
{
    D4(surface, c.v >> 24);
}

inline void D7(Surface *surface, const Color &c)
{
    D5(surface, c.v >> 24);
}

inline void D8(Surface *surface, const Color &c)
{
    int v = surface->color;
    Color t = c;
    surface->color = (((t.v >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void SetAlphaI(Surface *surface, int a)
{
    int v = surface->color;
    surface->color = ((a & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

struct Cur {
    int scroll, row, startScroll, startRow, slot;
};

struct EquipMenuView {
    char p[0x50];
    char l50[0x60];
    Surface surf[25];
    char l880[0x6C];
    char state[0x14];
    Cur cur;
    char q[0x1C];
    char scrollBar[0x90];
    char dialog[0x140];
    bool finished;
};

extern "C" {
extern const char *g_EquipMenuShar32x3210Part, *g_EquipMenuShar32x3203Part, *g_EquipMenuEquipIcon01Part,
    *g_EquipMenuEquipIcon02Part, *g_EquipMenuCodeIcon00Part, *g_EquipMenuSharX00Part;
int Layout_SetPartOffsetNamed(void *, const char *, Pos2 *);
void Layout_Update(void *);
void Layout_GetPartPos(void *, int, Pos2 *);
Color Layout_GetPartColorNamed(void *, const char *);
}

extern "C" int Layout_FindPart(Layout *layout, const char *name);

void EquipMenu_Update(EquipMenuView *menu)
{
    EquipMenu_CallState(menu->state, menu);
    Cur *cur = &menu->cur;
    EquipEntry slots[5];
    if (!EquipMenu_IsSecondListSelected((EquipMenu *)menu)) {
        Pos2 p(0.0f, cur->slot * 23.0f);
        Layout_SetPartOffsetNamed(menu->l50, g_EquipMenuShar32x3210Part, &p);
        Layout_SetPartOffsetNamed(menu->l50, g_EquipMenuCsl01Part, &p);
    } else {
        Pos2 p(0.0f, (float)cur->row * 21.0f);
        Layout_SetPartOffsetNamed(menu->l50, g_EquipMenuShar32x3203Part, &p);
        Layout_SetPartOffsetNamed(menu->l50, g_EquipMenuSharCsr00Part, &p);
    }
    Layout_Update(menu->l50);
    MenuIndicator_Update((Layout *)menu->l880);
    PopupDialog_Update((SvtSelect *)menu->dialog);
    Equip_ListOwned(slots, 5, cur->scroll);
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(menu->l50, Layout_FindPart((Layout *)menu->l50, g_EquipMenuEquipIcon01Part), &p);
        (*(Pos2 *)&menu->surf[5].pos) = p;
        (*(Pos2 *)&menu->surf[7].pos) = p;
        Color c = Layout_GetPartColorNamed(menu->l50, g_EquipMenuEquipIcon01Part);
        SetAlpha(&menu->surf[5], c);
        SetIf(&menu->surf[7], Equip_GetSlot0(), c);
    }
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(menu->l50, Layout_FindPart((Layout *)menu->l50, g_EquipMenuEquipIcon02Part), &p);
        (*(Pos2 *)&menu->surf[6].pos) = p;
        (*(Pos2 *)&menu->surf[8].pos) = p;
        Color c = Layout_GetPartColorNamed(menu->l50, g_EquipMenuEquipIcon02Part);
        SetAlpha(&menu->surf[6], c);
        SetIf(&menu->surf[8], Equip_GetSlot1(), c);
    }
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(menu->l50, Layout_FindPart((Layout *)menu->l50, g_EquipMenuCodeIcon00Part), &p);
        (*(Pos2 *)&menu->surf[9].pos) = p;
        Color c = Layout_GetPartColorNamed(menu->l50, g_EquipMenuCodeIcon00Part);
        SetAlpha(&menu->surf[9], c);
        Pos2 q(p.x, p.y + 20.0f);
        (*(Pos2 *)&menu->surf[10].pos) = q;
        Color d = c;
        SetAlpha(&menu->surf[10], d);
    }
    {
        Color c = Layout_GetPartColorNamed(menu->l50, g_EquipMenuEqpColonPart);
        SetB(&menu->surf[23], c.v);
        D5(&menu->surf[24], c.v >> 24);
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(menu->l50, Layout_FindPart((Layout *)menu->l50, g_EquipMenuEqpColonPart), &p);
        (*(Pos2 *)&menu->surf[23].pos) = p;
        p.y += 23.0f;
        (*(Pos2 *)&menu->surf[24].pos) = p;
    }
    {
        Color c = Layout_GetPartColorNamed(menu->l50, g_EquipMenuSharX00Part);
        int i = 0;
        while (i <= 4) {
            SetAlpha(&menu->surf[i], c);
            i++;
        }
    }
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos(menu->l50, Layout_FindPart((Layout *)menu->l50, g_EquipMenuScrollbarPart), &p);
        ScrollBar_SetPos((ScrollBar *)menu->scrollBar, &p);
    }
    if (menu->finished == 1)
        EquipMenu_Close();
}
