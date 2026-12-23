#include "game/layout.h"

struct Shop {
    char pad0[0x50];
    Layout widget; char padB0[0x4];
    int fB4;
    int fB8;
    int fBC;
    int fC0;
    int fC4;
};
extern "C" Shop *g_DungeonMenu;
extern "C" int Task_SetEnabled(Shop *, int);
extern "C" void MenuIndicator_Init(void *);
extern "C" void func_088B8848(Layout *, int);
extern "C" void func_088B81F8(Layout *, int);

extern "C" int DungeonMenu_Show(void)
{
    if (!g_DungeonMenu) return 0;
    Task_SetEnabled(g_DungeonMenu, 1);
    int r = 1;
    g_DungeonMenu->fB4 = 0;
    g_DungeonMenu->fC0 = g_DungeonMenu->fBC = r;
    g_DungeonMenu->fC4 = 0;
    MenuIndicator_Init(&g_DungeonMenu->widget);
    func_088B8848(&g_DungeonMenu->widget, 0xB);
    func_088B81F8(&g_DungeonMenu->widget, 1);
    return r;
}
