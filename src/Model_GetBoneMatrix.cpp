#include "game/model.h"

struct E64 {
    int w[16];
};

extern "C" void *Model_GetBoneMatrix(Model *o, int i)
{
    if (i < 0)
        return 0;
    return &((E64 *)o->boneMatrices)[i];
}
