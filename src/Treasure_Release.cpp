#include "game/funcs.h"
extern "C" int D_08A2B628;
extern "C" void Treasure_Release(void){ if (D_08A2B628 == 0) { return; } File_Free(D_08A2B628); D_08A2B628 = 0; return; }
