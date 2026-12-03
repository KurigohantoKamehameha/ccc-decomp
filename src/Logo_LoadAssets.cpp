typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Logo_Update(s32);
s32 Mem_New(M2C_UNK);
M2C_UNK TexBank_Load(M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_089B763C;
extern s32 D_08A28B80;

void Logo_LoadAssets(void) {
    s32 temp_v0;
    s32 var_s1;

    if (D_08A28B80 == 0) {
        TexBank_Load(&D_089B763C, 0x195, 0);
        var_s1 = 0;
        temp_v0 = Mem_New(0xC0);
        if (temp_v0 != 0) {
            Logo_Update(temp_v0);
            var_s1 = temp_v0;
        }
        D_08A28B80 = var_s1;
    }
}

#ifdef __cplusplus
}
#endif
