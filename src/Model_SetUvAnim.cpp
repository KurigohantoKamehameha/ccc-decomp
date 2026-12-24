#include "game/model.h"

extern "C" void Model_SetUvAnim(Model *t, int *v)
{
    t->uvAnim = v;
}
