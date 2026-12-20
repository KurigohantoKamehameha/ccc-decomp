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
M2C_UNK func_08954C00(s32);
s32 func_089564A4();
M2C_UNK func_089564D0();
M2C_UNK func_0895668C(s32);
M2C_UNK func_089A3EB4(void *, M2C_UNK *, M2C_UNK);
extern M2C_UNK D_089BAB28;
extern s32 D_08B655B0;

void func_088AFA60(void *arg0) {
    s32 temp_a0;
    u32 var_s3;
    void *var_s2;

    Layout_Release(((void *)((s8 *)arg0 + 0xB0)));
    Layout_Release(((void *)((s8 *)arg0 + 0x50)));
    if (func_089564A4() != 0) {
        func_089564D0();
    }
    var_s3 = 0;
    var_s2 = arg0;
    do {
        temp_a0 = M2C_FIELD(var_s2, s32 *, 0x130);
        if (temp_a0 != 0) {
            func_08954C00(temp_a0);
            M2C_FIELD(var_s2, s32 *, 0x130) = 0;
        }
        var_s3 += 1;
        var_s2 = (void *)((s8 *)var_s2 + 4);
    } while (var_s3 < 7U);
    if (D_08B655B0 != 0) {
        func_0895668C(D_08B655B0);
        File_Free(D_08B655B0);
    }
    TexBank_Free(0x198);
    TexBank_Free(0x197);
    TexBank_Free(0x196);
    ResTable_Remove(0x445);
    LayoutRes_Unload(0x449);
    LayoutRes_Unload(0x446);
    func_089A3EB4(((void *)((s8 *)arg0 + 0x110)), &D_089BAB28, 0);
}

#ifdef __cplusplus
}
#endif
