#include "game/funcs.h"
#include "game/protos.h"
#include "game/battle_hud.h"
extern "C" int BattleEffect_ReleaseVs();
extern "C" int BattleHud_ReleaseVs(BattleHud* p0){ Layout_Release(((char*)p0 + 864)); TexBank_Free(0x1F8); ResTable_Remove(0x7D2); LayoutRes_Unload(0x7DA); int r4 = BattleEffect_ReleaseVs(); p0->vsStep = -1; return r4; }
