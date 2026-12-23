typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
int func_0883CA3C(void);
int func_08856D9C(void *);
s32 Battle_UpdateCmdSelect(void *);

s32 Battle_UpdateCmdInput(void *arg0) {
    s32 var_s1;

    M2C_FIELD(arg0, s32 *, 0xDC) = 4;
    var_s1 = 0;
    if (func_08856D9C(M2C_FIELD(arg0, void **, 0x3E0)) != 0) {
        var_s1 = Battle_UpdateCmdSelect(arg0);
        if ((var_s1 != 0) && (func_0883CA3C() == 0)) {
            var_s1 = 0;
        }
    }
    return var_s1;
}

#ifdef __cplusplus
}
#endif
