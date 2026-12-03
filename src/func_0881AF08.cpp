typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void func_0881A984(void *);
s32 func_0881AC24(void *);
s32 func_0881B30C(void *);

s32 func_0881AF08(void *arg0) {
    s32 var_v0;

    if (!(M2C_FIELD(arg0, s32 *, 0x1C) & 0x100000)) {
        func_0881A984(arg0);
    }
    var_v0 = func_0881AC24(arg0);
    if ((var_v0 != -1) || (var_v0 = func_0881B30C(arg0), (var_v0 != -1))) {
        return var_v0;
    }
    return -1;
}

#ifdef __cplusplus
}
#endif
