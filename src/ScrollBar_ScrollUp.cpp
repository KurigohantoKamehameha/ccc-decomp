typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void ScrollBar_ScrollUp(void *arg0, s32 arg1) {
    f32 temp_f13;

    temp_f13 = M2C_FIELD(arg0, f32 *, 0x24) - ((f32) arg1 * M2C_FIELD(arg0, f32 *, 0x18));
    M2C_FIELD(arg0, f32 *, 0x24) = temp_f13;
    if (temp_f13 < 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x24) = 0.0f;
    }
}

#ifdef __cplusplus
}
#endif
