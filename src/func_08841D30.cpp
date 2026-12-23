#include "game/battle_unit.h"

extern "C" int func_08826B4C(int);
extern "C" int func_08841D30(BattleUnit* p0){ int ret = 0x0; int r0 = func_08826B4C(((int)p0->actor)); if (!(r0 > 0)) { if (!(p0->f1374 != 0)) { ret = 0x1; } } return ret; }
