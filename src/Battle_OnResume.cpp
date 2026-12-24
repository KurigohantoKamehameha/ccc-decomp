#include "game/battle.h"

extern "C" void Battle_OnResume(Battle* p0){ if (p0->f430 != 0) { return; } p0->f430 = 0x1; return; }
