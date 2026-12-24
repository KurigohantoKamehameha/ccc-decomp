typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 BattleMotion_IsLoop(s32);
M2C_UNK BattleUnit_PlayMotion(void *, s32, M2C_UNK);
s32 Model_IsMotionDone(s32);

void BattleUnit_UpdateIdleMotion(void *unit)
{
    s32 temp_a0;
    s32 temp_s2;
    s32 var_s1;

    temp_s2 = M2C_FIELD(unit, s32 *, 0x9C);
    var_s1 = temp_s2;
    if ((BattleMotion_IsLoop(var_s1) == 0) && (Model_IsMotionDone(M2C_FIELD(unit, s32 *, 0) + 0x3F0) != 0)) {
        temp_a0 = M2C_FIELD(unit, s32 *, 0x50);
        switch (temp_a0) {
        case 6:
            var_s1 = 0x3F0;
            break;
        case 34:
            var_s1 = 0x5E7;
            break;
        }
    }
    if (temp_s2 != var_s1) {
        BattleUnit_PlayMotion(unit, var_s1, 0);
    }
}

#ifdef __cplusplus
}
#endif
