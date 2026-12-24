#include "game/funcs.h"
extern "C" char D_089B6964[];
extern "C" char InfoMatrix_Finish_method[];
extern "C" int InfoMatrix_SetState(int, void*, int);
extern "C" int InfoMatrix_ReleasePack(int p0){ Pak_Release((int)((&D_089B6964))); int r1 = InfoMatrix_SetState((p0 + 4624), (&InfoMatrix_Finish_method), 0); return r1; }
