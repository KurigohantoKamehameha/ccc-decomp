#include "game/model.h"

extern "C" int Model_EnableClip(Model *f)
{
    f->flags |= 0x8000;
    return 0;
}
