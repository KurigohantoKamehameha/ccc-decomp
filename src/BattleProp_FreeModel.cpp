#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"
#include "game/field_model_funcs.h"

void BattleProp_FreeModel(BattleProp *prop)
{
    if ((*(int *)&prop->model) == 0) {
        return;
    }
    FieldModel_Delete((FieldModel *)(*(int *)&prop->model));
    (*(int *)&prop->model) = 0;
}
