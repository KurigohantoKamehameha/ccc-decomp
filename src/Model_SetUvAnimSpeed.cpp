#include "game/model.h"

extern "C" void Model_SetUvAnimSpeed(Model *o, float f)
{
    o->uvSpeedScale = f;
}
