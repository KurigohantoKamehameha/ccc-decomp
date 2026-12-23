#include "game/funcs.h"
extern "C" char D_089B2BE0[];
extern "C" int ResTable_Remove(int);
extern "C" int Advice_SetState(int, void*, int);
extern "C" int Bbc_Unload(int p0){ Layout_Release((void *)((p0 + 80))); TexBank_Free(0x194); ResTable_Remove(0x444); LayoutRes_Unload(0x444); int r4 = Advice_SetState((p0 + 176), (&D_089B2BE0), 0); return r4; }
