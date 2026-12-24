#include "game/battle.h"

extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_StartFreeze(int p0, int p1, int p2){ if (p1 <= 0) { return 0; } Battle* r0 = Battle_Get(); if (r0 == 0) { return 0; } int r1 = BattleUnit_CheckCond(p0, p2); if (r1 != 0) { r0->freezeFrames = p1; r0->timeFlags = (r0->timeFlags | 0x1); return r1; } return r1; }
