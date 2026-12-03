typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 func_088E4048(M2C_UNK, M2C_UNK);
s32 func_088E4118(s32);
M2C_UNK func_088E418C(s32);
extern s32 g_FieldObjLists;
extern s32 D_08B65668;

s32 func_088DB614(void) {
    s32 *var_s0;
    s32 temp_v0;
    s32 var_s1;

    D_08B65668 = func_088E4048(0x420, 0x80);
    var_s1 = 0;
    var_s0 = &g_FieldObjLists;
    do {
        temp_v0 = func_088E4118(D_08B65668);
        *var_s0 = temp_v0;
        func_088E418C(temp_v0 + 0x230);
        var_s1 += 1;
        var_s0 = (s32 *)((s8 *)var_s0 + 4);
    } while (var_s1 < 4);
    return 1;
}

#ifdef __cplusplus
}
#endif
