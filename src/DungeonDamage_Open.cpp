#include "game/funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int DungeonDamage_Ctor(int);
int DungeonDamage_LoadAssets(int);
int Mob_SetFrame(int, int);
int Mob_SetPartImage(int, int, int, int);
extern int D_089BBC60;
extern int g_DungeonDamage;

void DungeonDamage_Open(void)
{
    int temp_v0;
    int var_s1;

    LayoutRes_Load(&D_089BBC60, 0x3F, (void *)(5));
    Mob_SetFrame(LayoutRes_Get(0x3F, 1), 0x19);
    var_s1 = 0;
    temp_v0 = (int)(Mem_New(0x140));
    if (temp_v0 != 0) {
        DungeonDamage_Ctor(temp_v0);
        var_s1 = temp_v0;
    }
    g_DungeonDamage = var_s1;
    DungeonDamage_LoadAssets(var_s1);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 0, 0, -1);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 1, 0, -1);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 2, 0, -1);
    Mob_SetPartImage(LayoutRes_Get(0x3F, 1), 3, 0, -1);
}

#ifdef __cplusplus
}
#endif
