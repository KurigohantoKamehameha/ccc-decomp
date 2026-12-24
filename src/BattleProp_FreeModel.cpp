#include "game/battle_prop.h"

extern "C" int FieldModel_Delete(int);

extern "C" void BattleProp_FreeModel(BattleProp *prop)
{
    if ((*(int *)&prop->model) == 0) {
        return;
    }
    FieldModel_Delete((*(int *)&prop->model));
    (*(int *)&prop->model) = 0;
}
