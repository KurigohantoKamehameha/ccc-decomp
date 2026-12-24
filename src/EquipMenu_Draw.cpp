#include "game/layout.h"
#include "game/item_param.h"
union Color { unsigned int v; struct { unsigned char r, g, b, a; }; };
struct Point { float x; float y; Point() {} Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct LayoutView : Layout { void SetC(Color c); void SetPos(const Point &a) { *(Point *)&pos = a; } };
struct Surface { Point pos; char p10[0x10]; Color c; int f24, f28; char p2C[8]; unsigned int f34; int f38; char p3C[8];
    virtual void V0(); virtual void Draw(); void Hide(); void Show(); void SetC(unsigned int v) { c.v = v; } };
struct Args { int page, cur; int c, d; int tab; int f14; unsigned char f18; bool f19; Args(const Args &o) : page(o.page), cur(o.cur), c(o.c), d(o.d), tab(o.tab), f14(o.f14), f18(o.f18), f19(o.f19) {} };
struct Phase { char p[0x10]; int phase; Args args; };
struct Scroll { char p[0x90]; };
struct List { int a, b, c; };
struct Chunk { char p[0x14]; };

struct S { char p[0x50]; Layout l50; Surface sB0[5], s240[2], s2E0[2], s380[2], s420[6], s600[6], s7E0[2]; LayoutView f880; List f8E0; Phase t; Chunk f91C; Scroll f930; char f9C0[0x130]; int fAF0, fAF4, fAF8, fAFC; };
struct Handler { int a, b, c; };
struct Actor;
extern "C" {
extern const Handler EquipMenu_UpdateMain_method; extern const unsigned int g_SurfaceHidden; extern const Color g_StatUpColor, g_StatDownColor; extern Point g_LayoutTextScale; extern const float g_SmallDigitWidth, D_089B85DC; extern const char D_089A7898[8]; extern const int g_EquipDigitImages[10];
extern const char *g_EquipMenuFont00Part, *g_EquipMenuEquioIcon00Part, *g_EquipSlotEmptyText, *g_EquipMenuFont03Part, *g_EquipMenuSharX00Part2, *g_EquipMenuSharNo0100Part, *g_EquipMenuEquipIcon03Part, *g_EquipEmptyText, *g_EquipMenuFont01Part, *g_EquipMenuFont02Part, *g_EquipMenuSharNo0600Part, *g_EquipMenuSharNo0601Part, *g_EquipMenuSharCsr00Part, *g_EquipMenuCsl01Part, *g_EquipMenuScrollbarPart;
int EquipMenu_IsState(Phase *, const Handler &); int Layout_FindPart(Layout *, const char *); void Layout_GetPartPos(Layout *, int, Point *); Color Layout_GetPartColorNamed(Layout *, const char *); EquipEntry *Equip_GetSlot0(void); EquipEntry *Equip_GetSlot1(void); int Equip_IsEquipped(EquipEntry *); void Layout_DrawText(Layout *, const Point *, const Point *, const char *, unsigned int, int, int); int Equip_ListOwned(EquipEntry *, int, int); int Equip_IsNotEquipped(EquipEntry *); void Number_DrawEx(const int *, const Point *, const Point *, int, int, int, unsigned int, int, int, int, int); int EquipMenu_IsSecondListSelected(S *); int EquipMenu_IsFirstListSelected(S *); void EquipMenu_DrawDetail(S *, EquipEntry *); void Layout_DrawTextNamed(Layout *, const char *, const Point *, const char *, const Point *, int, int, unsigned int, bool); Actor *Actor_FindByKind(int); int Chara_GetMaxMp(Actor *); void EquipMenu_DrawNumber(S *, const Point *, int, unsigned int); int Equip_GetBoostedMpSlot0(EquipEntry *); int Equip_GetBoostedMpSlot1(EquipEntry *); void Layout_Draw(Layout *); void Layout_SetPartAlpha(Layout *, int, Color); void MenuIndicator_Draw(Layout *); void ScrollBar_SetAlphaFromColor(Scroll *, unsigned int); void ScrollBar_Draw(Scroll *); void PopupDialog_Draw(void *);
}
inline void LayoutView::SetC(Color c) { for (int i = 0; i < partCount; i++) Layout_SetPartAlpha(this, i, c); }
inline void Surface::Hide() { f34 |= g_SurfaceHidden; }
inline void Surface::Show() { f34 &= ~g_SurfaceHidden; }
inline void Rgb4(Color &c, int r, int g, int b) { c.r = r; c.g = g; c.b = b; }
inline void Rgb(Color &c, unsigned int v) { Rgb4(c, v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF); }
inline bool Tab(const Args &a, int k) { return a.tab == k; }
inline Point Size9() { Point r(g_SmallDigitWidth, D_089B85DC); return r; }
extern "C" void EquipMenu_Draw(S *s) {
    if (EquipMenu_IsState(&s->t, EquipMenu_UpdateMain_method)) {
        EquipEntry *cur = 0;
        Point pos(0.0f, 0.0f);
        Layout_GetPartPos(&s->l50, Layout_FindPart(&s->l50, g_EquipMenuFont00Part), &pos);
        pos.x -= 8.0f;
        Color col = Layout_GetPartColorNamed(&s->l50, g_EquipMenuFont00Part);
        s->s420[0].Hide();
        s->s600[0].Hide();
        Point ip(0.0f, 0.0f);
        Layout_GetPartPos(&s->l50, Layout_FindPart(&s->l50, g_EquipMenuEquioIcon00Part), &ip);
        Color ic = Layout_GetPartColorNamed(&s->l50, g_EquipMenuEquioIcon00Part);
        s->s420[0].pos = ip;
        s->s600[0].pos = ip;
        s->s420[0].SetC(ic.v);
        s->s600[0].SetC(ic.v);
        Args a = s->t.args;
        if (a.tab == 0) {
            const char *name = g_EquipSlotEmptyText;
            EquipEntry *e = Equip_GetSlot0();
            unsigned int c = col.v;
            if (e) {
                name = ((char *)&e->param.name);
                s->s420[0].Show();
                if (Equip_IsEquipped(e)) s->s600[0].Show();
            }
            Layout_DrawText(&s->l50, &pos, &g_LayoutTextScale, name, c, 0, 3);
        } else if (a.tab == 1) {
            const char *name = g_EquipSlotEmptyText;
            EquipEntry *e = Equip_GetSlot1();
            unsigned int c = col.v;
            if (e) {
                name = ((char *)&e->param.name);
                s->s420[0].Show();
                if (Equip_IsEquipped(e)) s->s600[0].Show();
            }
            Layout_DrawText(&s->l50, &pos, &g_LayoutTextScale, name, c, 0, 3);
        }
        Args b = s->t.args;
        for (int i = 0; i < 5; i++) s->sB0[i].Hide();
        for (int i = 1; i < 6; i++) {
            s->s420[i].Hide();
            s->s600[i].Hide();
        }
        Point p0(0.0f, 0.0f);
        Layout_GetPartPos(&s->l50, Layout_FindPart(&s->l50, g_EquipMenuFont03Part), &p0);
        p0.x -= 8.0f;
        Color c0 = Layout_GetPartColorNamed(&s->l50, g_EquipMenuFont03Part);
        Point p1(0.0f, 0.0f);
        Layout_GetPartPos(&s->l50, Layout_FindPart(&s->l50, g_EquipMenuSharX00Part2), &p1);
        Point p2(0.0f, 0.0f);
        Layout_GetPartPos(&s->l50, Layout_FindPart(&s->l50, g_EquipMenuSharNo0100Part), &p2);
        p2.x += g_SmallDigitWidth;
        p2.y -= 2.0f;
        Color c2 = Layout_GetPartColorNamed(&s->l50, g_EquipMenuSharNo0100Part);
        EquipEntry items[5];
        int n = Equip_ListOwned(items, 5, b.page);
        if (n <= 0) {
            Layout_DrawText(&s->l50, &p0, &g_LayoutTextScale, D_089A7898, c0.v, 0, 3);
        } else {
            Point p3(0.0f, 0.0f);
            Layout_GetPartPos(&s->l50, Layout_FindPart(&s->l50, g_EquipMenuEquipIcon03Part), &p3);
            Color c3 = Layout_GetPartColorNamed(&s->l50, g_EquipMenuEquipIcon03Part);
            for (int i = 0; i < n && i < 5; i++) {
                unsigned int c = c0.v; if (i == b.cur) c = ((c0.a << 24) | 0x4C4C06);
                Layout_DrawText(&s->l50, &p0, &g_LayoutTextScale, ((char *)&items[i].param.name), c, 0, 3);
                p0.y += 21.0f;
                s->sB0[i].Show();
                s->sB0[i].pos = p1;
                s->sB0[i].SetC(c);
                p1.y += 21.0f;
                s->s420[i + 1].pos = p3;
                s->s600[i + 1].pos = p3;
                s->s420[i + 1].SetC(c3.v);
                s->s600[i + 1].SetC(c3.v);
                s->s420[i + 1].Show();
                if (!Equip_IsNotEquipped(&items[i])) s->s600[i + 1].Show();
                p3.y += 21.0f;
                int num = items[i].count;
                unsigned int k = c2.v; if (i == b.cur) k = ((c2.a << 24) | 0x4C4C06);
                Point sz;
                Number_DrawEx(g_EquipDigitImages, &(sz = Size9()), &p2, num, 1, 1, k, 1, 15, 0, 0);
                p2.y += 21.0f;
            }
            if (EquipMenu_IsSecondListSelected(s)) {
                cur = &items[b.cur];
                EquipMenu_DrawDetail(s, cur);
            }
        }
        if (EquipMenu_IsFirstListSelected(s) == 1) {
            Args d = s->t.args;
            Point off(-8.0f, 0.0f);
            bool on = false;
            int m = s->l50.motion;
            if (m == 5 || m == 6 || m == 7) on = true;
            EquipEntry *e0 = Equip_GetSlot0();
            const char *n0 = g_EquipEmptyText;
            if (e0) n0 = ((char *)&e0->param.name);
            Layout_DrawTextNamed(&s->l50, g_EquipMenuFont01Part, &g_LayoutTextScale, n0, &off, 0, 3, 0xFF4C4C06, on ? Tab(d, 0) : false);
            EquipEntry *e1 = Equip_GetSlot1();
            const char *n1 = g_EquipEmptyText;
            if (e1) n1 = ((char *)&e1->param.name);
            Layout_DrawTextNamed(&s->l50, g_EquipMenuFont02Part, &g_LayoutTextScale, n1, &off, 0, 3, 0xFF4C4C06, on ? Tab(d, 1) : false);
            if (d.tab == 0) EquipMenu_DrawDetail(s, e0);
            else if (d.tab == 1) EquipMenu_DrawDetail(s, e1);
        }
        if (EquipMenu_IsSecondListSelected(s) == 1) {
            Args d = s->t.args;
            int hp = 0;
            Actor *act = Actor_FindByKind(0);
            if (act) hp = Chara_GetMaxMp(act);
            Point q(0.0f, 0.0f);
            Layout_GetPartPos(&s->l50, Layout_FindPart(&s->l50, g_EquipMenuSharNo0600Part), &q);
            q.x -= 12.0f;
            Color c = Layout_GetPartColorNamed(&s->l50, g_EquipMenuSharNo0600Part);
            EquipMenu_DrawNumber(s, &q, hp, c.v);
            int v = 0;
            if (cur) {
                if (d.tab == 0) v = Equip_GetBoostedMpSlot0(cur);
                else v = Equip_GetBoostedMpSlot1(cur);
            }
            Layout_GetPartPos(&s->l50, Layout_FindPart(&s->l50, g_EquipMenuSharNo0601Part), &q);
            q.x -= 12.0f;
            c = Layout_GetPartColorNamed(&s->l50, g_EquipMenuSharNo0601Part);
            if (!Equip_IsEquipped(cur)) {
                if (v < hp) Rgb(c, g_StatUpColor.v);
                else if (hp < v) Rgb(c, g_StatDownColor.v);
            }
            EquipMenu_DrawNumber(s, &q, v, c.v);
        }
    }
    Layout_Draw(&s->l50);
    {
    const char *name = g_EquipMenuSharCsr00Part;
    if (!EquipMenu_IsSecondListSelected(s)) name = g_EquipMenuCsl01Part;
    Point r(0.0f, 0.0f);
    Layout_GetPartPos(&s->l50, Layout_FindPart(&s->l50, name), &r);
    Color rc = Layout_GetPartColorNamed(&s->l50, name);
    s->f880.SetPos(r);
    s->f880.SetC(rc);
    MenuIndicator_Draw(&s->f880);
    Color bc = Layout_GetPartColorNamed(&s->l50, g_EquipMenuScrollbarPart);
    ScrollBar_SetAlphaFromColor(&s->f930, bc.v);
    ScrollBar_Draw(&s->f930);
    }
    for (int i = 0; i < 5; i++) s->sB0[i].Draw();
    for (int i = 0; i < 2; i++) {
        s->s240[i].Draw();
        s->s2E0[i].Draw();
    }
    for (int i = 0; i < 2; i++) s->s380[i].Draw();
    for (int i = 0; i < 6; i++) {
        s->s420[i].Draw();
        s->s600[i].Draw();
    }
    for (int i = 0; i < 2; i++) s->s7E0[i].Draw();
    PopupDialog_Draw(s->f9C0);
}
