#include "game/battle_prop.h"
#include "game/model.h"

static inline void SetPaused(Model *model, unsigned char paused)
{
    if (model)
        model->motionPaused = paused;
}

extern "C" void BattleProp_SetMotionFlag(BattleProp *prop, unsigned char paused)
{
    if (prop->model)
        SetPaused((Model *)prop->model->models, paused);
}
