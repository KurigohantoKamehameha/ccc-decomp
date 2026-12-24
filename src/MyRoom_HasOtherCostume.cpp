#include "game/save.h"
extern "C" int Actor_FindById(int);
extern "C" int Actor_HasOtherCostume(int);
extern "C" int MyRoom_HasOtherCostume(void){ int r0 = Actor_FindById(g_Save.playerId); if (r0 == 0) { return 0; } int r1 = Actor_HasOtherCostume(r0); return r1; }
