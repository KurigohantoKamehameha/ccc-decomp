#include "game/funcs.h"
#include "game/protos.h"
struct S1;
struct S1 { char pad0[0x90C]; int f90C; };
extern "C" int BattleEffect_ReleaseVs();
extern "C" int BattleHud_ReleaseVs(S1* p0){ Layout_Release(((char*)p0 + 864)); TexBank_Free(0x1F8); ResTable_Remove(0x7D2); LayoutRes_Unload(0x7DA); int r4 = BattleEffect_ReleaseVs(); p0->f90C = -1; return r4; }
