#include "game/funcs.h"
#include "game/protos.h"
extern "C" char D_08ADF190[];
extern "C" void Model_Reset(void *);
extern "C" void Model_ClearMotions(void *);

extern "C" void *Model_Ctor(void *o)
{
    Vfpu_Mat4Identity(D_08ADF190);
    Model_Reset(o);
    Model_ClearMotions(o);
    return o;
}
