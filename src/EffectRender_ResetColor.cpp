typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
void func_08996FA8(int);
extern s32 D_08AF08B4;

void EffectRender_ResetColor(void) {
    D_08AF08B4 = -1;
    func_08996FA8(0);
}

#ifdef __cplusplus
}
#endif
