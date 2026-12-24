#include "game/funcs.h"
extern "C" char s_pack_sg_pak[];
extern "C" char Sg_Finish_method[];
extern "C" int Sg_SetState(int, void*, int);
extern "C" int Sg_ReleasePack(int p0){ Pak_Release((int)((&s_pack_sg_pak))); int r1 = Sg_SetState((p0 + 560), (&Sg_Finish_method), 0); return r1; }
