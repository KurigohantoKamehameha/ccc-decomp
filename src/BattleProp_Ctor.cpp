#include "game/battle_prop.h"

extern "C" BattleProp* BattleProp_Ctor(BattleProp* p0){ p0->model = 0; p0->motions = 0; p0->motionIndex = -1; p0->updated = 0; p0->visible = 0x1; return p0; }
