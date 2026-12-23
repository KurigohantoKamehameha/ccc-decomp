#include "game/battle.h"

int BattleUnit_IsActionDone(BattleUnit *); void Battle_Finish(Battle *);
int Battle_UpdateFoeAction(Battle *o){ BattleUnit **units = o->units; int r = 0; if (BattleUnit_IsActionDone(units[1])) { r = 1; Battle_Finish(o); o->fC0 = 1; } return r; }
