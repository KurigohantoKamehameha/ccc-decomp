#include "game/battle.h"

extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_StartSlow(int p0, int p1, int p2, int p3){ if (p1 <= 0) { return 0; } int r0 = BattleUnit_CheckCond(p0, p3); if (r0 != 0) { Battle* r1 = Battle_Get(); if (r1 == 0) { return r0; } r1->slowFrames = p1; r1->timeFlags = (r1->timeFlags | 0x2); r1->slowRate = p2; return r0; } return r0; }
