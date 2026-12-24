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
inline int Count(ItemMenu *s) { return s->tab == 0 ? ItemMenu_CountItems(s) : ItemMenu_CountEquips(s); }
inline int Min(int a, int b) { return a < b ? a : b; }
extern "C" void ItemMenu_UpdateMain(ItemMenu *menu)
{
    int n = Count(menu);
    ItemMenuParams t = menu->params;
    if (MenuInput_IsCrossPressed(true))
        ItemMenu_SetState(((char *)&menu->state), ItemMenu_UpdateClose_method, false);
    else if (MenuInput_IsLeftRightShoulderPressed(0)) {
        Se_Play(15);
        menu->tab = menu->tab == 0;
        Layout_SetPartNamed(((char *)&menu->layout), g_ItemMenuItemTab00Part, menu->tab == 0 ? 0x1350008 : 0x1350009);
        Layout_SetPartNamed(((char *)&menu->layout), g_ItemMenuItemTtl02Part, menu->tab == 0 ? 0x135000C : 0x135000D);
        if (!menu->scrollBar.hasSaved) {
            ScrollBar_SaveState(((Bar *)&menu->scrollBar));
            int c = Count(menu);
            ScrollBar_SetupEx(((Bar *)&menu->scrollBar), 126.0f, (float)c * 21.0f, 0xFFBA8914, 0xFF211803, (float)c, 1, 14);
        } else
            ScrollBar_SwapState(((Bar *)&menu->scrollBar));
    } else if (MenuInput_IsSquarePressed(0)) {
        menu->helpTab = menu->helpTab == 0;
        Se_Play(0x1F);
    } else {
        int vis = Min(n, 6);
        if (n < 6) {
            int x = menu->tab == 0 ? t.itemScroll : t.equipScroll;
            int y = menu->tab == 0 ? t.itemRow : t.equipRow;
            MenuInput_ScrollList(&x, &y, n, vis);
            if (menu->tab == 0) {
                t.itemScroll = x;
                t.itemRow = y;
            } else {
                t.equipScroll = x;
                t.equipRow = y;
            }
        } else if (menu->tab == 0) {
            bool dir = false;
            int r = ListCursor_Update(&menu->itemCursor, n, vis, &dir);
            if (r) {
                t.itemScroll = menu->itemCursor.index - menu->itemCursor.row;
                t.itemRow = menu->itemCursor.row;
                if (r == 2) {
                    if (dir)
                        ScrollBar_ToTop(((Bar *)&menu->scrollBar));
                    else
                        ScrollBar_ScrollDown(((Bar *)&menu->scrollBar), true);
                } else if (r == 1) {
                    if (dir)
                        ScrollBar_ToEnd(((Bar *)&menu->scrollBar));
                    else
                        ScrollBar_ScrollUp(((Bar *)&menu->scrollBar), true);
                }
            }
        } else {
            bool dir = false;
            int r = ListCursor_Update(&menu->equipCursor, n, vis, &dir);
            if (r) {
                t.equipScroll = menu->equipCursor.index - menu->equipCursor.row;
                t.equipRow = menu->equipCursor.row;
                if (r == 2) {
                    if (dir)
                        ScrollBar_ToTop(((Bar *)&menu->scrollBar));
                    else
                        ScrollBar_ScrollDown(((Bar *)&menu->scrollBar), true);
                } else if (r == 1) {
                    if (dir)
                        ScrollBar_ToEnd(((Bar *)&menu->scrollBar));
                    else
                        ScrollBar_ScrollUp(((Bar *)&menu->scrollBar), true);
                }
            }
        }
    }
    int row = menu->tab == 0 ? t.itemRow : t.equipRow;
    P2 pos(0.0f, (float)row * 21.0f);
    Layout_SetPartOffsetNamed(((char *)&menu->layout), g_ItemMenuShar32x32CsrPart, &pos);
    ItemMenu_SetParam(((char *)&menu->state), &t);
}
