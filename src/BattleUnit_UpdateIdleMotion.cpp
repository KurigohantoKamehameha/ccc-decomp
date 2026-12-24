#ifdef __cplusplus
extern "C" {
#endif
int BattleMotion_IsLoop(int);
int BattleUnit_PlayMotion(void *, int, int);
int Model_IsMotionDone(int);

void BattleUnit_UpdateIdleMotion(void *unit)
{
    int temp_a0;
    int temp_s2;
    int var_s1;

    temp_s2 = (*(int *)((char *)unit + 0x9C));
    var_s1 = temp_s2;
    if ((BattleMotion_IsLoop(var_s1) == 0) && (Model_IsMotionDone((*(int *)((char *)unit + 0)) + 0x3F0) != 0)) {
        temp_a0 = (*(int *)((char *)unit + 0x50));
        switch (temp_a0) {
        case 6:
            var_s1 = 0x3F0;
            break;
        case 34:
            var_s1 = 0x5E7;
            break;
        }
    }
    if (temp_s2 != var_s1) {
        BattleUnit_PlayMotion(unit, var_s1, 0);
    }
}

#ifdef __cplusplus
}
#endif
