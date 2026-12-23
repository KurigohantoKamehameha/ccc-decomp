#include "game/battle.h"

extern unsigned char D_08A285E0;
int func_088423E0(BattleUnit *);
int func_0884CCF4(Battle *o){ BattleUnit **units = o->units; int r = 0; if (units[0]->state == 0x1F) D_08A285E0 = 1; if (D_08A285E0 && func_088423E0(units[0])) r = 1; return r; }
