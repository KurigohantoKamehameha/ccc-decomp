#include "game/battle_unit.h"

extern "C" int Chara_GetHp(int);
extern "C" int BattleUnit_IsAlive(BattleUnit* p0){ int ret = 0x0; if (!(p0 == 0)) { int r0 = Chara_GetHp((*(int *)&p0->actor)); ret = (0 < r0); } return ret; }
