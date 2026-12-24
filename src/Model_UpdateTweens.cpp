#include "game/model.h"
#include "game/model_funcs.h"

void Model_UpdateTweens(Model *t)
{
    if (t->flags & 0x20) {
        Model_UpdateBoneTweens(t);
        Model_UpdateMaterialTweens(t);
    }
}
