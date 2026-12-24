#include "game/script.h"
#include "game/battle_unit.h"
struct Script;

extern "C" {
int BattleUnit_GetAtkForAction(BattleUnit *, int);
void Script_PrepareSub(Script *, int);
void Script_StopSub(Script *, int);
}

extern "C" void BattleUnit_StartAction(BattleUnit *unit, int act)
{
    if (act == -1 || act == 0x29)
        return;
    unit->actionAtk = BattleUnit_GetAtkForAction(unit, act);
    Script_PrepareSub(((Script *)unit->script), ((const int *)unit->actions)[act]);
    Script_StopSub(((Script *)unit->script), 0);
    unit->skill = -1;
    unit->pending = 0;
}
