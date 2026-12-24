#include "game/model.h"
#include "game/model_funcs.h"

int Model_EnableClip(Model *f)
{
    f->flags |= 0x8000;
    return 0;
}
