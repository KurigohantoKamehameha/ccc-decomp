#include "game/layout.h"

struct PMF { int off; void *fn; };
struct __attribute__((aligned(16))) P2 { float x, y; P2() {} P2(float a, float b) { x = a; y = b; } };
struct Data { int a, b, c, d, e, f; bool g; Data(const Data &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g) {} };
struct Scroll { int pos, top, f8; };
struct Bar { char p[0x80]; bool f80; char q[0x1B]; };
struct S { char p[0x50]; char l50[0x980]; Scroll s9D0, s9DC; char p9E8[8]; Bar bar; char fA8C[0x14]; Data d; int fABC, fAC0; };
extern "C" {
int ItemMenu_CountItems(S *);
int ItemMenu_CountEquips(S *);
bool MenuInput_IsCrossPressed(bool);
bool MenuInput_IsLeftRightShoulderPressed(int);
bool MenuInput_IsSquarePressed(int);
extern const PMF ItemMenu_UpdateClose_method;
void ItemMenu_SetState(void *, const PMF &, bool);
void ItemMenu_SetParam(void *, const Data *);
void Se_Play(int);
extern const char *g_ItemMenuShar32x32CsrPart, *g_ItemMenuItemTab00Part, *g_ItemMenuItemTtl02Part;
void Layout_SetPartNamed(void *, const char *, int);
void ScrollBar_SaveState(void *);
void ScrollBar_SwapState(void *);
void ScrollBar_SetupEx(void *, float, float, int, int, float, bool, int);
void MenuInput_ScrollList(int *, int *, int, int);
int ListCursor_Update(Scroll *, int, int, bool *);
void ScrollBar_ToTop(void *);
void ScrollBar_ScrollDown(void *, bool);
void ScrollBar_ToEnd(void *);
void ScrollBar_ScrollUp(void *, bool);
void Layout_SetPartOffsetNamed(void *, const char *, P2 *);
}
inline int Count(S *s) { return s->fABC == 0 ? ItemMenu_CountItems(s) : ItemMenu_CountEquips(s); }
inline int Min(int a, int b) { return a < b ? a : b; }
extern "C" void ItemMenu_UpdateMain(S *s)
{
    int n = Count(s);
    Data t = s->d;
    if (MenuInput_IsCrossPressed(true))
        ItemMenu_SetState(s->fA8C, ItemMenu_UpdateClose_method, false);
    else if (MenuInput_IsLeftRightShoulderPressed(0)) {
        Se_Play(15);
        s->fABC = s->fABC == 0;
        Layout_SetPartNamed(s->l50, g_ItemMenuItemTab00Part, s->fABC == 0 ? 0x1350008 : 0x1350009);
        Layout_SetPartNamed(s->l50, g_ItemMenuItemTtl02Part, s->fABC == 0 ? 0x135000C : 0x135000D);
        if (!s->bar.f80) {
            ScrollBar_SaveState(&s->bar);
            int c = Count(s);
            ScrollBar_SetupEx(&s->bar, 126.0f, (float)c * 21.0f, 0xFFBA8914, 0xFF211803, (float)c, 1, 14);
        } else
            ScrollBar_SwapState(&s->bar);
    } else if (MenuInput_IsSquarePressed(0)) {
        s->fAC0 = s->fAC0 == 0;
        Se_Play(0x1F);
    } else {
        int vis = Min(n, 6);
        if (n < 6) {
            int x = s->fABC == 0 ? t.a : t.c;
            int y = s->fABC == 0 ? t.b : t.d;
            MenuInput_ScrollList(&x, &y, n, vis);
            if (s->fABC == 0) {
                t.a = x;
                t.b = y;
            } else {
                t.c = x;
                t.d = y;
            }
        } else if (s->fABC == 0) {
            bool dir = false;
            int r = ListCursor_Update(&s->s9D0, n, vis, &dir);
            if (r) {
                t.a = s->s9D0.pos - s->s9D0.top;
                t.b = s->s9D0.top;
                if (r == 2) {
                    if (dir)
                        ScrollBar_ToTop(&s->bar);
                    else
                        ScrollBar_ScrollDown(&s->bar, true);
                } else if (r == 1) {
                    if (dir)
                        ScrollBar_ToEnd(&s->bar);
                    else
                        ScrollBar_ScrollUp(&s->bar, true);
                }
            }
        } else {
            bool dir = false;
            int r = ListCursor_Update(&s->s9DC, n, vis, &dir);
            if (r) {
                t.c = s->s9DC.pos - s->s9DC.top;
                t.d = s->s9DC.top;
                if (r == 2) {
                    if (dir)
                        ScrollBar_ToTop(&s->bar);
                    else
                        ScrollBar_ScrollDown(&s->bar, true);
                } else if (r == 1) {
                    if (dir)
                        ScrollBar_ToEnd(&s->bar);
                    else
                        ScrollBar_ScrollUp(&s->bar, true);
                }
            }
        }
    }
    int row = s->fABC == 0 ? t.b : t.d;
    P2 pos(0.0f, (float)row * 21.0f);
    Layout_SetPartOffsetNamed(s->l50, g_ItemMenuShar32x32CsrPart, &pos);
    ItemMenu_SetParam(s->fA8C, &t);
}
