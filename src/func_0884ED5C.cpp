#include "game/battle.h"

extern "C" int func_08857B80(struct BattleHud *);
extern "C" int func_08857BAC(struct BattleHud *);
extern "C" int func_0884ED5C(Battle* p0){ func_08857B80(p0->hud); int r1 = func_08857BAC(p0->hud); return r1; }
