#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"

extern "C" {
void Model_PlayMotion(void *, int, int, int, int, float);

void BattleProp_PlayMotion(BattleProp *prop, int motion, unsigned char loop)
{
    if (prop->model && prop->model->models) {
        int next = 0;
        Model_PlayMotion(prop->model->models, 1, motion, loop != 0, next, 0.0f);
    }
}
}
