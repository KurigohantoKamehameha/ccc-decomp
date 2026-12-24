#include "game/layout_set_funcs.h"
#include "game/main_menu_funcs.h"
#include "game/main_menu_globals.h"

extern "C" {
struct P {
    char p[0x10];
    int priority;
};

int MainMenu_DrawCallback(int z, void *p)
{
    MainMenu *g;
    if (!((P *)p))
        return -1;
    g = &g_MainMenu;
    if (g->equipRequested == 1) {
        LayoutSet_SetPriority((Layout *)g, ((P *)p)->priority);
        MainMenu_DrawWidgets((Layout *)g);
    }
    return 0;
}
}
