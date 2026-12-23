#include "game/battle.h"

extern unsigned char D_08A285E0;
int BattleUnit_IsActionDone(BattleUnit *);
int Battle_IsPlayerHouguDone(Battle *o){ BattleUnit **units = o->units; int r = 0; if (units[0]->state == 0x1F) D_08A285E0 = 1; if (D_08A285E0 && BattleUnit_IsActionDone(units[0])) r = 1; return r; }
