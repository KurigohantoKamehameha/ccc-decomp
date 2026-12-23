#include "game/funcs.h"
extern "C" int D_08A28444;
extern "C" void BattleBgm_FreeTable(void){ if (D_08A28444 == 0) { return; } File_Free(D_08A28444); D_08A28444 = 0; return; }
