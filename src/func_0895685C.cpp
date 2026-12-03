typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_0894E4C8();
s32 func_08955EDC(s32, s32);
M2C_UNK func_08955F18(f32);
extern s32 D_08AF0CE0;

void func_0895685C(f32 arg0) {
    s32 temp_a0;
    s32 temp_a1;

    if (!(D_08AF0CE0 & 0x40) && ((temp_a1 = D_08AF0CE0 & 4, temp_a0 = D_08AF0CE0 & 8, (temp_a1 != 0)) || (temp_a0 != 0)) && (func_08955EDC(temp_a0, temp_a1) != 0)) {
        func_08955F18(arg0);
    }
    func_0894E4C8();
}

#ifdef __cplusplus
}
#endif
