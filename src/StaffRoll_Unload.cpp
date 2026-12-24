#include "game/funcs.h"
#include "game/protos.h"
#include "game/staff_roll.h"
typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Effect_Delete(s32);
s32 EffectSystem_IsOpen();
M2C_UNK EffectSystem_Close();
M2C_UNK EffectSystem_RemovePack(s32);
M2C_UNK StaffRoll_SetState(void *, M2C_UNK *, M2C_UNK);
extern M2C_UNK StaffRoll_ReleasePack_method;
extern s32 g_StaffRollEffectPack;

void StaffRoll_Unload(StaffRoll *arg0) {
    s32 temp_a0;
    u32 var_s3;
    void *var_s2;

    Layout_Release(((void *)((char *)&arg0->layoutB0)));
    Layout_Release(((void *)((char *)&arg0->layout)));
    if (EffectSystem_IsOpen() != 0) {
        EffectSystem_Close();
    }
    var_s3 = 0;
    var_s2 = arg0;
    do {
        temp_a0 = M2C_FIELD(var_s2, s32 *, 0x130);
        if (temp_a0 != 0) {
            Effect_Delete(temp_a0);
            M2C_FIELD(var_s2, s32 *, 0x130) = 0;
        }
        var_s3 += 1;
        var_s2 = (void *)((s8 *)var_s2 + 4);
    } while (var_s3 < 7U);
    if (g_StaffRollEffectPack != 0) {
        EffectSystem_RemovePack(g_StaffRollEffectPack);
        File_Free(g_StaffRollEffectPack);
    }
    TexBank_Free(0x198);
    TexBank_Free(0x197);
    TexBank_Free(0x196);
    ResTable_Remove(0x445);
    LayoutRes_Unload(0x449);
    LayoutRes_Unload(0x446);
    StaffRoll_SetState(((void *)((char *)&arg0->state)), &StaffRoll_ReleasePack_method, 0);
}

#ifdef __cplusplus
}
#endif
