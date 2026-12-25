#include "game/mem_funcs.h"
#include "game/option_menu_funcs.h"

struct P2 {
    int a, b;
};
struct T;
extern "C" T *g_OptionMenu;
extern "C" P2 g_OptionMenuText;

bool OptionMenu_Open(int a)
{
    if (!g_OptionMenu) {
        T *r = 0;
        T *p = (T *)Mem_New(0x900);
        if (p) {
            OptionMenu_Ctor((OptionMenu *)p, a);
            r = p;
        }
        g_OptionMenu = r;
        g_OptionMenuText.a = 0;
        g_OptionMenuText.b = 0;
    }
    return g_OptionMenu != 0;
}
