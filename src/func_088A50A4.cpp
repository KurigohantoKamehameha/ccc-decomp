typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK FileRef_Free(M2C_UNK *);
M2C_UNK Layout_Release(s32);
M2C_UNK LayoutRes_Unload(M2C_UNK);
M2C_UNK ResTable_Remove(M2C_UNK);
M2C_UNK TexBank_Free(M2C_UNK);
M2C_UNK func_089A38A8(s32, M2C_UNK *, M2C_UNK);
extern M2C_UNK D_089BA258;
extern M2C_UNK D_08B65590;

void func_088A50A4(s32 arg0) {
    Layout_Release(arg0 + 0x50);
    TexBank_Free(0x296);
    ResTable_Remove(0x400);
    LayoutRes_Unload(0x402);
    FileRef_Free(&D_08B65590);
    M2C_FIELD(&D_08B65590, s32 *, 0) = 0;
    M2C_FIELD(&D_08B65590, s32 *, 4) = 0;
    func_089A38A8(arg0 + 0xB0, &D_089BA258, 0);
}

#ifdef __cplusplus
}
#endif
