#include "game/layout.h"
#include "game/item_menu.h"
struct PMF { int off; void *fn; };
struct __attribute__((aligned(16))) P2 { float x, y; P2() {} P2(float a, float b) { x = a; y = b; } };


struct Bar { char p[0x80]; bool f80; char q[0x1B]; };

extern "C" {
int ItemMenu_CountItems(ItemMenu *);
int ItemMenu_CountEquips(ItemMenu *);
bool MenuInput_IsCrossPressed(bool);
bool MenuInput_IsLeftRightShoulderPressed(int);
bool MenuInput_IsSquarePressed(int);
extern const PMF ItemMenu_UpdateClose_method;
void ItemMenu_SetState(void *, const PMF &, bool);
void ItemMenu_SetParam(void *, const ItemMenuParams *);
void Se_Play(int);
extern const char *g_ItemMenuShar32x32CsrPart, *g_ItemMenuItemTab00Part, *g_ItemMenuItemTtl02Part;
void Layout_SetPartNamed(void *, const char *, int);
void ScrollBar_SaveState(void *);
void ScrollBar_SwapState(void *);
void ScrollBar_SetupEx(void *, float, float, int, int, float, bool, int);
void MenuInput_ScrollList(int *, int *, int, int);
int ListCursor_Update(ListCursor *, int, int, bool *);
void ScrollBar_ToTop(void *);
void ScrollBar_ScrollDown(void *, bool);
void ScrollBar_ToEnd(void *);
void ScrollBar_ScrollUp(void *, bool);
void Layout_SetPartOffsetNamed(void *, const char *, P2 *);
}
inline int Count(ItemMenu *s) { return s->fABC == 0 ? ItemMenu_CountItems(s) : ItemMenu_CountEquips(s); }
inline int Min(int a, int b) { return a < b ? a : b; }
extern "C" void ItemMenu_UpdateMain(ItemMenu *s)
{
    int n = Count(s);
    ItemMenuParams t = s->params;
    if (MenuInput_IsCrossPressed(true))
        ItemMenu_SetState(((char *)&s->state), ItemMenu_UpdateClose_method, false);
    else if (MenuInput_IsLeftRightShoulderPressed(0)) {
        Se_Play(15);
        s->fABC = s->fABC == 0;
        Layout_SetPartNamed(((char *)&s->layout), g_ItemMenuItemTab00Part, s->fABC == 0 ? 0x1350008 : 0x1350009);
        Layout_SetPartNamed(((char *)&s->layout), g_ItemMenuItemTtl02Part, s->fABC == 0 ? 0x135000C : 0x135000D);
        if (!s->scrollBar.hasSaved) {
            ScrollBar_SaveState(((Bar *)&s->scrollBar));
            int c = Count(s);
            ScrollBar_SetupEx(((Bar *)&s->scrollBar), 126.0f, (float)c * 21.0f, 0xFFBA8914, 0xFF211803, (float)c, 1, 14);
        } else
            ScrollBar_SwapState(((Bar *)&s->scrollBar));
    } else if (MenuInput_IsSquarePressed(0)) {
        s->fAC0 = s->fAC0 == 0;
        Se_Play(0x1F);
    } else {
        int vis = Min(n, 6);
        if (n < 6) {
            int x = s->fABC == 0 ? t.f0 : t.f8;
            int y = s->fABC == 0 ? t.f4 : t.fC;
            MenuInput_ScrollList(&x, &y, n, vis);
            if (s->fABC == 0) {
                t.f0 = x;
                t.f4 = y;
            } else {
                t.f8 = x;
                t.fC = y;
            }
        } else if (s->fABC == 0) {
            bool dir = false;
            int r = ListCursor_Update(&s->cursor, n, vis, &dir);
            if (r) {
                t.f0 = s->cursor.index - s->cursor.row;
                t.f4 = s->cursor.row;
                if (r == 2) {
                    if (dir)
                        ScrollBar_ToTop(((Bar *)&s->scrollBar));
                    else
                        ScrollBar_ScrollDown(((Bar *)&s->scrollBar), true);
                } else if (r == 1) {
                    if (dir)
                        ScrollBar_ToEnd(((Bar *)&s->scrollBar));
                    else
                        ScrollBar_ScrollUp(((Bar *)&s->scrollBar), true);
                }
            }
        } else {
            bool dir = false;
            int r = ListCursor_Update(&s->cursor2, n, vis, &dir);
            if (r) {
                t.f8 = s->cursor2.index - s->cursor2.row;
                t.fC = s->cursor2.row;
                if (r == 2) {
                    if (dir)
                        ScrollBar_ToTop(((Bar *)&s->scrollBar));
                    else
                        ScrollBar_ScrollDown(((Bar *)&s->scrollBar), true);
                } else if (r == 1) {
                    if (dir)
                        ScrollBar_ToEnd(((Bar *)&s->scrollBar));
                    else
                        ScrollBar_ScrollUp(((Bar *)&s->scrollBar), true);
                }
            }
        }
    }
    int row = s->fABC == 0 ? t.f4 : t.fC;
    P2 pos(0.0f, (float)row * 21.0f);
    Layout_SetPartOffsetNamed(((char *)&s->layout), g_ItemMenuShar32x32CsrPart, &pos);
    ItemMenu_SetParam(((char *)&s->state), &t);
}
