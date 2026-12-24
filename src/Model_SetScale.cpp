#include "game/model.h"

extern "C" void Model_SetScale(Model *o, float f)
{
    o->scale = f;
}
