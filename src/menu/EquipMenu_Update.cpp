#include "game/layout_funcs.h"
#include "game/mob.h"
#include "game/equip_menu.h"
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

inline int Pack(int r, int g, int b, int a)
{
    return (a << 24) | (r << 16) | (g << 8) | b;
}

inline void SetAlpha(Surface *surface, const LayoutColor &c)
{
    int v = surface->color;
    surface->color =
        ((((int)c.word >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void SetA(Surface *surface, int a)
{
    surface->color = Pack((surface->color >> 16) & 0xFF, (surface->color >> 8) & 0xFF, surface->color & 0xFF, a);
}

inline void SetIf(Surface *surface, int on, const LayoutColor &c)
{
    int v = surface->color;
    int r = ((v >> 16) & 0xFF) << 16, g = ((v >> 8) & 0xFF) << 8, b = v & 0xFF;
    if (on) {
        int a = (((int)c.word >> 24) & 0xFF) << 24;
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

inline void SetIf2(Surface *surface, bool on, const LayoutColor &c)
{
    int v = surface->color;
    int a = 0;
    if (on)
        a = ((int)c.word >> 24) & 0xFF;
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

inline void SetC(Surface *surface, LayoutColor c)
{
    int v = surface->color;
    int a = (((int)c.word >> 24) & 0xFF) << 24;
    a |= ((v >> 16) & 0xFF) << 16;
    a |= ((v >> 8) & 0xFF) << 8;
    a |= v & 0xFF;
    surface->color = a;
}

inline void D1(Surface *surface, const LayoutColor &c)
{
    int a = ((int)c.word >> 24) & 0xFF;
    int v = surface->color;
    surface->color = (a << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void D2(Surface *surface, LayoutColor c)
{
    int v = surface->color;
    surface->color =
        ((((int)c.word >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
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

inline void D6(Surface *surface, const LayoutColor &c)
{
    D4(surface, (int)c.word >> 24);
}

inline void D7(Surface *surface, const LayoutColor &c)
{
    D5(surface, (int)c.word >> 24);
}

inline void D8(Surface *surface, const LayoutColor &c)
{
    int v = surface->color;
    LayoutColor t = c;
    surface->color =
        ((((int)t.word >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

inline void SetAlphaI(Surface *surface, int a)
{
    int v = surface->color;
    surface->color = ((a & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF);
}

extern "C" {
extern const char *g_EquipMenuShar32x3210Part, *g_EquipMenuShar32x3203Part, *g_EquipMenuEquipIcon01Part,
    *g_EquipMenuEquipIcon02Part, *g_EquipMenuCodeIcon00Part, *g_EquipMenuSharX00Part;
}

void EquipMenu_Update(EquipMenu *menu)
{
    EquipMenu_CallState(((char *)&menu->state), menu);
    EquipMenuParams *cur = (EquipMenuParams *)&menu->params;
    EquipEntry slots[5];
    if (!EquipMenu_IsSecondListSelected((EquipMenu *)menu)) {
        Pos2 p(0.0f, cur->slot * 23.0f);
        Layout_SetPartOffsetNamed((Layout *)((char *)&menu->layout), g_EquipMenuShar32x3210Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed((Layout *)((char *)&menu->layout), g_EquipMenuCsl01Part, (const Vec2 *)&p);
    } else {
        Pos2 p(0.0f, (float)cur->row * 21.0f);
        Layout_SetPartOffsetNamed((Layout *)((char *)&menu->layout), g_EquipMenuShar32x3203Part, (const Vec2 *)&p);
        Layout_SetPartOffsetNamed((Layout *)((char *)&menu->layout), g_EquipMenuSharCsr00Part, (const Vec2 *)&p);
    }
    Layout_Update((Layout *)((char *)&menu->layout));
    MenuIndicator_Update((Layout *)&menu->indicator);
    PopupDialog_Update((SvtSelect *)&menu->dialog);
    Equip_ListOwned(slots, 5, cur->scroll);
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&menu->layout),
            Layout_FindPart((Layout *)&menu->layout, g_EquipMenuEquipIcon01Part), (Vec2 *)&p);
        (*(Pos2 *)&menu->countMarks[5].pos) = p;
        (*(Pos2 *)&menu->countMarks[7].pos) = p;
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&menu->layout), g_EquipMenuEquipIcon01Part);
        SetAlpha(&menu->countMarks[5], c);
        SetIf(&menu->countMarks[7], Equip_GetSlot0(), c);
    }
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&menu->layout),
            Layout_FindPart((Layout *)&menu->layout, g_EquipMenuEquipIcon02Part), (Vec2 *)&p);
        (*(Pos2 *)&menu->countMarks[6].pos) = p;
        (*(Pos2 *)&menu->countMarks[8].pos) = p;
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&menu->layout), g_EquipMenuEquipIcon02Part);
        SetAlpha(&menu->countMarks[6], c);
        SetIf(&menu->countMarks[8], Equip_GetSlot1(), c);
    }
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&menu->layout),
            Layout_FindPart((Layout *)&menu->layout, g_EquipMenuCodeIcon00Part), (Vec2 *)&p);
        (*(Pos2 *)&menu->countMarks[9].pos) = p;
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&menu->layout), g_EquipMenuCodeIcon00Part);
        SetAlpha(&menu->countMarks[9], c);
        Pos2 q(p.x, p.y + 20.0f);
        (*(Pos2 *)&menu->countMarks[10].pos) = q;
        LayoutColor d = c;
        SetAlpha(&menu->countMarks[10], d);
    }
    {
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&menu->layout), g_EquipMenuEqpColonPart);
        SetB(&menu->countMarks[23], c.word);
        D5(&menu->countMarks[24], (int)c.word >> 24);
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&menu->layout),
            Layout_FindPart((Layout *)&menu->layout, g_EquipMenuEqpColonPart), (Vec2 *)&p);
        (*(Pos2 *)&menu->countMarks[23].pos) = p;
        p.y += 23.0f;
        (*(Pos2 *)&menu->countMarks[24].pos) = p;
    }
    {
        LayoutColor c = Layout_GetPartColorNamed((Layout *)((char *)&menu->layout), g_EquipMenuSharX00Part);
        int i = 0;
        while (i <= 4) {
            SetAlpha(&menu->countMarks[i], c);
            i++;
        }
    }
    {
        Pos2 p(0.0f, 0.0f);
        Layout_GetPartPos((Layout *)((char *)&menu->layout),
            Layout_FindPart((Layout *)&menu->layout, g_EquipMenuScrollbarPart), (Vec2 *)&p);
        ScrollBar_SetPos((ScrollBar *)&menu->scrollBar, &p);
    }
    if (menu->finished == 1)
        EquipMenu_Close();
}
