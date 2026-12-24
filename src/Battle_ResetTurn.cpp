#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"

struct S1 {
    char pad0[0x88C];
    int logLevel;
    int logFrame;
    int logId;
};

void Battle_ResetTurn(BattleView *arg0)
{
    Battle_ResetCmds((Battle *)arg0);
    S1 *result = (S1 *)Battle_GetHud();
    if (result == 0) {
        return;
    }
    result->logLevel = 1;
    result->logFrame = 0;
    result->logId = 0;
    BattleHud_ShowTurnCount((BattleHud *)result);
    result->logLevel = -1;
    result->logFrame = 0;
    result->logId = -1;
}
