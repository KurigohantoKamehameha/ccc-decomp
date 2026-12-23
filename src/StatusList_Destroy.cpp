#include "game/funcs.h"
#include "game/protos.h"
extern "C" int D_08A2B618;
extern "C" char D_08B6CE40[];
extern "C" int func_088E40FC(int);
extern "C" void StatusList_Destroy(void){ if (D_08A2B618 == 0) { return; } DList_Init((&D_08B6CE40)); func_088E40FC(D_08A2B618); D_08A2B618 = 0; return; }
