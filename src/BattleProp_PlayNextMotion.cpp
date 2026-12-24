#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"

extern "C" {
void Model_PlayMotion(float, void *, int, int, int, int);

void BattleProp_PlayNextMotion(BattleProp *prop, int motion, unsigned char loop)
{
    if (prop->model && prop->model->models)
        Model_PlayMotion(0.0f, prop->model->models, 0, motion, loop != 0, 1);
}
}
