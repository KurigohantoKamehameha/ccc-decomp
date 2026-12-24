#include "game/funcs.h"
extern "C" char Mission_Finish_method[];
extern "C" int ResTable_Remove(int);
extern "C" int Mission_SetState(int, void*, int);
extern "C" int Mission_Unload(int p0){ Layout_Release((void *)((p0 + 80))); TexBank_Free(0x272); ResTable_Remove(0x43E); LayoutRes_Unload(0x43E); int r4 = Mission_SetState((p0 + 176), (&Mission_Finish_method), 0); return r4; }
