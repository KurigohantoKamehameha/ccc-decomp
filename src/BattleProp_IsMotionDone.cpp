#include "game/battle_prop.h"

extern "C" int Model_IsMotionDone(void *);

extern "C" int BattleProp_IsMotionDone(BattleProp *prop)
{
    if (prop->model == 0)
        return 0;
    if (prop->model->models == 0)
        return 0;
    int done = Model_IsMotionDone(prop->model->models);
    return done;
}
