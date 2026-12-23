#include "game/script.h"
#include "game/battle_unit.h"
struct Script;

extern "C" { int func_0884270C(BattleUnit *, int); void Script_PrepareSub(Script *, int); void Script_StopSub(Script *, int); }
extern "C" void func_08841760(BattleUnit *b, int act)
{
    if (act == -1 || act == 0x29) return;
    b->f1124 = func_0884270C(b, act);
    Script_PrepareSub(((Script *)b->script), ((const int *)b->actions)[act]);
    Script_StopSub(((Script *)b->script), 0);
    b->skill = -1;
    b->pending = 0;
}
