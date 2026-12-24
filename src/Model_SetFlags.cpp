#include "game/model.h"

extern "C" void Model_SetFlags(Model *o, unsigned int m)
{
    o->flags |= m;
}
