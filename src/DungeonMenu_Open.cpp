#include "game/dungeon_menu.h"
#include "game/dungeon_menu_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/dungeon_menu_globals.h"

extern "C" {
extern const char D_089BBA68[1];

void DungeonMenu_Open(void)
{
    float pos[4];
    DungeonMenu *result;
    DungeonMenu *s;
    pos[0] = 240.0f;
    pos[1] = 136.0f;
    pos[2] = 0;
    LayoutRes_Load(D_089BBA68, 0x31, (void *)1);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(0x31, 1), (const Vec3A *)pos);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(0x31, 1), 25);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(0x31, 1), 5);
    result = 0;
    s = (DungeonMenu *)Mem_New(sizeof(DungeonMenu));
    if (s) {
        DungeonMenu_Ctor(s);
        result = s;
    }
    g_DungeonMenu = result;
    DungeonMenu_SetupMob(result);
}
}
