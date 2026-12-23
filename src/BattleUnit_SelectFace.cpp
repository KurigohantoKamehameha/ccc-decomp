#include "game/battle_unit.h"

extern "C" int BattleUnit_CheckCond(BattleUnit*, int);
extern "C" int Actor_SelectFace(int, int);
extern "C" int BattleUnit_SelectFace(BattleUnit* p0, int p1, int p2){ if (p0 == 0) { return 0; } if (p1 < 0) { return 0; } int r0 = BattleUnit_CheckCond(p0, p2); if (r0 == 0) { return 0; } Actor_SelectFace(((int)p0->actor), p1); return 0; }
