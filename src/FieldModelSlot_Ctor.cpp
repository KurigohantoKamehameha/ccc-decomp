typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK PaletteAnim_Ctor(void *);
M2C_UNK ColorAnim_Ctor(void *);
M2C_UNK Model_Ctor(void *);
M2C_UNK Motion_Ctor(void *);
M2C_UNK MaterialAnim_Ctor(void *);
M2C_UNK UvAnimData_Ctor(void *);

void *FieldModelSlot_Ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    Model_Ctor(((void *)((s8 *)arg0 + 0x10)));
    UvAnimData_Ctor(((void *)((s8 *)arg0 + 0x240)));
    ColorAnim_Ctor(((void *)((s8 *)arg0 + 0x264)));
    Motion_Ctor(((void *)((s8 *)arg0 + 0x26C)));
    MaterialAnim_Ctor(((void *)((s8 *)arg0 + 0x274)));
    PaletteAnim_Ctor(((void *)((s8 *)arg0 + 0x280)));
    M2C_FIELD(arg0, s32 *, 0x6A0) = 0;
    M2C_FIELD(arg0, s32 *, 0x6A4) = 0;
    M2C_FIELD(arg0, s32 *, 0x6A8) = 0;
    M2C_FIELD(arg0, f32 *, 0x6AC) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x6B0) = 0.0f;
    return arg0;
}

#ifdef __cplusplus
}
#endif
