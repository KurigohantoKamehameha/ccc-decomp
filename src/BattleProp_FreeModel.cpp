#include "game/battle_prop.h"

extern "C" int FieldModel_Delete(int);
extern "C" void BattleProp_FreeModel(BattleProp* p0){ if ((*(int *)&p0->model) == 0) { return; } FieldModel_Delete((*(int *)&p0->model)); (*(int *)&p0->model) = 0; return; }
