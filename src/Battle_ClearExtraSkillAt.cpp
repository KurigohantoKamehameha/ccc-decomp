#include "game/battle.h"

extern "C" void Battle_ClearExtraSkillAt(Battle* p0, int p1){ p0->extraSkillFlags = (p0->extraSkillFlags & (~(0x1 << p1))); }
