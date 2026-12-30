#include "game/model_funcs.h"
#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"

extern "C" {

void BattleProp_PlayNextMotion(BattleProp *prop, int motion, bool loop)
{
    if (prop->model && prop->model->models) {
        bool loopFlag = loop != 0;
        Model_PlayMotion((Model *)prop->model->models, 0, motion, loopFlag, 1, 0.0f);
    }
}
}
