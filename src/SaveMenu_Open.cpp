#include "game/mem_funcs.h"
#include "game/save_menu_funcs.h"

struct P2 {
    int a, b;
};
struct T;
extern "C" T *g_SaveMenu;
extern "C" P2 g_SaveMenuText;

bool SaveMenu_Open(int kind, int first, int second)
{
    if (!g_SaveMenu) {
        T *r = 0;
        T *p = (T *)Mem_New(0x2C0);
        if (p) {
            SaveMenu_Ctor((SaveMenu *)p, kind, first, second);
            r = p;
        }
        g_SaveMenu = r;
        g_SaveMenuText.a = 0;
        g_SaveMenuText.b = 0;
    }
    return g_SaveMenu != 0;
}
