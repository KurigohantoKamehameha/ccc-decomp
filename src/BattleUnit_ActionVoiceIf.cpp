#include "game/battle_unit_funcs.h"

int BattleUnit_ActionVoiceIf(BattleUnit *unit, int mode, int p2)
{
    int result = BattleUnit_CheckCond(unit, p2);
    if (result == 0) {
        return 0;
    }
    BattleUnit_PlayActionVoice(unit, mode);
    return 0;
}
