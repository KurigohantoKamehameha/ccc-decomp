#include "game/model.h"

extern "C" void Model_SetMaterialAnim(Model *t, int v)
{
    t->materialAnim = (void *)(v);
}
