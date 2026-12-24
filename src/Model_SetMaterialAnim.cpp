#include "game/model.h"
struct MaterialAnim;

extern "C" void Model_SetMaterialAnim(Model *t, MaterialAnim *v)
{
    t->materialAnim = (void *)(v);
}
