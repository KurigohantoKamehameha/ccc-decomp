#include "game/funcs.h"
#include "game/protos.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" int Layout_Update(void *);
extern "C" int BattleHud_ShowExtraAttack(BattleHud* p0){ p0->evenVisible = 0x2; Layout_PlayMotion(((char*)p0 + 480), 0x15, 0x1, 0); int r1 = Layout_Update(((char*)p0 + 480)); return r1; }
