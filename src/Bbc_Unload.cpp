#include "game/funcs.h"
extern "C" char Advice_ReleasePack_method[];
extern "C" int ResTable_Remove(int);
extern "C" int Advice_SetState(int, void*, int);
extern "C" int Bbc_Unload(int p0){ Layout_Release((void *)((p0 + 80))); TexBank_Free(0x194); ResTable_Remove(0x444); LayoutRes_Unload(0x444); int r4 = Advice_SetState((p0 + 176), (&Advice_ReleasePack_method), 0); return r4; }
