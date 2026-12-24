#ifdef __cplusplus
extern "C" {
#endif
int Chara_GetMainSkill(int, int, int, int);
int Chara_GetSpecialSkill(int, int, int, int);

int Chara_GetSkill(int actor, int index, int arg2, int arg3)
{
    int temp_a2;
    int temp_a3;

    temp_a3 = arg2 & 0xFF;
    temp_a2 = arg3 & 0xFF;
    if (index < 0xA) {
        Chara_GetMainSkill(actor, index, temp_a3, temp_a2);
        return;
    }
    return Chara_GetSpecialSkill(actor, temp_a3, temp_a2, temp_a3);
}

#ifdef __cplusplus
}
#endif
