#include "game/model_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" char D_08ADF190[];
extern "C" void Model_Reset(void *);

void *Model_Ctor(void *o)
{
    Vfpu_Mat4Identity(D_08ADF190);
    Model_Reset(o);
    Model_ClearMotions((Model *)o);
    return o;
}
