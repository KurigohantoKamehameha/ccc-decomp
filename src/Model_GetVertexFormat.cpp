#include "game/model_funcs.h"

extern "C" int D_08A29930[];

int Model_GetVertexFormat(Model *model, int b, int i)
{
    return D_08A29930[i];
}
