#include "game/funcs.h"

struct S {
    char pad[0x14B7];
    char v[4];
};

extern "C" void Flag_GetObject(void *sArg)
{
    S *s = (S *)sArg;
    Flag_Get((int)(s->v));
}
