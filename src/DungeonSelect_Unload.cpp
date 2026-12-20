typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Layout_Release(s32);
M2C_UNK LayoutRes_Unload(M2C_UNK);
M2C_UNK ResTable_Remove(M2C_UNK);
M2C_UNK TexBank_Free(M2C_UNK);
M2C_UNK File_Free(s32);
M2C_UNK Sound_FreeBank(s32, M2C_UNK);
M2C_UNK func_089A4594(void *, M2C_UNK *, M2C_UNK);
extern M2C_UNK D_089BC790;
extern s32 g_Sound;

void DungeonSelect_Unload(void *arg0) {
    Layout_Release(((void *)((s8 *)arg0 + 0xB0)));
    Layout_Release(((void *)((s8 *)arg0 + 0x50)));
    File_Free(M2C_FIELD(arg0, s32 *, 0x300));
    Sound_FreeBank(g_Sound, 0xA);
    TexBank_Free(0x26C);
    ResTable_Remove(0x42E);
    LayoutRes_Unload(0x42F);
    LayoutRes_Unload(0x42E);
    func_089A4594(((void *)((s8 *)arg0 + 0x110)), &D_089BC790, 0);
}

#ifdef __cplusplus
}
#endif
