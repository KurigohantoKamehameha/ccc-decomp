#include "game/layout.h"

struct __attribute__((aligned(16))) P2 { float x, y; P2() {}  P2(float a, float b) { x = a; y = b; } };
union Color { struct { unsigned char r, g, b, a; }; int v; };
struct Surface { P2 pos; char p[0x10]; int col; int layer, priority, image, f30, flags, enabled; char q[0x14];
    void SetAlpha(int c) { int v = col; col = (((c >> 24) & 0xFF) << 24) | (((v >> 16) & 0xFF) << 16) | (((v >> 8) & 0xFF) << 8) | (v & 0xFF); } };
struct PMF { int off; void *fn; };
struct Data { int a, b, c, d, e, f; unsigned char g; Data(const Data &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g) {} };
struct Pair { Surface a, b; };
struct Ind { char p[0x24]; int n; char q[0x18]; P2 pos; void SetPos(P2 v) { pos = v; } void SetColor(Color c); };
struct S { char p[0x50]; char l50[0x7E0]; Pair pair[2]; Ind ind; char pad[0x30]; char scrollBar[0x9C]; char state[0x14]; Data d; int tab, helpTab; unsigned char finished; };
extern "C" {
void ItemMenu_CallState(void *, S *);
bool ItemMenu_IsState(void *, const PMF &);
extern const PMF ItemMenu_UpdateOpen_method, ItemMenu_UpdateMain_method, ItemMenu_UpdateClose_method;
void Layout_Update(void *);
void MenuIndicator_Update(void *);
extern const char *g_ItemMenuSharCsr00Part, *g_ItemMenuCodeIcon01Part, *g_ItemMenuSharColonPart, *g_ItemMenuShar32x3206Part;
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, P2 *);
Color Layout_GetPartColorNamed(void *, const char *);
P2 func_089986A8(const P2 &, const P2 &);
void Layout_SetPartAlpha(void *, int, Color);
void ScrollBar_SetAlphaFromColor(void *, int);
void ScrollBar_SetPos(void *, P2 *);
void ScrollBar_Update(void *);
void ItemMenu_Close(void);
}
inline P2 operator+(const P2 &a, const P2 &b) { return func_089986A8(a, b); }
inline void Ind::SetColor(Color c) { for (int i = 0; i < n; i++) Layout_SetPartAlpha(this, i, c); }
extern "C" void ItemMenu_Update(S *s)
{
    ItemMenu_CallState(s->state, s);
    if (ItemMenu_IsState(s->state, ItemMenu_UpdateOpen_method) || ItemMenu_IsState(s->state, ItemMenu_UpdateMain_method) || ItemMenu_IsState(s->state, ItemMenu_UpdateClose_method))
        Layout_Update(s->l50);
    MenuIndicator_Update(&s->ind);
    P2 out;
    P2 pos(0.0f, 0.0f);
    Layout_GetPartPos(s->l50, Layout_FindPart(s->l50, g_ItemMenuSharCsr00Part), &pos);
    Color c = Layout_GetPartColorNamed(s->l50, g_ItemMenuSharCsr00Part);
    Data t = s->d;
    int row = s->tab == 0 ? t.b : t.d;
    P2 off(-1.0f, (float)row * 21.0f);
    P2 at = func_089986A8(pos, off);
    out = at;
    s->ind.pos = out;
    {
        P2 z;
    }
    s->ind.SetColor(c);
    P2 p1(0.0f, 0.0f);
    Layout_GetPartPos(s->l50, Layout_FindPart(s->l50, g_ItemMenuCodeIcon01Part), &p1);
    Color c1 = Layout_GetPartColorNamed(s->l50, g_ItemMenuCodeIcon01Part);
    P2 p2(0.0f, 0.0f);
    Layout_GetPartPos(s->l50, Layout_FindPart(s->l50, g_ItemMenuSharColonPart), &p2);
    Color c2 = Layout_GetPartColorNamed(s->l50, g_ItemMenuSharColonPart);
    for (int i = 0; i < 2; i++) {
        s->pair[i].a.pos = p1;
        p1.y += 21.0f;
        s->pair[i].a.SetAlpha(c1.v);
        s->pair[i].b.pos = p2;
        p2.y += 21.0f;
        s->pair[i].b.SetAlpha(c2.v);
    }
    Color c3 = Layout_GetPartColorNamed(s->l50, g_ItemMenuShar32x3206Part);
    ScrollBar_SetAlphaFromColor(s->scrollBar, c3.v);
    P2 p3(0.0f, 0.0f);
    Layout_GetPartPos(s->l50, Layout_FindPart(s->l50, g_ItemMenuShar32x3206Part), &p3);
    ScrollBar_SetPos(s->scrollBar, &p3);
    ScrollBar_Update(s->scrollBar);
    if (s->finished == 1)
        ItemMenu_Close();
}
