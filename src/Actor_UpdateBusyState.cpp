typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void Actor_UpdateBusyState(void *arg0) {
    s32 temp_a1;

    temp_a1 = M2C_FIELD(arg0, s32 *, 0x40) & ~3;
    M2C_FIELD(arg0, s32 *, 0x40) = temp_a1;
    if (M2C_FIELD(arg0, s32 *, 0x3C) & 0xDD0) {
        M2C_FIELD(arg0, s32 *, 0x40) = (s32) (temp_a1 | 2);
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (temp_a1 | 1);
}

#ifdef __cplusplus
}
#endif
