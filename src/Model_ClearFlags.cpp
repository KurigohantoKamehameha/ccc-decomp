#include "game/model.h"

extern "C" void Model_ClearFlags(Model *o, unsigned int m)
{
    o->flags &= ~m;
}
