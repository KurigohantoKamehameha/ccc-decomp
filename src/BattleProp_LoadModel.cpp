#include "game/battle_prop.h"

extern "C" int FieldModel_New(int, int, int, int);

extern "C" int BattleProp_LoadModel(BattleProp *prop, int name)
{
    int result = FieldModel_New(name, 1, 0, 0);
    (*(int *)&prop->model) = result;
    return (result != 0);
}
