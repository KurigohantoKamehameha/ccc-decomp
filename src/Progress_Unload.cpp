#include "game/funcs.h"
extern "C" char Progress_ReleasePack_method[];
extern "C" int ResTable_Remove(int);
extern "C" int Progress_SetState(int, void*, int);
extern "C" int Progress_Unload(int p0){ Layout_Release((void *)((p0 + 80))); TexBank_Free(0x192); ResTable_Remove(0x443); LayoutRes_Unload(0x443); int r4 = Progress_SetState((p0 + 176), (&Progress_ReleasePack_method), 0); return r4; }
