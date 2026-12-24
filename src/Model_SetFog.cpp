#include "game/model.h"

extern "C" void Model_SetFog(Model *o, float a, float b, int c)
{
    o->fogNear = a;
    o->fogFar = b;
    o->fogColor = c;
}
