#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"

extern "C" int FieldModel_New(int, int, int, int);

int BattleProp_LoadModel(BattleProp *prop, int name, float speed)
{
    int result = FieldModel_New(name, 1, 0, 0);
    (*(int *)&prop->model) = result;
    return (result != 0);
}
