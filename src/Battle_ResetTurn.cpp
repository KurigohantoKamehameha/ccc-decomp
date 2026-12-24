struct BattleView;
struct S1 {
    char pad0[0x88C];
    int logLevel;
    int logFrame;
    int logId;
};

extern "C" int Battle_ResetCmds();
extern "C" S1 *Battle_GetHud();
extern "C" int BattleHud_ShowTurnCount(S1 *);

extern "C" void Battle_ResetTurn(BattleView *arg0)
{
    Battle_ResetCmds();
    S1 *result = Battle_GetHud();
    if (result == 0) {
        return;
    }
    result->logLevel = 1;
    result->logFrame = 0;
    result->logId = 0;
    BattleHud_ShowTurnCount(result);
    result->logLevel = -1;
    result->logFrame = 0;
    result->logId = -1;
}
