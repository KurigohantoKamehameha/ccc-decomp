#include "game/funcs.h"
extern "C" int g_Sound;
extern "C" char SgDir_Finish_method[];
extern "C" int ResTable_Remove(int);
extern "C" int SgDir_SetState(int, void*, int);
extern "C" int SgDir_Unload(int p0){ Layout_Release((void *)((p0 + 80))); Sound_FreeBank(g_Sound, 0xD); TexBank_Free(0x266); ResTable_Remove(0x428); LayoutRes_Unload(0x428); int r5 = SgDir_SetState((p0 + 496), (&SgDir_Finish_method), 0); return r5; }
