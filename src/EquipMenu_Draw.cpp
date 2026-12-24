#include "game/layout.h"
#include "game/item_param.h"
#include "game/vec_copy.h"
#include "game/actor_funcs.h"

union Color {
    unsigned int v;

    struct {
        unsigned char r, g, b, a;
    };
};

struct LayoutView : Layout {
    void SetC(Color c);

    void SetPos(const Pos2 &a) { *(Pos2 *)&pos = a; }
};

struct Surface {
    Pos2 pos;
    char p10[0x10];
    Color c;
    int layer, priority;
    char p2C[8];
    unsigned int flags;
    int enabled;
    char p3C[8];
    virtual void V0();
    virtual void Draw();
    void Hide();
    void Show();

    void SetC(unsigned int v) { c.v = v; }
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

struct S {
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
extern const Handler EquipMenu_UpdateMain_method;
extern const unsigned int g_SurfaceHidden;
extern const Color g_StatUpColor, g_StatDownColor;
extern Pos2 g_LayoutTextScale;
extern const float g_SmallDigitWidth, D_089B85DC;
extern const char D_089A7898[8];
extern const int g_EquipDigitImages[10];
extern const char *g_EquipMenuFont00Part, *g_EquipMenuEquioIcon00Part, *g_EquipSlotEmptyText, *g_EquipMenuFont03Part,
    *g_EquipMenuSharX00Part2, *g_EquipMenuSharNo0100Part, *g_EquipMenuEquipIcon03Part, *g_EquipEmptyText,
    *g_EquipMenuFont01Part, *g_EquipMenuFont02Part, *g_EquipMenuSharNo0600Part, *g_EquipMenuSharNo0601Part,
    *g_EquipMenuSharCsr00Part, *g_EquipMenuCsl01Part, *g_EquipMenuScrollbarPart;
int EquipMenu_IsState(Phase *, const Handler &);
int Layout_FindPart(Layout *, const char *);
void Layout_GetPartPos(Layout *, int, Pos2 *);
Color Layout_GetPartColorNamed(Layout *, const char *);
EquipEntry *Equip_GetSlot0(void);
EquipEntry *Equip_GetSlot1(void);
int Equip_IsEquipped(EquipEntry *);
void Layout_DrawText(Layout *, const Pos2 *, const Pos2 *, const char *, unsigned int, int, int);
int Equip_ListOwned(EquipEntry *, int, int);
int Equip_IsNotEquipped(EquipEntry *);
void Number_DrawEx(const int *, const Pos2 *, const Pos2 *, int, int, int, unsigned int, int, int, int, int);
int EquipMenu_IsSecondListSelected(S *);
int EquipMenu_IsFirstListSelected(S *);
void EquipMenu_DrawDetail(S *, EquipEntry *);
void Layout_DrawTextNamed(
    Layout *, const char *, const Pos2 *, const char *, const Pos2 *, int, int, unsigned int, bool);
int Chara_GetMaxMp(Actor *);
void EquipMenu_DrawNumber(S *, const Pos2 *, int, unsigned int);
int Equip_GetBoostedMpSlot0(EquipEntry *);
int Equip_GetBoostedMpSlot1(EquipEntry *);
void Layout_Draw(Layout *);
void Layout_SetPartAlpha(Layout *, int, Color);
void MenuIndicator_Draw(Layout *);
void ScrollBar_SetAlphaFromColor(Scroll *, unsigned int);
void ScrollBar_Draw(Scroll *);
void PopupDialog_Draw(void *);
}

inline void LayoutView::SetC(Color c)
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

inline void Rgb4(Color &c, int r, int g, int b)
{
    c.r = r;
    c.g = g;
    c.b = b;
}

inline void Rgb(Color &c, unsigned int v)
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

extern "C" void EquipMenu_Draw(S *menu)
{
    if (EquipMenu_IsState(&menu->t, EquipMenu_UpdateMain_method)) {
        EquipEntry *cur = 0;
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuFont00Part), &pos);
        pos.x -= 8.0f;
        Color col = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuFont00Part);
        menu->s420[0].Hide();
        menu->s600[0].Hide();
        Pos2 ip(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuEquioIcon00Part), &ip);
        Color ic = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuEquioIcon00Part);
        menu->s420[0].pos = ip;
        menu->s600[0].pos = ip;
        menu->s420[0].SetC(ic.v);
        menu->s600[0].SetC(ic.v);
        Args a = menu->t.args;
        if (a.tab == 0) {
            const char *name = g_EquipSlotEmptyText;
            EquipEntry *e = Equip_GetSlot0();
            unsigned int c = col.v;
            if (e) {
                name = ((char *)&e->param.name);
                menu->s420[0].Show();
                if (Equip_IsEquipped(e))
                    menu->s600[0].Show();
            }
            Layout_DrawText(&menu->l50, &pos, &g_LayoutTextScale, name, c, 0, 3);
        } else if (a.tab == 1) {
            const char *name = g_EquipSlotEmptyText;
            EquipEntry *e = Equip_GetSlot1();
            unsigned int c = col.v;
            if (e) {
                name = ((char *)&e->param.name);
                menu->s420[0].Show();
                if (Equip_IsEquipped(e))
                    menu->s600[0].Show();
            }
            Layout_DrawText(&menu->l50, &pos, &g_LayoutTextScale, name, c, 0, 3);
        }
        Args b = menu->t.args;
        for (int i = 0; i < 5; i++)
            menu->sB0[i].Hide();
        for (int i = 1; i < 6; i++) {
            menu->s420[i].Hide();
            menu->s600[i].Hide();
        }
        Pos2 p0(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuFont03Part), &p0);
        p0.x -= 8.0f;
        Color c0 = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuFont03Part);
        Pos2 p1(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuSharX00Part2), &p1);
        Pos2 p2(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuSharNo0100Part), &p2);
        p2.x += g_SmallDigitWidth;
        p2.y -= 2.0f;
        Color c2 = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuSharNo0100Part);
        EquipEntry items[5];
        int n = Equip_ListOwned(items, 5, b.page);
        if (n <= 0) {
            Layout_DrawText(&menu->l50, &p0, &g_LayoutTextScale, D_089A7898, c0.v, 0, 3);
        } else {
            Pos2 p3(0.0f, 0.0f);
            Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuEquipIcon03Part), &p3);
            Color c3 = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuEquipIcon03Part);
            for (int i = 0; i < n && i < 5; i++) {
                unsigned int c = c0.v;
                if (i == b.cur)
                    c = ((c0.a << 24) | 0x4C4C06);
                Layout_DrawText(&menu->l50, &p0, &g_LayoutTextScale, ((char *)&items[i].param.name), c, 0, 3);
                p0.y += 21.0f;
                menu->sB0[i].Show();
                menu->sB0[i].pos = p1;
                menu->sB0[i].SetC(c);
                p1.y += 21.0f;
                menu->s420[i + 1].pos = p3;
                menu->s600[i + 1].pos = p3;
                menu->s420[i + 1].SetC(c3.v);
                menu->s600[i + 1].SetC(c3.v);
                menu->s420[i + 1].Show();
                if (!Equip_IsNotEquipped(&items[i]))
                    menu->s600[i + 1].Show();
                p3.y += 21.0f;
                int num = items[i].count;
                unsigned int k = c2.v;
                if (i == b.cur)
                    k = ((c2.a << 24) | 0x4C4C06);
                Pos2 sz;
                Number_DrawEx(g_EquipDigitImages, &(sz = Size9()), &p2, num, 1, 1, k, 1, 15, 0, 0);
                p2.y += 21.0f;
            }
            if (EquipMenu_IsSecondListSelected(menu)) {
                cur = &items[b.cur];
                EquipMenu_DrawDetail(menu, cur);
            }
        }
        if (EquipMenu_IsFirstListSelected(menu) == 1) {
            Args d = menu->t.args;
            Pos2 off(-8.0f, 0.0f);
            bool on = false;
            int m = menu->l50.motion;
            if (m == 5 || m == 6 || m == 7)
                on = true;
            EquipEntry *e0 = Equip_GetSlot0();
            const char *n0 = g_EquipEmptyText;
            if (e0)
                n0 = ((char *)&e0->param.name);
            Layout_DrawTextNamed(&menu->l50, g_EquipMenuFont01Part, &g_LayoutTextScale, n0, &off, 0, 3, 0xFF4C4C06,
                on ? Tab(d, 0) : false);
            EquipEntry *e1 = Equip_GetSlot1();
            const char *n1 = g_EquipEmptyText;
            if (e1)
                n1 = ((char *)&e1->param.name);
            Layout_DrawTextNamed(&menu->l50, g_EquipMenuFont02Part, &g_LayoutTextScale, n1, &off, 0, 3, 0xFF4C4C06,
                on ? Tab(d, 1) : false);
            if (d.tab == 0)
                EquipMenu_DrawDetail(menu, e0);
            else if (d.tab == 1)
                EquipMenu_DrawDetail(menu, e1);
        }
        if (EquipMenu_IsSecondListSelected(menu) == 1) {
            Args d = menu->t.args;
            int hp = 0;
            Actor *act = Actor_FindByKind(0);
            if (act)
                hp = Chara_GetMaxMp(act);
            Pos2 q(0.0f, 0.0f);
            Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuSharNo0600Part), &q);
            q.x -= 12.0f;
            Color c = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuSharNo0600Part);
            EquipMenu_DrawNumber(menu, &q, hp, c.v);
            int v = 0;
            if (cur) {
                if (d.tab == 0)
                    v = Equip_GetBoostedMpSlot0(cur);
                else
                    v = Equip_GetBoostedMpSlot1(cur);
            }
            Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, g_EquipMenuSharNo0601Part), &q);
            q.x -= 12.0f;
            c = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuSharNo0601Part);
            if (!Equip_IsEquipped(cur)) {
                if (v < hp)
                    Rgb(c, g_StatUpColor.v);
                else if (hp < v)
                    Rgb(c, g_StatDownColor.v);
            }
            EquipMenu_DrawNumber(menu, &q, v, c.v);
        }
    }
    Layout_Draw(&menu->l50);
    {
        const char *name = g_EquipMenuSharCsr00Part;
        if (!EquipMenu_IsSecondListSelected(menu))
            name = g_EquipMenuCsl01Part;
        Pos2 r(0.0f, 0.0f);
        Layout_GetPartPos(&menu->l50, Layout_FindPart(&menu->l50, name), &r);
        Color rc = Layout_GetPartColorNamed(&menu->l50, name);
        menu->indicator.SetPos(r);
        menu->indicator.SetC(rc);
        MenuIndicator_Draw(&menu->indicator);
        Color bc = Layout_GetPartColorNamed(&menu->l50, g_EquipMenuScrollbarPart);
        ScrollBar_SetAlphaFromColor(&menu->scrollBar, bc.v);
        ScrollBar_Draw(&menu->scrollBar);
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
    PopupDialog_Draw(menu->dialog);
}
