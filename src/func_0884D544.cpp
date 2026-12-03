typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_0880581C(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK *);
s32 func_088285D0(s32, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK func_0883E224(s8 *, M2C_UNK, s32);
extern M2C_UNK D_98967F;

void func_0884D544(s8 *arg0) {
    func_0880581C(0x29, 1, 0, &D_98967F);
    func_0883E224(arg0, 0, func_088285D0(*M2C_FIELD(arg0, s32 **, 0xF4), 0xA, 1, 0));
}

#ifdef __cplusplus
}
#endif
