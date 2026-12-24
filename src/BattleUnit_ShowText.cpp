struct BattleUnit;
#ifdef __cplusplus
extern "C" {
#endif
int Battle_GetHud();
int BattleHud_ShowText(int, int, int);
int BattleUnit_CheckCond(int, int);

int BattleUnit_ShowText(BattleUnit *unit, int arg1, int frames, int arg3)
{
    int temp_v0;

    if (BattleUnit_CheckCond((int)unit, arg3) != 0) {
        temp_v0 = Battle_GetHud();
        if (temp_v0 != 0) {
            BattleHud_ShowText(temp_v0, arg1, frames);
        }
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
