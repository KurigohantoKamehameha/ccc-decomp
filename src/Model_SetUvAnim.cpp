#include "game/model.h"

extern "C" void Model_SetUvAnim(Model *t, void *v)
{
    t->uvAnim = v;
}
