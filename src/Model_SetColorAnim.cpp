#include "game/model.h"
#include "game/model_funcs.h"

void Model_SetColorAnim(Model *t, int v)
{
    t->colorAnim = (void *)(v);
}
