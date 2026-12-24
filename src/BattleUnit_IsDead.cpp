#include "game/battle_unit.h"

extern "C" int Chara_GetHp(int);
extern "C" int BattleUnit_IsDead(BattleUnit* p0){ int ret = 0x0; int r0 = Chara_GetHp(((int)p0->actor)); if (!(r0 > 0)) { if (!(p0->downed != 0)) { ret = 0x1; } } return ret; }
