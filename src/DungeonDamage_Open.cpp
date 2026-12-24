#include "game/funcs.h"
typedef int s32;
typedef unsigned int u32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef long long s64;
typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK DungeonDamage_Ctor(s32);
M2C_UNK DungeonDamage_LoadAssets(s32);
M2C_UNK Mob_SetFrame(s32, M2C_UNK);
M2C_UNK Mob_SetPartImage(s32, M2C_UNK, M2C_UNK, M2C_UNK);
extern M2C_UNK D_089BBC60;
extern s32 g_DungeonDamage;

void DungeonDamage_Open(void)
{
    s32 temp_v0;
    s32 var_s1;

    LayoutRes_Load(&D_089BBC60, 0x3F, (void *)(5));
    Mob_SetFrame(LayoutRes_Get(0x3F, 1), 0x19);
    var_s1 = 0;
    temp_v0 = (s32)(Mem_New(0x140));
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
