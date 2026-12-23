typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK GameCamera_SetRoll(f32, void *);
f32 GameCamera_GetRoll(void *);

void GameCamera_StepRoll(void *arg0) {
    s32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x548);
    if (temp_a0 > 0) {
        M2C_FIELD(arg0, s32 *, 0x548) = (s32) (temp_a0 - 1);
        GameCamera_SetRoll(GameCamera_GetRoll(arg0) + M2C_FIELD(arg0, f32 *, 0x544), arg0);
    }
}

#ifdef __cplusplus
}
#endif
