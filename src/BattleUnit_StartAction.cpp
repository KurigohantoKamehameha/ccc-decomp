#include "game/script.h"
#include "game/battle_unit.h"
struct Script;

extern "C" { int BattleUnit_GetAtkForAction(BattleUnit *, int); void Script_PrepareSub(Script *, int); void Script_StopSub(Script *, int); }
extern "C" void BattleUnit_StartAction(BattleUnit *b, int act)
{
    if (act == -1 || act == 0x29) return;
    b->actionAtk = BattleUnit_GetAtkForAction(b, act);
    Script_PrepareSub(((Script *)b->script), ((const int *)b->actions)[act]);
    Script_StopSub(((Script *)b->script), 0);
    b->skill = -1;
    b->pending = 0;
}
