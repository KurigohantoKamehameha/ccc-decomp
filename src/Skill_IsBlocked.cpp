#include "game/funcs.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
extern s32 g_BlockedSkills;

s32 Skill_IsBlocked(s32 arg0)
{
    s32 *var_a0;
    u32 var_a1;

    if (Flag_Get(0x3D) != 0) {
        var_a1 = 0;
        var_a0 = &g_BlockedSkills;
loop_2:
        var_a1 += 1;
        if (arg0 != *var_a0) {
            var_a0 += 1;
            if (var_a1 >= 6U) {

                return 0;
            }
            goto loop_2;
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
