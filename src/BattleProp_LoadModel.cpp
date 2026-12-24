#include "game/battle_prop.h"

extern "C" int FieldModel_New(int, int, int, int);
extern "C" int BattleProp_LoadModel(BattleProp* p0, int p1){ int r0 = FieldModel_New(p1, 0x1, 0, 0); (*(int *)&p0->model) = r0; return (r0 != 0); }
