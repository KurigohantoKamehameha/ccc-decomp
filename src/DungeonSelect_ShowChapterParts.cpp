typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
M2C_UNK Layout_SetPartNamed(s32, s32, s32);
M2C_UNK Layout_ClearPartImageNamed(s32, s32);
s32 DungeonSelect_GetMaxChapter(s32);
extern s32 D_089BC9C8;
extern s32 D_089BC9E4;
extern s32 D_08A294E8;

void DungeonSelect_ShowChapterParts(s32 arg0, s32 arg1) {
    s32 *var_s0;
    s32 *var_s1;
    s32 *var_s2;
    s32 temp_s3;
    s32 temp_s5;
    s32 var_a0;
    s32 var_s4;

    if ((arg1 >= 0) && ((u32) arg1 < 7U)) {
        temp_s5 = DungeonSelect_GetMaxChapter(arg0);
        var_s4 = 0;
        temp_s3 = arg0 + 0x50;
        var_s2 = &D_08A294E8;
        var_s1 = &D_089BC9E4;
        var_s0 = &D_089BC9C8;
        do {
            Layout_ClearPartImageNamed(temp_s3, *var_s2);
            var_a0 = *var_s1;
            if (temp_s5 >= var_s4) {
                var_a0 = *var_s0;
            }
            Layout_SetPartNamed(temp_s3, *var_s2, var_a0);
            var_s4 += 1;
            var_s2 = (s32 *)((s8 *)var_s2 + 4);
            var_s1 = (s32 *)((s8 *)var_s1 + 4);
            var_s0 = (s32 *)((s8 *)var_s0 + 4);
        } while ((u32) var_s4 < 7U);
    }
}

#ifdef __cplusplus
}
#endif
