#include "game/battle.h"

extern "C" int Effect_Delete(int);
extern "C" int EffectSystem_CloseBattle();
extern "C" int Battle_CloseEffects(Battle* p0){ if (!(p0->f438 == 0)) { Effect_Delete(p0->f438); p0->f438 = 0; } int r1 = EffectSystem_CloseBattle(); return r1; }
