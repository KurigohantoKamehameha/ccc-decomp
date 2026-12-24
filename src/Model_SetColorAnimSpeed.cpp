#include "game/model.h"

extern "C" void Model_SetColorAnimSpeed(Model *o, float f)
{
    o->colorSpeedScale = f;
}
