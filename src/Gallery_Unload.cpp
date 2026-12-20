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
M2C_UNK func_089A0C98(s32, M2C_UNK *, M2C_UNK);
extern M2C_UNK D_089B53A0;
extern M2C_UNK D_08B64F98;

void Gallery_Unload(s32 arg0) {
    Layout_Release(arg0 + 0x50);
    FileRef_Free(&D_08B64F98);
    M2C_FIELD(&D_08B64F98, s32 *, 0) = 0;
    M2C_FIELD(&D_08B64F98, s32 *, 4) = 0;
    TexBank_Free(0x2EE);
    ResTable_Remove(0x447);
    LayoutRes_Unload(0x448);
    func_089A0C98(arg0 + 0x100, &D_089B53A0, 0);
}

#ifdef __cplusplus
}
#endif
