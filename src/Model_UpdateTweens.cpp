#include "game/model.h"

extern "C" void Model_UpdateBoneTweens(Model *);
extern "C" void Model_UpdateMaterialTweens(Model *);

extern "C" void Model_UpdateTweens(Model *t)
{
    if (t->flags & 0x20) {
        Model_UpdateBoneTweens(t);
        Model_UpdateMaterialTweens(t);
    }
}
