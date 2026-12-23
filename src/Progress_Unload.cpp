#include "game/funcs.h"
extern "C" char D_089B89D8[];
extern "C" int ResTable_Remove(int);
extern "C" int Progress_SetState(int, void*, int);
extern "C" int Progress_Unload(int p0){ Layout_Release((void *)((p0 + 80))); TexBank_Free(0x192); ResTable_Remove(0x443); LayoutRes_Unload(0x443); int r4 = Progress_SetState((p0 + 176), (&D_089B89D8), 0); return r4; }
