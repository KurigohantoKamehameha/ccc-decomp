#include "game/funcs.h"
#include "game/protos.h"
struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int StringList_Free(int);
extern "C" int NameEntryRes_Release(void*);
extern "C" int NameEntry_Unload(S1* p0){ TexBank_Free(0x12D); ResTable_Remove(0x401); LayoutRes_Unload(0x401); FileRef_Free(((char*)p0 + 76)); StringList_Free(p0->f48); int r5 = NameEntryRes_Release(((char*)p0 + 72)); return r5; }
