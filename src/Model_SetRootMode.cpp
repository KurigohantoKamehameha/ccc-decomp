#include "game/model.h"

extern "C" void Model_SetRootMode(Model *o, int v)
{
    o->rootMode = v;
}
