#include "game/model.h"
#include "game/model_funcs.h"

int Model_GetSkinMatrix(Model *p0, int p1)
{
    if (p1 < 0) {
        return 0;
    }
    return (((int)p0->skinMatrices) + (p1 << 6));
}
