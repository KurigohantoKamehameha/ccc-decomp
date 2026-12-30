#include "game/model_funcs.h"
#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"

extern "C" {

void BattleProp_PlayMotion(BattleProp *prop, int motion, bool loop)
{
    if (prop->model && prop->model->models) {
        int next = 0;
        bool loopFlag = loop != 0;
        Model_PlayMotion((Model *)prop->model->models, 1, motion, loopFlag, next, 0.0f);
    }
}
}
