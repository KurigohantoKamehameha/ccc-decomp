#ifdef __cplusplus
extern "C" {
#endif
int strcmp(int, int);
extern int g_SoundBankFiles;

int SoundBank_FindByName(int arg0)
{
    int *var_s1;
    int var_s2;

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
