#include "game/save.h"
extern "C" int Actor_FindById(int);
extern "C" int Actor_HasAccessory(int);
extern "C" int MyRoom_HasAccessory(void){ int r0 = Actor_FindById(g_Save.playerId); if (r0 == 0) { return 0; } int r1 = Actor_HasAccessory(r0); return r1; }
