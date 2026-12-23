#include "game/battle.h"

int func_088423E0(BattleUnit *); void func_0884DF74(Battle *);
int func_0884CDF0(Battle *o){ BattleUnit **units = o->units; int r = 0; if (func_088423E0(units[1])) { r = 1; func_0884DF74(o); o->fC0 = 1; } return r; }
