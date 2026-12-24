struct BattleEffectPath;
#ifdef __cplusplus
extern "C" {
#endif
int BattleEffectPath_Clear(int, int);
int memcpy(int, int, unsigned int);
unsigned int strlen(int);

int BattleEffectPath_Set(BattleEffectPath *entry, int arg1, int arg2)
{
    int temp_a1;
    unsigned int temp_a0;
    unsigned int temp_s3;
    unsigned int temp_s4;

    if ((arg1 != 0) && (arg2 != 0)) {
        temp_s4 = strlen(arg1);
        temp_s3 = strlen(arg2);
        temp_a1 = temp_s4 < 0x40U;
        temp_a0 = temp_s3 + temp_s4;
        if ((temp_a1 != 0) && (temp_a0 < 0x40U)) {
            BattleEffectPath_Clear((int)entry, temp_a1);
            memcpy((int)entry, arg1, temp_s4);
            memcpy(((int)entry) + 0x40, arg1, temp_s4);
            memcpy(((int)entry) + temp_s4 + 0x40, arg2, temp_s3);
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
