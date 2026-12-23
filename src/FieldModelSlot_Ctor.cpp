typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_088E3B70(void *);
M2C_UNK func_088FAA7C(void *);
M2C_UNK func_088FB184(void *);
M2C_UNK func_0890776C(void *);
M2C_UNK func_0890A708(void *);
M2C_UNK func_0890AC1C(void *);

void *FieldModelSlot_Ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    func_088FB184(((void *)((s8 *)arg0 + 0x10)));
    func_0890AC1C(((void *)((s8 *)arg0 + 0x240)));
    func_088FAA7C(((void *)((s8 *)arg0 + 0x264)));
    func_0890776C(((void *)((s8 *)arg0 + 0x26C)));
    func_0890A708(((void *)((s8 *)arg0 + 0x274)));
    func_088E3B70(((void *)((s8 *)arg0 + 0x280)));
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
