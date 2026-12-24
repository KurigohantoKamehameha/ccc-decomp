#include "game/battle.h"

extern "C" void Battle_EndResume(Battle* p0){ if (p0->resuming == 0) { return; } p0->f42C = 0; p0->f430 = 0; p0->resuming = 0; return; }
