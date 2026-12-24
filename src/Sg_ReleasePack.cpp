#include "game/funcs.h"
extern "C" char D_089B9970[];
extern "C" char Sg_Finish_method[];
extern "C" int Sg_SetState(int, void*, int);
extern "C" int Sg_ReleasePack(int p0){ Pak_Release((int)((&D_089B9970))); int r1 = Sg_SetState((p0 + 560), (&Sg_Finish_method), 0); return r1; }
