#include "game/funcs.h"
extern "C" int D_08A2B608;
extern "C" void Field_ReleaseParamList(void){ if (D_08A2B608 == 0) { return; } File_Free(D_08A2B608); D_08A2B608 = 0; return; }
