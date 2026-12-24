typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
s32 Chara_GetSkill(s32, s32, M2C_UNK, M2C_UNK);

s32 Chara_CountSkills(s32 arg0)
{
    s32 var_s2;
    s32 var_s3;

    var_s3 = 0;
    var_s2 = 0;
    do {
        if (Chara_GetSkill(arg0, var_s2, 1, 0) != -1) {
            var_s3 += 1;
        }
        var_s2 += 1;
    } while (var_s2 < 0xB);
    return var_s3;
}

#ifdef __cplusplus
}
#endif
