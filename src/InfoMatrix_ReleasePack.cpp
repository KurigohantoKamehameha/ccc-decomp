#include "game/funcs.h"
extern "C" char s_pack_infomatrixex_pak[];
extern "C" char InfoMatrix_Finish_method[];
extern "C" int InfoMatrix_SetState(int, void*, int);
extern "C" int InfoMatrix_ReleasePack(int p0){ Pak_Release((int)((&s_pack_infomatrixex_pak))); int r1 = InfoMatrix_SetState((p0 + 4624), (&InfoMatrix_Finish_method), 0); return r1; }
