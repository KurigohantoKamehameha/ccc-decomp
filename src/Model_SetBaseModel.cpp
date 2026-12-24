#include "game/model.h"

extern "C" void Model_SetBaseModel(Model *o, Model *p)
{
    o->baseModel = p;
}
