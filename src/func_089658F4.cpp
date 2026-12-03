typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_088E1B68(s32);
M2C_UNK func_08965834();
extern s32 D_08A2B5F0;
extern s32 D_08A2B5F4;

void func_089658F4(void) {
    func_08965834();
    if (D_08A2B5F4 != 0) {
        func_088E1B68(D_08A2B5F4);
        D_08A2B5F4 = 0;
    }
    if (D_08A2B5F0 != 0) {
        func_088E1B68(D_08A2B5F0);
        D_08A2B5F0 = 0;
    }
    D_08A2B5F4 = 0;
    D_08A2B5F0 = 0;
}

#ifdef __cplusplus
}
#endif
