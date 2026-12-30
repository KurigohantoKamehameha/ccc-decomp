#include "game/equip_menu.h"
#include "game/panel_surface.h"
#include "game/scroll_bar.h"
#include "game/actor_kinds.h"
#include "game/screen_state.h"
#include "game/layout.h"
#include "game/item_param.h"
#include "game/vec_copy.h"
#include "game/actor_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/number_funcs.h"
#include "game/equip_menu_funcs.h"
#include "game/chara_funcs.h"
#include "game/equip_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_parts.h"
#include "game/menu_indicator_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/dungeon_menu_globals.h"
#include "game/equip_globals.h"
#include "game/equip_menu_globals.h"
#include "game/layout_globals.h"
#include "game/shop_globals.h"
#include "game/surface_globals.h"
#include "game/text_globals.h"

extern "C" {
extern const ScreenStateFunc EquipMenu_UpdateMain_method;
extern const char *g_EquipMenuFont00Part, *g_EquipMenuEquioIcon00Part, *g_EquipMenuFont03Part, *g_EquipMenuSharX00Part2,
    *g_EquipMenuSharNo0100Part, *g_EquipMenuEquipIcon03Part, *g_EquipEmptyText, *g_EquipMenuFont01Part,
    *g_EquipMenuFont02Part, *g_EquipMenuSharNo0600Part, *g_EquipMenuSharNo0601Part;
}

inline void SetColor(Surface *surface, int color)
{
    surface->color = color;
}

inline void Rgb4(LayoutColor &c, int r, int g, int b)
{
    c.r = r;
    c.g = g;
    c.b = b;
}

inline void Rgb(LayoutColor &c, unsigned int v)
{
    Rgb4(c, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF);
}

inline bool Tab(const EquipMenuParams &a, int k)
{
    return a.slot == k;
}

inline Pos2 Size9()
{
    Pos2 r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

static inline void DrawEquippedName(EquipMenu *menu, Pos2 &pos, const LayoutColor &col, const EquipMenuParams &a)
{
    if (a.slot == 0) {
        const char *name = g_EquipSlotEmptyText;
        EquipEntry *entry = (EquipEntry *)Equip_GetSlot0();
        unsigned int c = col.word;
        if (entry) {
            name = ((char *)&entry->param.name);
            menu->listIcons[0].Show();
            if (Equip_IsEquipped(entry))
                menu->listEquippedMarks[0].Show();
        }
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, (const Vec2 *)&g_LayoutTextScale, name, c, 0, 3);
    } else if (a.slot == 1) {
        const char *name = g_EquipSlotEmptyText;
        EquipEntry *entry = (EquipEntry *)Equip_GetSlot1();
        unsigned int c = col.word;
        if (entry) {
            name = ((char *)&entry->param.name);
            menu->listIcons[0].Show();
            if (Equip_IsEquipped(entry))
                menu->listEquippedMarks[0].Show();
        }
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, (const Vec2 *)&g_LayoutTextScale, name, c, 0, 3);
    }
}

static inline void DrawSlotNames(EquipMenu *menu, const EquipMenuParams &d, Pos2 &off)
{
    bool on = false;
    int m = menu->layout.motion;
    if (m == 5 || m == 6 || m == 7)
        on = true;
    EquipEntry *e0 = (EquipEntry *)Equip_GetSlot0();
    const char *n0 = g_EquipEmptyText;
    if (e0)
        n0 = ((char *)&e0->param.name);
    Layout_DrawTextNamed(&menu->layout, g_EquipMenuFont01Part, (const Vec2 *)&g_LayoutTextScale, n0, (const Vec2 *)&off,
        0, 3, 0xFF4C4C06, on ? Tab(d, 0) : false);
    EquipEntry *e1 = (EquipEntry *)Equip_GetSlot1();
    const char *n1 = g_EquipEmptyText;
    if (e1)
        n1 = ((char *)&e1->param.name);
    Layout_DrawTextNamed(&menu->layout, g_EquipMenuFont02Part, (const Vec2 *)&g_LayoutTextScale, n1, (const Vec2 *)&off,
        0, 3, 0xFF4C4C06, on ? Tab(d, 1) : false);
    if (d.slot == 0)
        EquipMenu_DrawDetail((EquipMenu *)menu, (EquipParam *)e0);
    else if (d.slot == 1)
        EquipMenu_DrawDetail((EquipMenu *)menu, (EquipParam *)e1);
}

static inline void DrawMpPreview(
    EquipMenu *menu, EquipEntry *cur, const EquipMenuParams &d, const int &hp, Pos2 &q, LayoutColor &c)
{
    EquipMenu_DrawNumber(menu, (const Vec2 *)&q, hp, c.word);
    int v = 0;
    if (cur) {
        if (d.slot == 0)
            v = Equip_GetBoostedMpSlot0(cur);
        else
            v = Equip_GetBoostedMpSlot1(cur);
    }
    Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_EquipMenuSharNo0601Part), (Vec2 *)&q);
    q.x -= 12.0f;
    c = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuSharNo0601Part);
    if (!Equip_IsEquipped(cur)) {
        if (v < hp)
            Rgb(c, g_StatUpColor.word);
        else if (hp < v)
            Rgb(c, g_StatDownColor.word);
    }
    EquipMenu_DrawNumber(menu, (const Vec2 *)&q, v, c.word);
}

static inline void DrawIconsAndDialog(EquipMenu *menu)
{
    for (int i = 0; i < 5; i++)
        menu->countMarks[i].Draw();
    for (int i = 0; i < 2; i++) {
        menu->slotIcons[i].Draw();
        menu->slotEquippedMarks[i].Draw();
    }
    for (int i = 0; i < 2; i++)
        menu->effectIcons[i].Draw();
    for (int i = 0; i < 6; i++) {
        menu->listIcons[i].Draw();
        menu->listEquippedMarks[i].Draw();
    }
    for (int i = 0; i < 2; i++)
        menu->skillIcons[i].Draw();
    PopupDialog_Draw((PopupDialog *)&menu->dialog);
}

static inline void PlaceListRow(
    EquipMenu *menu, Pos2 &p0, Pos2 &p1, const Pos2 &p3, const LayoutColor &c3, const int &i, const unsigned int &c)
{
    p0.y += 21.0f;
    menu->countMarks[i].Show();
    *(Pos2 *)&menu->countMarks[i].pos = p1;
    SetColor(&menu->countMarks[i], c);
    p1.y += 21.0f;
    *(Pos2 *)&menu->listIcons[i + 1].pos = p3;
    *(Pos2 *)&menu->listEquippedMarks[i + 1].pos = p3;
    SetColor(&menu->listIcons[i + 1], c3.word);
    SetColor(&menu->listEquippedMarks[i + 1], c3.word);
    menu->listIcons[i + 1].Show();
}

void EquipMenu_Draw(EquipMenu *menu)
{
    if (EquipMenu_IsState((ScreenState *)&menu->state, EquipMenu_UpdateMain_method)) {
        EquipEntry *cur = 0;
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_EquipMenuFont00Part), (Vec2 *)&pos);
        pos.x -= 8.0f;
        LayoutColor col = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuFont00Part);
        menu->listIcons[0].Hide();
        menu->listEquippedMarks[0].Hide();
        Pos2 ip(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_EquipMenuEquioIcon00Part), (Vec2 *)&ip);
        LayoutColor ic = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuEquioIcon00Part);
        *(Pos2 *)&menu->listIcons[0].pos = ip;
        *(Pos2 *)&menu->listEquippedMarks[0].pos = ip;
        SetColor(&menu->listIcons[0], ic.word);
        SetColor(&menu->listEquippedMarks[0], ic.word);
        EquipMenuParams a = menu->params;
        DrawEquippedName(menu, pos, col, a);
        EquipMenuParams b = menu->params;
        for (int i = 0; i < 5; i++)
            menu->countMarks[i].Hide();
        for (int i = 1; i < 6; i++) {
            menu->listIcons[i].Hide();
            menu->listEquippedMarks[i].Hide();
        }
        Pos2 p0(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_EquipMenuFont03Part), (Vec2 *)&p0);
        p0.x -= 8.0f;
        LayoutColor c0 = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuFont03Part);
        Pos2 p1(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_EquipMenuSharX00Part2), (Vec2 *)&p1);
        Pos2 p2(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_EquipMenuSharNo0100Part), (Vec2 *)&p2);
        p2.x += g_SmallDigitWidth;
        p2.y -= 2.0f;
        LayoutColor c2 = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuSharNo0100Part);
        EquipEntry items[5];
        int n = Equip_ListOwned(items, 5, b.scroll);
        if (n <= 0) {
            Layout_DrawText(
                &menu->layout, (const Vec2 *)&p0, (const Vec2 *)&g_LayoutTextScale, "-NO DATA-", c0.word, 0, 3);
        } else {
            Pos2 p3(0.0f, 0.0f);
            Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_EquipMenuEquipIcon03Part), (Vec2 *)&p3);
            LayoutColor c3 = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuEquipIcon03Part);
            for (int i = 0; i < n && i < 5; i++) {
                unsigned int c = c0.word;
                if (i == b.row)
                    c = ((c0.a << 24) | 0x4C4C06);
                Layout_DrawText(&menu->layout, (const Vec2 *)&p0, (const Vec2 *)&g_LayoutTextScale,
                    ((char *)&items[i].param.name), c, 0, 3);
                PlaceListRow(menu, p0, p1, p3, c3, i, c);
                if (!Equip_IsNotEquipped(&items[i]))
                    menu->listEquippedMarks[i + 1].Show();
                p3.y += 21.0f;
                int num = items[i].count;
                unsigned int k = c2.word;
                if (i == b.row)
                    k = ((c2.a << 24) | 0x4C4C06);
                Pos2 sz;
                Number_DrawEx(
                    (int *)g_EquipDigitImages, (Vec2A *)(&(sz = Size9())), (Vec2A *)&p2, num, 1, 1, k, 1, 15, 0, 0);
                p2.y += 21.0f;
            }
            if (EquipMenu_IsSecondListSelected((EquipMenu *)menu)) {
                cur = &items[b.row];
                EquipMenu_DrawDetail((EquipMenu *)menu, (EquipParam *)cur);
            }
        }
        if (EquipMenu_IsFirstListSelected((EquipMenu *)menu) == 1) {
            EquipMenuParams d = menu->params;
            Pos2 off(-8.0f, 0.0f);
            DrawSlotNames(menu, d, off);
        }
        if (EquipMenu_IsSecondListSelected((EquipMenu *)menu) == 1) {
            EquipMenuParams d = menu->params;
            int hp = 0;
            Actor *act = Actor_FindByKind(ACTOR_KIND_PLAYER);
            if (act)
                hp = Chara_GetMaxMp(act);
            Pos2 q(0.0f, 0.0f);
            Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_EquipMenuSharNo0600Part), (Vec2 *)&q);
            q.x -= 12.0f;
            LayoutColor c = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuSharNo0600Part);
            DrawMpPreview(menu, cur, d, hp, q, c);
        }
    }
    Layout_Draw(&menu->layout);
    {
        const char *name = g_EquipMenuSharCsr00Part;
        if (!EquipMenu_IsSecondListSelected((EquipMenu *)menu))
            name = g_EquipMenuCsl01Part;
        Pos2 r(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, name), (Vec2 *)&r);
        LayoutColor rc = Layout_GetPartColorNamed(&menu->layout, name);
        *(Pos2 *)&menu->indicator.pos = r;
        SetAllPartAlpha(&menu->indicator, rc);
        MenuIndicator_Draw(&menu->indicator);
        LayoutColor bc = Layout_GetPartColorNamed(&menu->layout, g_EquipMenuScrollbarPart);
        ScrollBar_SetAlphaFromColor((ScrollBar *)&menu->scrollBar, bc.word);
        ScrollBar_Draw((ScrollBar *)&menu->scrollBar);
    }
    DrawIconsAndDialog(menu);
}
