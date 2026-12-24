#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle_hud.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif

void BattleHud_DrawRecovery(BattleHud *arg0) {
    s32 var_s0;
    s32 var_s2;
    void *var_s1;

    var_s2 = 0;
    var_s1 = arg0;
    var_s0 = ((void *)((char *)arg0->recoveryLayouts));
    do {
        if (M2C_FIELD(var_s1, u8 *, 0x78C) != 0) {
            Layout_Draw(var_s0);
        }
        var_s2 += 1;
        var_s1 = (void *)((s8 *)var_s1 + 0x20);
        var_s0 += 0x60;
    } while (var_s2 < 2);
}

#ifdef __cplusplus
}
#endif
