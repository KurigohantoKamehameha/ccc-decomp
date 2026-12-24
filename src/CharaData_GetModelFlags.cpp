struct ActorSettings;
#ifdef __cplusplus
extern "C" {
#endif
int Area_UsesMotionPak4(int, int);

int CharaData_GetModelFlags(ActorSettings *actorSettings, int arg1)
{
    int *arg0 = (int *)actorSettings;
    int temp_a0;
    int temp_a0_2;
    int temp_a1;
    int var_s1;
    int var_s1_2;

    temp_a0 = *arg0;
    var_s1_2 = 0;
    if (temp_a0 & 1) {
        var_s1_2 = 1;
    }
    if (temp_a0 & 4) {
        var_s1_2 |= 8;
    }
    if (temp_a0 & 0x10) {
        var_s1_2 |= 0x10;
    }
    if (temp_a0 & 0x20) {
        var_s1_2 |= 0x20;
    }
    temp_a1 = temp_a0 & 0x200;
    if (temp_a1 != 0) {
        var_s1_2 |= 0x400;
    }
    temp_a0_2 = temp_a0 & 0x400;
    if (temp_a0_2 != 0) {
        var_s1_2 |= 0x800;
    }
    var_s1 = var_s1_2 | 0x200;
    if ((Area_UsesMotionPak4(temp_a0_2, temp_a1) != 0) && (*arg0 & 0x80)) {
        var_s1 |= 0x100;
    }
    return var_s1;
}

#ifdef __cplusplus
}
#endif
