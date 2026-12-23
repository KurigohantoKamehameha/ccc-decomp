typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 Battle_StepCmdRollTimer(void *arg0) {
    s32 temp_a1;

    temp_a1 = M2C_FIELD(arg0, s32 *, 0x440) + 1;
    M2C_FIELD(arg0, s32 *, 0x440) = temp_a1;
    if (temp_a1 >= M2C_FIELD(arg0, s32 *, 0x444)) {
        M2C_FIELD(arg0, s32 *, 0x440) = 0;
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
