typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_088B71E4(void *, s32, M2C_UNK);

void func_088B7470(void *arg0, M2C_UNK arg1) {
    s32 var_s2;

    if (M2C_FIELD(arg0, s32 *, 0x1C) != 0) {
        var_s2 = 0;
        if (var_s2 < M2C_FIELD(arg0, s32 *, 0x24)) {
            do {
                func_088B71E4(arg0, var_s2, arg1);
                var_s2 += 1;
            } while (var_s2 < M2C_FIELD(arg0, s32 *, 0x24));
        }
    }
}

#ifdef __cplusplus
}
#endif
