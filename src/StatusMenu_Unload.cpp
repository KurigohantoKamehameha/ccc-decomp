typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK FileRef_Free(M2C_UNK *);
M2C_UNK func_08872C90();
M2C_UNK func_0888CE4C(s32);
M2C_UNK func_088B11C8(s32);
M2C_UNK func_088B1600(s32);
M2C_UNK func_088B18E8(s32);
M2C_UNK Layout_Release(s32);
M2C_UNK LayoutRes_Unload(M2C_UNK);
M2C_UNK ResTable_Remove(M2C_UNK);
M2C_UNK TexBank_Free(M2C_UNK);
M2C_UNK func_089A40B0(s32, M2C_UNK *, M2C_UNK);
extern M2C_UNK D_089BACF8;
extern M2C_UNK D_08B655B8;

void StatusMenu_Unload(s32 arg0) {
    func_08872C90();
    func_088B11C8(arg0 + 0xB0);
    func_088B1600(arg0 + 0x360);
    func_088B18E8(arg0 + 0xB10);
    func_0888CE4C(arg0 + 0xF20);
    Layout_Release(arg0 + 0x50);
    FileRef_Free(&D_08B655B8);
    TexBank_Free(0x136);
    ResTable_Remove(0x407);
    LayoutRes_Unload(0x407);
    func_089A40B0(arg0 + 0xF8C, &D_089BACF8, 0);
}

#ifdef __cplusplus
}
#endif
