#include "game/layout_set_funcs.h"
#include "game/main_menu_funcs.h"

extern "C" {
struct P {
    char p[0x10];
    int priority;
};

struct G {
    char p[0x49C];
    unsigned char equipRequested;
};
extern struct G g_MainMenu;

int MainMenu_DrawCallback(int z, void *p)
{
    struct G *g;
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
