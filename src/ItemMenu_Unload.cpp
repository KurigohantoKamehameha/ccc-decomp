#include "game/funcs.h"
extern "C" char D_08B64FF8[];
extern "C" char D_089B73C8[];
extern "C" int ScrollBar_Release(int);
extern "C" int MenuIndicator_Release(int);
extern "C" int FileRef_Free(void*);
extern "C" int ResTable_Remove(int);
extern "C" int ItemMenu_SetState(int, void*, int);
extern "C" int ItemMenu_Unload(int p0){ ScrollBar_Release((p0 + 2544)); MenuIndicator_Release((p0 + 2416)); Layout_Release((void *)((p0 + 80))); FileRef_Free((&D_08B64FF8)); TexBank_Free(0x135); ResTable_Remove(0x406); LayoutRes_Unload(0x406); int r7 = ItemMenu_SetState((p0 + 2700), (&D_089B73C8), 0); return r7; }
