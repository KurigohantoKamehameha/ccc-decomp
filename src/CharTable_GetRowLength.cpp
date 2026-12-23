typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 CharTable_GetRowLength(void *arg0, u32 arg1) {
    s32 temp_a2;

    temp_a2 = M2C_FIELD(arg0, s32 *, 0);
    if ((temp_a2 != 0) && (arg1 < (u32) M2C_FIELD(arg0, u32 *, 4))) {
        return M2C_FIELD((temp_a2 + (arg1 * 8)), s32 *, 4);
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
