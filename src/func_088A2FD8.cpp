typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Layout_PlayMotion(s32, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK Layout_ClearFlags(s32, s32);
extern s32 D_089BB8A4;
extern s32 D_08A29338;

void func_088A2FD8(s32 arg0) {
    s32 temp_s1;
    u32 var_a2;
    void *var_a1;

    temp_s1 = arg0 + 0x50;
    Layout_ClearFlags(temp_s1, D_08A29338);
    Layout_PlayMotion(temp_s1, 0xC, 1, 0);
    var_a2 = 0;
    var_a1 = arg0 + 0xB0;
    do {
        M2C_FIELD(var_a1, s32 *, 0x34) = (s32) (M2C_FIELD(var_a1, s32 *, 0x34) & ~D_089BB8A4);
        var_a2 += 1;
        var_a1 += 0x50;
    } while (var_a2 < 3U);
}

#ifdef __cplusplus
}
#endif
