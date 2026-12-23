typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK func_0899699C(M2C_UNK);
s32 func_08996A84();
M2C_UNK func_08996DD4(M2C_UNK);
M2C_UNK sceGuAmbient(M2C_UNK *);
M2C_UNK sceGuDrawBufferList(M2C_UNK, M2C_UNK *, M2C_UNK);
M2C_UNK sceGuScissor(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
extern s32 g_ShadowSavedState;
extern M2C_UNK D_CC000;
extern M2C_UNK D_FF9B9B9B;

void Shadow_BeginPass(void) {
    g_ShadowSavedState = func_08996A84();
    sceGuDrawBufferList(1, &D_CC000, 0x80);
    sceGuScissor(0, 0, 0x80, 0x40);
    func_08996DD4(0);
    func_0899699C(1);
    func_0899699C(4);
    func_0899699C(6);
    func_0899699C(0);
    func_0899699C(7);
    sceGuAmbient(&D_FF9B9B9B);
}

#ifdef __cplusplus
}
#endif
