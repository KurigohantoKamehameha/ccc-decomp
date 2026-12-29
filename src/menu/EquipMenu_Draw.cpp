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
#include "game/menu_indicator_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/dungeon_menu_globals.h"
#include "game/equip_globals.h"
#include "game/equip_menu_globals.h"
#include "game/layout_globals.h"
#include "game/shop_globals.h"
#include "game/surface_globals.h"
#include "game/text_globals.h"

struct LayoutView : Layout {
    void SetC(LayoutColor c);

    void SetPos(const Pos2 &a) { *(Pos2 *)&pos = a; }
};

struct Surface {
    Pos2 pos;
    char p10[0x10];
    LayoutColor c;
    int layer, priority;
    char p2C[8];
    unsigned int flags;
    int enabled;
    char p3C[8];
    virtual void V0();
    virtual void Draw();
    void Hide();
    void Show();

    void SetC(unsigned int v) { c.word = v; }
};

struct Args {
    int page, cur;
    int c, d;
    int tab;
    int f14;
    unsigned char started;
    bool initialized;

    Args(const Args &o)
        : page(o.page), cur(o.cur), c(o.c), d(o.d), tab(o.tab), f14(o.f14), started(o.started),
          initialized(o.initialized)
    {
    }
};

struct Phase {
    char p[0x10];
    int phase;
    Args args;
};

struct Scroll {
    char p[0x90];
};

struct List {
    int a, b, c;
};

struct Chunk {
    char p[0x14];
};

struct EquipMenuView {
    char p[0x50];
    Layout l50;
    Surface sB0[5], s240[2], s2E0[2], s380[2], s420[6], s600[6], s7E0[2];
    LayoutView indicator;
    List cursor;
    Phase t;
    Chunk text;
    Scroll scrollBar;
    char dialog[0x130];
    int helpTab, savedScroll, savedRow, repeatDelay;
};

struct Handler {
    int a, b, c;
};

extern "C" {
extern const ScreenStateFunc EquipMenu_UpdateMain_method;
extern const char *g_EquipMenuFont00Part, *g_EquipMenuEquioIcon00Part, *g_EquipMenuFont03Part, *g_EquipMenuSharX00Part2,
    *g_EquipMenuSharNo0100Part, *g_EquipMenuEquipIcon03Part, *g_EquipEmptyText, *g_EquipMenuFont01Part,
    *g_EquipMenuFont02Part, *g_EquipMenuSharNo0600Part, *g_EquipMenuSharNo0601Part;
void Layout_DrawTextNamed(
    Layout *, const char *, const Pos2 *, const char *, const Pos2 *, int, int, unsigned int, bool);
}

inline void LayoutView::SetC(LayoutColor c)
{
    for (int i = 0; i < partCount; i++)
        Layout_SetPartAlpha(this, i, c);
}

inline void Surface::Hide()
{
    flags |= g_SurfaceHidden;
}

inline void Surface::Show()
{
    flags &= ~g_SurfaceHidden;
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

inline bool Tab(const Args &a, int k)
{
    return a.tab == k;
}

inline Pos2 Size9()
{
    Pos2 r(g_SmallDigitWidth, D_089B85DC);
    return r;
}

void EquipMenu_Draw(EquipMenuView *menu)
{
    if (EquipMenu_IsState((ScreenState *)&menu->t, EquipMenu_UpdateMain_method)) {
        EquipEntry *cur = 0;
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuFont00Part), (Vec2 *)&pos);
        pos.x -= 8.0f;
        LayoutColor col = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuFont00Part);
        menu->s420[0].Hide();
        menu->s600[0].Hide();
        Pos2 ip(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuEquioIcon00Part), (Vec2 *)&ip);
        LayoutColor ic = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuEquioIcon00Part);
        menu->s420[0].pos = ip;
        menu->s600[0].pos = ip;
        menu->s420[0].SetC(ic.word);
        menu->s600[0].SetC(ic.word);
        Args a = menu->t.args;
        if (a.tab == 0) {
            const char *name = g_EquipSlotEmptyText;
            EquipEntry *entry = (EquipEntry *)Equip_GetSlot0();
            unsigned int c = col.word;
            if (entry) {
                name = ((char *)&entry->param.name);
                menu->s420[0].Show();
                if (Equip_IsEquipped(entry))
                    menu->s600[0].Show();
            }
            Layout_DrawText(&menu->l50, (const Vec2 *)&pos, (const Vec2 *)&g_LayoutTextScale, name, c, 0, 3);
        } else if (a.tab == 1) {
            const char *name = g_EquipSlotEmptyText;
            EquipEntry *entry = (EquipEntry *)Equip_GetSlot1();
            unsigned int c = col.word;
            if (entry) {
                name = ((char *)&entry->param.name);
                menu->s420[0].Show();
                if (Equip_IsEquipped(entry))
                    menu->s600[0].Show();
            }
            Layout_DrawText(&menu->l50, (const Vec2 *)&pos, (const Vec2 *)&g_LayoutTextScale, name, c, 0, 3);
        }
        Args b = menu->t.args;
        for (int i = 0; i < 5; i++)
            menu->sB0[i].Hide();
        for (int i = 1; i < 6; i++) {
            menu->s420[i].Hide();
            menu->s600[i].Hide();
        }
        Pos2 p0(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuFont03Part), (Vec2 *)&p0);
        p0.x -= 8.0f;
        LayoutColor c0 = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuFont03Part);
        Pos2 p1(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuSharX00Part2), (Vec2 *)&p1);
        Pos2 p2(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuSharNo0100Part), (Vec2 *)&p2);
        p2.x += g_SmallDigitWidth;
        p2.y -= 2.0f;
        LayoutColor c2 = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuSharNo0100Part);
        EquipEntry items[5];
        int n = Equip_ListOwned(items, 5, b.page);
        if (n <= 0) {
            Layout_DrawText(
                &menu->l50, (const Vec2 *)&p0, (const Vec2 *)&g_LayoutTextScale, "-NO DATA-", c0.word, 0, 3);
        } else {
            Pos2 p3(0.0f, 0.0f);
            Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuEquipIcon03Part), (Vec2 *)&p3);
            LayoutColor c3 = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuEquipIcon03Part);
            for (int i = 0; i < n && i < 5; i++) {
                unsigned int c = c0.word;
                if (i == b.cur)
                    c = ((c0.a << 24) | 0x4C4C06);
                Layout_DrawText(&menu->l50, (const Vec2 *)&p0, (const Vec2 *)&g_LayoutTextScale,
                    ((char *)&items[i].param.name), c, 0, 3);
                p0.y += 21.0f;
                menu->sB0[i].Show();
                menu->sB0[i].pos = p1;
                menu->sB0[i].SetC(c);
                p1.y += 21.0f;
                menu->s420[i + 1].pos = p3;
                menu->s600[i + 1].pos = p3;
                menu->s420[i + 1].SetC(c3.word);
                menu->s600[i + 1].SetC(c3.word);
                menu->s420[i + 1].Show();
                if (!Equip_IsNotEquipped(&items[i]))
                    menu->s600[i + 1].Show();
                p3.y += 21.0f;
                int num = items[i].count;
                unsigned int k = c2.word;
                if (i == b.cur)
                    k = ((c2.a << 24) | 0x4C4C06);
                Pos2 sz;
                Number_DrawEx(
                    (int *)g_EquipDigitImages, (Vec2A *)(&(sz = Size9())), (Vec2A *)&p2, num, 1, 1, k, 1, 15, 0, 0);
                p2.y += 21.0f;
            }
            if (EquipMenu_IsSecondListSelected((EquipMenu *)menu)) {
                cur = &items[b.cur];
                EquipMenu_DrawDetail((EquipMenu *)menu, (EquipParam *)cur);
            }
        }
        if (EquipMenu_IsFirstListSelected((EquipMenu *)menu) == 1) {
            Args d = menu->t.args;
            Pos2 off(-8.0f, 0.0f);
            bool on = false;
            int m = menu->l50.motion;
            if (m == 5 || m == 6 || m == 7)
                on = true;
            EquipEntry *e0 = (EquipEntry *)Equip_GetSlot0();
            const char *n0 = g_EquipEmptyText;
            if (e0)
                n0 = ((char *)&e0->param.name);
            Layout_DrawTextNamed(&menu->l50, g_EquipMenuFont01Part, (const Pos2 *)&g_LayoutTextScale, n0, &off, 0, 3,
                0xFF4C4C06, on ? Tab(d, 0) : false);
            EquipEntry *e1 = (EquipEntry *)Equip_GetSlot1();
            const char *n1 = g_EquipEmptyText;
            if (e1)
                n1 = ((char *)&e1->param.name);
            Layout_DrawTextNamed(&menu->l50, g_EquipMenuFont02Part, (const Pos2 *)&g_LayoutTextScale, n1, &off, 0, 3,
                0xFF4C4C06, on ? Tab(d, 1) : false);
            if (d.tab == 0)
                EquipMenu_DrawDetail((EquipMenu *)menu, (EquipParam *)e0);
            else if (d.tab == 1)
                EquipMenu_DrawDetail((EquipMenu *)menu, (EquipParam *)e1);
        }
        if (EquipMenu_IsSecondListSelected((EquipMenu *)menu) == 1) {
            Args d = menu->t.args;
            int hp = 0;
            Actor *act = Actor_FindByKind(ACTOR_KIND_PLAYER);
            if (act)
                hp = Chara_GetMaxMp(act);
            Pos2 q(0.0f, 0.0f);
            Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuSharNo0600Part), (Vec2 *)&q);
            q.x -= 12.0f;
            LayoutColor c = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuSharNo0600Part);
            EquipMenu_DrawNumber(menu, (const Vec2 *)&q, hp, c.word);
            int v = 0;
            if (cur) {
                if (d.tab == 0)
                    v = Equip_GetBoostedMpSlot0(cur);
                else
                    v = Equip_GetBoostedMpSlot1(cur);
            }
            Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuSharNo0601Part), (Vec2 *)&q);
            q.x -= 12.0f;
            c = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuSharNo0601Part);
            if (!Equip_IsEquipped(cur)) {
                if (v < hp)
                    Rgb(c, g_StatUpColor.word);
                else if (hp < v)
                    Rgb(c, g_StatDownColor.word);
            }
            EquipMenu_DrawNumber(menu, (const Vec2 *)&q, v, c.word);
        }
    }
    Layout_Draw(&menu->l50);
    {
        const char *name = g_EquipMenuSharCsr00Part;
        if (!EquipMenu_IsSecondListSelected((EquipMenu *)menu))
            name = g_EquipMenuCsl01Part;
        Pos2 r(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, name), (Vec2 *)&r);
        LayoutColor rc = Layout_GetPartColorNamed(&menu->l50, name);
        menu->indicator.SetPos(r);
        menu->indicator.SetC(rc);
        MenuIndicator_Draw(&menu->indicator);
        LayoutColor bc = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuScrollbarPart);
        ScrollBar_SetAlphaFromColor((ScrollBar *)&menu->scrollBar, bc.word);
        ScrollBar_Draw((ScrollBar *)&menu->scrollBar);
    }
    for (int i = 0; i < 5; i++)
        menu->sB0[i].Draw();
    for (int i = 0; i < 2; i++) {
        menu->s240[i].Draw();
        menu->s2E0[i].Draw();
    }
    for (int i = 0; i < 2; i++)
        menu->s380[i].Draw();
    for (int i = 0; i < 6; i++) {
        menu->s420[i].Draw();
        menu->s600[i].Draw();
    }
    for (int i = 0; i < 2; i++)
        menu->s7E0[i].Draw();
    PopupDialog_Draw((PopupDialog *)menu->dialog);
}
