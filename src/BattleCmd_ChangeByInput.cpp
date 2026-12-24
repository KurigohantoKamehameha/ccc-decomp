#include "game/battle_cmd_funcs.h"

extern "C" {
void BattleCmd_ChangeByInput(int *st, BattleHud *battleHud)
{
    int s = *st;
    if (s == 0)
        BattleCmd_ReadInput(st, (BattleCmdView *)battleHud);
    else if (s == 1) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, (BattleCmdView *)battleHud);
    } else if (s == 2) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, (BattleCmdView *)battleHud);
    } else if (s == 3) {
        if (!BattleCmd_IsPressed(s))
            BattleCmd_ReadInput(st, (BattleCmdView *)battleHud);
    }
}
}
