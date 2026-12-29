#include "game/chara_pack_entry.h"
#include "game/field_model_funcs.h"
#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"

int BattleProp_LoadModel(BattleProp *prop, int name, float speed)
{
    prop->model = (FieldModel *)FieldModel_New((char *)name, 1, 0, 0, speed);
    return prop->model != 0;
}
