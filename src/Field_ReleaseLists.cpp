#include "game/funcs.h"
extern "C" int D_08A2B57C;
extern "C" int D_08A2B578;
extern "C" void Field_ReleaseLists(void){ if (!(D_08A2B57C == 0)) { File_Free(D_08A2B57C); D_08A2B57C = 0; } if (!(D_08A2B578 == 0)) { File_Free(D_08A2B578); D_08A2B578 = 0; } return; }
