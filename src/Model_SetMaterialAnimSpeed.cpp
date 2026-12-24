#include "game/model.h"
#include "game/model_funcs.h"

void Model_SetMaterialAnimSpeed(Model *o, float f)
{
    o->materialSpeedScale = f;
}
