#include "game/model.h"
#include "game/model_funcs.h"

void Model_SetFog(Model *o, float a, float b, int c)
{
    o->fogNear = a;
    o->fogFar = b;
    o->fogColor = c;
}
