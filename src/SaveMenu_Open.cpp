#include "game/mem_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/save_menu_globals.h"

bool SaveMenu_Open(int kind, int first, int second)
{
    if (!g_SaveMenu) {
        SaveMenu *r = 0;
        SaveMenu *p = (SaveMenu *)Mem_New(0x2C0);
        if (p) {
            SaveMenu_Ctor(p, kind, first, second);
            r = p;
        }
        g_SaveMenu = r;
        g_SaveMenuText.data = 0;
        g_SaveMenuText.size = 0;
    }
    return g_SaveMenu != 0;
}
