#include "game/item_menu_funcs.h"
#include "game/mem_funcs.h"

struct T;

struct P2 {
    int a, b;
};

extern "C" T *g_ItemMenu;
extern "C" P2 g_ItemMenuText;
extern "C" void ItemMenu_Ctor(T *);

bool ItemMenu_Open(void)
{
    if (!g_ItemMenu) {
        T *r = 0;
        T *p = (T *)Mem_New(0xAD0);
        if (p) {
            ItemMenu_Ctor(p);
            r = p;
        }
        g_ItemMenu = r;
        g_ItemMenuText.a = 0;
        g_ItemMenuText.b = 0;
    }
    return g_ItemMenu != 0;
}
