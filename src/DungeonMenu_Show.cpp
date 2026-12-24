#include "game/layout.h"

struct Shop {
    char pad0[0x50];
    Layout widget; char padB0[0x4];
    int step;
    int listStep;
    int tab;
    int helpMode;
    int tabCursor;
};
extern "C" Shop *g_DungeonMenu;
extern "C" int Task_SetEnabled(Shop *, int);
extern "C" void MenuIndicator_Init(void *);
extern "C" void Layout_SetPriority(Layout *, int);
extern "C" void Layout_SetLayer(Layout *, int);

extern "C" int DungeonMenu_Show(void)
{
    if (!g_DungeonMenu) return 0;
    Task_SetEnabled(g_DungeonMenu, 1);
    int r = 1;
    g_DungeonMenu->step = 0;
    g_DungeonMenu->helpMode = g_DungeonMenu->tab = r;
    g_DungeonMenu->tabCursor = 0;
    MenuIndicator_Init(&g_DungeonMenu->widget);
    Layout_SetPriority(&g_DungeonMenu->widget, 0xB);
    Layout_SetLayer(&g_DungeonMenu->widget, 1);
    return r;
}
