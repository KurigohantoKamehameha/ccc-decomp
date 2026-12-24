#include "game/battle_unit.h"

extern "C" int Model_IsMotionDone(void*);
extern "C" int BattleUnit_IsMotionDone(BattleUnit* p0){ int ret = 0x1; if (!(p0->actor == 0)) { int r0 = Model_IsMotionDone(((char*)p0->actor + 1008)); ret = r0; } return ret; }
