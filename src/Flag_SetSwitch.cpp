#include "game/funcs.h"
#include "game/save.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 Area_GetSaveIndex(s32);

void Flag_SetSwitch(s32 arg0, s32 enabled)
{
    s32 var_a0;

    var_a0 = (Area_GetSaveIndex(g_GameState.area) * 0xA) + arg0 + 0x1240;
    if (g_GameState.area == 0x6E) {
        var_a0 = arg0 + 0x12BF;
    }
    Flag_Set(var_a0, enabled);
}

#ifdef __cplusplus
}
#endif
