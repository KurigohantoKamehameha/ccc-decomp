#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"

extern "C" {
void Model_PlayMotion(void *, int, int, int, int, float);

void BattleProp_PlayNextMotion(BattleProp *prop, int motion, unsigned char loop)
{
    if (prop->model && prop->model->models)
        Model_PlayMotion(prop->model->models, 0, motion, loop != 0, 1, 0.0f);
}
}
