#include "game/model.h"
#include "game/model_funcs.h"

void Model_ClearMotions(Model *s)
{
    int i;
    s->motionCount = 0;
    for (i = 0; i < 32; i++)
        s->motions[i] = 0;
}
