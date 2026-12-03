typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_0895FE58(void *, s32);
M2C_UNK func_0895FEB0(void *, s32);

void func_08960148(void *arg0, s32 arg1) {
    s32 temp_a0;
    s32 var_a0;
    s32 var_s2;

    var_s2 = 0;
    do {
        if (arg1 != 0) {
            func_0895FEB0(arg0, var_s2);
        } else {
            func_0895FE58(arg0, var_s2);
        }
        var_s2 += 1;
    } while (var_s2 < 5);
    temp_a0 = M2C_FIELD(arg0, s32 *, 4);
    if (arg1 != 0) {
        var_a0 = temp_a0 & ~2;
    } else {
        var_a0 = temp_a0 | 2;
    }
    M2C_FIELD(arg0, s32 *, 4) = var_a0;
}

#ifdef __cplusplus
}
#endif
