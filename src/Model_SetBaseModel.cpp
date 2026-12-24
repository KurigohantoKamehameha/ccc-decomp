#include "game/model.h"

extern "C" void Model_SetBaseModel(Model *o, Model *model2)
{
    o->baseModel = model2;
}
