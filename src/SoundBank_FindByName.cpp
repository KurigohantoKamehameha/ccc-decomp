typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

#ifdef __cplusplus
extern "C" {
#endif
s32 strcmp(s32, s32);
extern s32 g_SoundBankFiles;

s32 SoundBank_FindByName(s32 arg0) {
    s32 *var_s1;
    s32 var_s2;

    var_s2 = 0;
    var_s1 = &g_SoundBankFiles;
loop_1:
    if (strcmp(*var_s1, arg0) != 0) {
        var_s2 += 1;
        var_s1 += 1;
        if (var_s2 >= 0xF1) {
            return -1;
        }
        goto loop_1;
    }
    return var_s2;
}

#ifdef __cplusplus
}
#endif
