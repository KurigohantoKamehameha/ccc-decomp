#include "game/battle.h"

extern "C" void Battle_ClearExtraSkillAt(Battle* p0, int p1){ p0->f448 = (p0->f448 & (~(0x1 << p1))); }
