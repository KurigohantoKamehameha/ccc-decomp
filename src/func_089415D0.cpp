typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
void func_0894D180(void *);
M2C_UNK func_08999D20(void *, s32, s32);

void func_089415D0(void *arg0) {
    func_08999D20(arg0, 0, 0xFC);
    M2C_FIELD(arg0, s16 *, 0xD8) = -1;
    M2C_FIELD(arg0, s16 *, 0xDA) = -1;
    M2C_FIELD(arg0, s32 *, 0xAC) = 2;
    M2C_FIELD(arg0, s32 *, 0xF4) = 1;
    M2C_FIELD(arg0, s32 *, 0xF8) = 1;
    func_0894D180(((void *)((s8 *)arg0 + 0xE0)));
}

#ifdef __cplusplus
}
#endif
