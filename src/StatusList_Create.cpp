#include "game/funcs.h"
#include "game/protos.h"
extern "C" int D_08A2B618;
extern "C" char D_08B6CE40[];
extern "C" int FixedPool_New(int, int);
extern "C" void StatusList_Create(void){ if (D_08A2B618 != 0) { return; } int r0 = FixedPool_New(0x20, 0xB); D_08A2B618 = r0; DList_Init((&D_08B6CE40)); return; }
