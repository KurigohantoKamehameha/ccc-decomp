#include "game/model.h"
#include "game/model_funcs.h"

void Model_SetMaterialAnim(Model *t, MaterialAnim *v)
{
    t->materialAnim = (void *)(v);
}
