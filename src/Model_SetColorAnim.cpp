#include "game/model.h"

extern "C" void Model_SetColorAnim(Model *t, int v)
{
    t->colorAnim = (void *)(v);
}
