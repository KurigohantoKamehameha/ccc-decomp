#include "game/funcs.h"
extern "C" int g_EquipPackRequested;
extern "C" char D_089B502C[];
extern "C" void Equip_RequestPack(void){ if (g_EquipPackRequested != 0) { return; } g_EquipPackRequested = (g_EquipPackRequested + 1); Pak_Request((char *)((&D_089B502C)), 0, -1, 0, 0); return; }
