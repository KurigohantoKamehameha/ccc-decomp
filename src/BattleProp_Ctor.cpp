#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"

BattleProp *BattleProp_Ctor(BattleProp *prop)
{
    prop->model = 0;
    prop->motions = 0;
    prop->motionIndex = -1;
    prop->updated = 0;
    prop->visible = 1;
    return prop;
}
