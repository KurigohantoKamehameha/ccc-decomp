#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"
#include "game/model_funcs.h"

int BattleProp_IsMotionDone(BattleProp *prop)
{
    if (prop->model == 0)
        return 0;
    if (prop->model->models == 0)
        return 0;
    int done = Model_IsMotionDone((Model *)prop->model->models);
    return done;
}
