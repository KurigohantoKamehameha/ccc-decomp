#include "game/dungeon_damage_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"
#include "game/dungeon_damage_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int D_089BBC60;

void DungeonDamage_Open(void)
{
    int temp_v0;
    int var_s1;

    LayoutRes_Load((const char *)&D_089BBC60, 0x3F, (void *)(5));
    Mob_SetFrame(LayoutRes_Get(0x3F, 1), 0x19);
    var_s1 = 0;
    temp_v0 = (int)(Mem_New(0x140));
    if (temp_v0 != 0) {
        DungeonDamage_Ctor((void *)temp_v0);
        var_s1 = temp_v0;
    }
    g_DungeonDamage = (DungeonDamage *)var_s1;
    DungeonDamage_LoadAssets((DungeonDamage *)var_s1);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 0, 0, -1);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 1, 0, -1);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 2, 0, -1);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 3, 0, -1);
}

#ifdef __cplusplus
}
#endif
