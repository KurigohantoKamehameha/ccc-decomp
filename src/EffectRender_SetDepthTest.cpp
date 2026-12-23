typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK sceGuDepthFunc(M2C_UNK);
extern u32 D_08AF08B8;

void EffectRender_SetDepthTest(M2C_UNK arg0, u32 arg1) {
    if (arg1 != D_08AF08B8) {
        if (arg1 != 0) {
            sceGuDepthFunc(1);
        } else {
            sceGuDepthFunc(7);
        }
        D_08AF08B8 = arg1;
    }
}

#ifdef __cplusplus
}
#endif
