#ifdef __cplusplus
extern "C" {
#endif
int Chara_GetSkill(int, int, int, int);

int Chara_CountSkills(int actor)
{
    int var_s2;
    int var_s3;

    var_s3 = 0;
    var_s2 = 0;
    do {
        if (Chara_GetSkill(actor, var_s2, 1, 0) != -1) {
            var_s3 += 1;
        }
        var_s2 += 1;
    } while (var_s2 < 0xB);
    return var_s3;
}

#ifdef __cplusplus
}
#endif
