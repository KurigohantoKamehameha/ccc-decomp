#include "game/funcs.h"
extern "C" char D_08B64F88[];
extern "C" char D_089B4F50[];
extern "C" int func_0888CE4C(int);
extern "C" int FileRef_Free(void*);
extern "C" int ResTable_Remove(int);
extern "C" int func_08875AEC(int p0){ func_0888CE4C((p0 + 2176)); Layout_Release((void *)((p0 + 80))); FileRef_Free((&D_08B64F88)); TexBank_Free(0x132); ResTable_Remove(0x413); LayoutRes_Unload(0x413); int r6 = Task_SetState((p0 + 2284), (&D_089B4F50), 0); return r6; }
