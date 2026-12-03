typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK LayoutRes_Unload(M2C_UNK);
M2C_UNK func_088E5754(M2C_UNK);
M2C_UNK func_088E59CC(s32);
M2C_UNK TexBank_Free(M2C_UNK);
M2C_UNK Pak_Release(M2C_UNK *);
extern M2C_UNK D_089BC058;
extern M2C_UNK D_089BC070;

void func_088C4A54(void *arg0) {
    s32 temp_a0;
    s32 temp_s0;

    LayoutRes_Unload(0x4C);
    TexBank_Free(0x101);
    func_088E5754(0x23);
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x48);
    if (temp_a0 != 0) {
        func_088E59CC(temp_a0);
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x50);
    if (temp_s0 < 2) {
        if (temp_s0 >= 0) {
            Pak_Release(&D_089BC058);
        }
    } else if (temp_s0 < 4) {
        Pak_Release(&D_089BC070);
    }
}

#ifdef __cplusplus
}
#endif
