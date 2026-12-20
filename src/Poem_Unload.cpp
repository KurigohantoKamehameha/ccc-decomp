typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Layout_Release(s32);
s32 Poem_GetTextId(void *);
M2C_UNK LayoutRes_Unload(M2C_UNK);
M2C_UNK ResTable_Remove(M2C_UNK);
M2C_UNK TexBank_Free(s32);
M2C_UNK File_Free(s32);
M2C_UNK Sound_FreeBank(s32, M2C_UNK);
M2C_UNK func_089564D0(u8);
M2C_UNK func_0895668C(s32);
extern s32 g_Sound;

void Poem_Unload(void *arg0) {
    s32 var_s1;
    u8 temp_a0;
    void *var_s0;

    Layout_Release(((void *)((s8 *)arg0 + 0xB0)));
    Layout_Release(((void *)((s8 *)arg0 + 0x50)));
    TexBank_Free(Poem_GetTextId(arg0));
    ResTable_Remove(0x419);
    ResTable_Remove(0x418);
    LayoutRes_Unload(0x40F);
    LayoutRes_Unload(0x40E);
    temp_a0 = M2C_FIELD(arg0, u8 *, 0x169);
    var_s1 = 1;
    if (temp_a0 != 0) {
        func_089564D0(temp_a0);
        var_s1 = 1;
    }
    var_s0 = ((void *)((s8 *)arg0 + 4));
    do {
        func_0895668C(M2C_FIELD(var_s0, s32 *, 0x148));
        File_Free(M2C_FIELD(var_s0, s32 *, 0x148));
        M2C_FIELD(var_s0, s32 *, 0x148) = 0;
        var_s1 -= 1;
        var_s0 = (void *)((s8 *)var_s0 - 4);
    } while (var_s1 >= 0);
    Sound_FreeBank(g_Sound, 0xB);
}

#ifdef __cplusplus
}
#endif
