#include "game/battle_unit.h"

extern "C" int BattleProp_FreeMotions(int);
extern "C" int BattleProp_FreeModel(int);
extern "C" int BattleProp_Dtor(int, int);
extern "C" void BattleUnit_DeleteProp(BattleUnit* p0){ if (p0->f10 == 0) { return; } BattleProp_FreeMotions(p0->f10); BattleProp_FreeModel(p0->f10); BattleProp_Dtor(p0->f10, 0x3); p0->f10 = 0; return; }
