#ifdef __cplusplus
extern "C" {
#endif
int Layout_SetPartNamed(int, int, int);
int Layout_ClearPartImageNamed(int, int);
int DungeonSelect_GetMaxChapter(int);
extern int D_089BC9C8;
extern int D_089BC9E4;
extern int D_08A294E8;

void DungeonSelect_ShowChapterParts(int arg0, int arg1)
{
    int *var_s0;
    int *var_s1;
    int *var_s2;
    int temp_s3;
    int temp_s5;
    int var_a0;
    int var_s4;

    if ((arg1 >= 0) && ((unsigned int)arg1 < 7U)) {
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
            var_s2 = (int *)((signed char *)var_s2 + 4);
            var_s1 = (int *)((signed char *)var_s1 + 4);
            var_s0 = (int *)((signed char *)var_s0 + 4);
        } while ((unsigned int)var_s4 < 7U);
    }
}

#ifdef __cplusplus
}
#endif
