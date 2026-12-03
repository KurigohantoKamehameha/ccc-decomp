typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void *func_0887A15C();
s32 func_0887A2C8(s32, void *);

s32 func_0887A1D8(s32 arg0) {
    void *temp_v0;

    temp_v0 = func_0887A15C();
    if (func_0887A2C8(arg0, temp_v0) == 0) {
        return -1;
    }
    return M2C_FIELD(temp_v0, s32 *, 0x10);
}

#ifdef __cplusplus
}
#endif
