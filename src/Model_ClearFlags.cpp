#include "game/model.h"
#include "game/model_funcs.h"

void Model_ClearFlags(Model *o, unsigned int m)
{
    o->flags &= ~m;
}
