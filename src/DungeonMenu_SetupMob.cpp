#include "game/dungeon_menu.h"
#include "game/dungeon_menu_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/task_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
struct DungeonMenuMob {
    int flags;
    int layout;
    char p[0x14];
    int *packs;
};

extern const char D_089BBA8C[1], D_089BBA94[1], D_089BBA9C[1], D_089BBAA8[1], D_089BBAB0[1], D_089BBABC[1],
    D_089BBAC8[1], D_089BBAD4[1], D_089BBAE0[1];
extern void *g_RootTask;

void DungeonMenu_SetupMob(DungeonMenu *dungeonMenu)
{
    dungeonMenu->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x31, 1), -1, 0, 0);
    *((DungeonMenuMob *)dungeonMenu->mob)->packs = 0x14;
    LayoutMob_SetLayer((Mob *)((DungeonMenuMob *)dungeonMenu->mob), 1);
    const char *names[9] = {
        D_089BBA8C, D_089BBA94, D_089BBA9C, D_089BBAA8, D_089BBAB0, D_089BBABC, D_089BBAC8, D_089BBAD4, D_089BBAE0};
    int tex[9] = {0x1340044, 0x134000C, 0x134000C, 0x1090001, 0x1340011, 0x1090000, 0x134000C, 0x1340016, 0x1090020};
    for (int i = 0; i < 9; i++) {
        int part = Mob_FindPart((Script *)(((DungeonMenuMob *)dungeonMenu->mob)->layout), names[i]);
        if (part != -1) {
            Mob_SetPartFrame((Script *)(((DungeonMenuMob *)dungeonMenu->mob)->layout), part, tex[i] >> 16);
            Mob_SetPartImage((Script *)(((DungeonMenuMob *)dungeonMenu->mob)->layout), part, 0, tex[i]);
        }
    }
    LayoutMob_ShowPartNamed((Mob *)((DungeonMenuMob *)dungeonMenu->mob), (int)D_089BBAE0, 0);
    LayoutMob_ShowPartNamed((Mob *)((DungeonMenuMob *)dungeonMenu->mob), (int)D_089BBA8C, 0);
    LayoutMob_ShowPartNamed((Mob *)((DungeonMenuMob *)dungeonMenu->mob), (int)D_089BBAD4, 0);
    Task_AddChild((Task *)g_RootTask, (Task *)dungeonMenu);
    Task_SetPriority((Task *)dungeonMenu, 7);
    Task_SetEnabled((Task *)dungeonMenu, 0);
}
}
