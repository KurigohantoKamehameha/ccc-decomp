#include "game/model.h"

extern "C" void Model_SetMaterialAnimSpeed(Model *o, float f)
{
    o->materialSpeedScale = f;
}
