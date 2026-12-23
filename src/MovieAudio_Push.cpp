typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK sceKernelSignalSema(s32, M2C_UNK);
M2C_UNK sceKernelWaitSema(s32, M2C_UNK, M2C_UNK);

s32 MovieAudio_Push(void *arg0) {
    sceKernelWaitSema(M2C_FIELD(arg0, s32 *, 0), 1, 0);
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + 1);
    sceKernelSignalSema(M2C_FIELD(arg0, s32 *, 0), 1);
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) ((s32) (M2C_FIELD(arg0, s32 *, 0xC) + 1) % (s32) M2C_FIELD(arg0, s32 *, 0x18));
    return 0;
}

#ifdef __cplusplus
}
#endif
