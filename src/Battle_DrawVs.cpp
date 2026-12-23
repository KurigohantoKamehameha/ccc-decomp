#include "game/battle.h"

extern "C" int BattleHud_UpdateVs(struct BattleHud *);
extern "C" int BattleHud_DrawVs(struct BattleHud *);
extern "C" int Battle_DrawVs(Battle* p0){ BattleHud_UpdateVs(p0->hud); int r1 = BattleHud_DrawVs(p0->hud); return r1; }
