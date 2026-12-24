#include "game/battle.h"

extern "C" void Battle_StartCmdRollTimer(Battle* p0, int p1){ p0->cmdRollFrame = 0; p0->cmdRollFrames = p1; }
