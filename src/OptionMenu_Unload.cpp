typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK FileRef_Free(M2C_UNK *);
M2C_UNK func_0888CE4C(s32);
M2C_UNK Layout_Release(s32);
M2C_UNK LayoutRes_Unload(M2C_UNK);
M2C_UNK ResTable_Remove(M2C_UNK);
M2C_UNK TexBank_Free(M2C_UNK);
M2C_UNK func_089A264C(s32, M2C_UNK *, M2C_UNK);
extern M2C_UNK D_089B8658;
extern M2C_UNK D_08B654F8;

void OptionMenu_Unload(s32 arg0) {
    func_0888CE4C(arg0 + 0x7F0);
    Layout_Release(arg0 + 0xB0);
    Layout_Release(arg0 + 0x50);
    FileRef_Free(&D_08B654F8);
    TexBank_Free(0x13B);
    ResTable_Remove(0x416);
    ResTable_Remove(0x415);
    LayoutRes_Unload(0x416);
    LayoutRes_Unload(0x415);
    func_089A264C(arg0 + 0x85C, &D_089B8658, 0);
}

#ifdef __cplusplus
}
#endif
