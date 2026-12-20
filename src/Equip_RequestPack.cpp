#include "game/funcs.h"
extern "C" int D_08A28840;
extern "C" char D_089B502C[];
extern "C" void Equip_RequestPack(void){ if (D_08A28840 != 0) { return; } D_08A28840 = (D_08A28840 + 1); Pak_Request((char *)((&D_089B502C)), 0, -1, 0, 0); return; }
