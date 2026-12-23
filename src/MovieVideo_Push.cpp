typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK sceKernelSignalSema(s32, M2C_UNK, s32);
M2C_UNK sceKernelWaitSema(s32, M2C_UNK, M2C_UNK);

s32 MovieVideo_Push(void *arg0) {
    s32 temp_hi;

    sceKernelWaitSema(M2C_FIELD(arg0, s32 *, 0), 1, 0);
    temp_hi = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + 1) % (s32) M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + 1);
    M2C_FIELD(arg0, s32 *, 0x14) = temp_hi;
    sceKernelSignalSema(M2C_FIELD(arg0, s32 *, 0), 1, temp_hi);
    return 0;
}

#ifdef __cplusplus
}
#endif
