typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
s32 func_088D9C48();
M2C_UNK func_08967D0C(void *);
extern M2C_UNK D_08B64380;

void func_08967CB0(void *arg0) {
    if (func_088D9C48() != 0) {
        if ((M2C_FIELD(&D_08B64380, s32 *, 0x14) == 0) & 0xFF) {
            M2C_FIELD(arg0, u8 *, 0x1F1) = (u8) (M2C_FIELD(arg0, u8 *, 0x1F1) == 0);
        }
    } else {
        func_08967D0C(arg0);
    }
}

#ifdef __cplusplus
}
#endif
