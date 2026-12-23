typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void LookAt_SetMode(void *, int);
void LookAt_SetRange(void *, float);
void LookAt_Reset(void *arg0) {
    f32 temp_f13;
    f32 temp_f14;

    temp_f13 = M2C_FIELD(arg0, f32 *, 0x1D0);
    temp_f14 = M2C_FIELD(arg0, f32 *, 0x1D4);
    M2C_FIELD(arg0, f32 *, 0xC) = temp_f13;
    M2C_FIELD(arg0, f32 *, 0x18) = temp_f13;
    M2C_FIELD(arg0, f32 *, 0x10) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x3C) = temp_f14;
    M2C_FIELD(arg0, f32 *, 0x48) = temp_f14;
    M2C_FIELD(arg0, f32 *, 0x40) = 0.0f;
    LookAt_SetRange(arg0, 3.0f);
    LookAt_SetMode(arg0, -1);
}

#ifdef __cplusplus
}
#endif
