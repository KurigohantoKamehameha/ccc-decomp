typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK FileRef_Free(s32 *);
M2C_UNK LayoutRes_Unload(M2C_UNK);
M2C_UNK ResTable_Remove(M2C_UNK);
extern s32 D_08A287A0;
extern s32 D_08A287A4;

void func_08873BF0(void) {
    FileRef_Free(&D_08A287A0);
    D_08A287A0 = 0;
    D_08A287A4 = 0;
    ResTable_Remove(0x41E);
    LayoutRes_Unload(0x41E);
}

#ifdef __cplusplus
}
#endif
