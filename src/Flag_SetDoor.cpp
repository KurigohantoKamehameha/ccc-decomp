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
s32 Area_GetFloor(s32);

void Flag_SetDoor(s32 arg0, M2C_UNK enabled)
{
    s32 var_s1;

    if (g_GameState.area != 0x6E) {
        var_s1 = (Area_GetFloor(g_GameState.area) * 0xA) + arg0 + 0x12D6;
    } else {
        var_s1 = arg0 + 0x13EA;
    }
    Flag_Set(var_s1, enabled);
}

#ifdef __cplusplus
}
#endif
