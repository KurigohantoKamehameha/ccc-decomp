struct S1 { char pad0[0x88C]; int f88C; int f890; int f894; };
extern "C" int Battle_ResetCmds();
extern "C" S1* Battle_GetHud();
extern "C" int BattleHud_ShowTurnCount(S1*);
extern "C" void Battle_ResetTurn(void)
{
    Battle_ResetCmds();
    S1* result = Battle_GetHud();
    if (result == 0) {
        return;
    }
    result->f88C = 1;
    result->f890 = 0;
    result->f894 = 0;
    BattleHud_ShowTurnCount(result);
    result->f88C = -1;
    result->f890 = 0;
    result->f894 = -1;
}
