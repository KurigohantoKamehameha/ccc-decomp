#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle_hud.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void BattleHud_PlayVs(BattleHud *arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_v0;

    temp_v0 = (s32)Battle_Get();
    if ((temp_v0 != 0) && ((temp_a0 = M2C_FIELD(temp_v0, s32 *, 0x400), (temp_a0 == 0)) || (temp_a0 == 4) || (temp_a0 == 5) || (temp_a0 == 7) || (temp_a0 == 8) || (temp_a0 == 0xA))) {
        arg0->vsStep = arg1;
        if (arg1 != -1) {
            Layout_PlayMotion(((void *)((char *)&arg0->vsLayout)), arg1, 1, 0);
        }
    }
}

#ifdef __cplusplus
}
#endif
