typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
f32 func_0882E228(s32);
f32 func_0882E244(s32);
extern s32 D_08A27468;

void func_0884E6C0(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x44C) = func_0882E228(D_08A27468);
    M2C_FIELD(arg0, f32 *, 0x450) = func_0882E244(D_08A27468);
}

#ifdef __cplusplus
}
#endif
