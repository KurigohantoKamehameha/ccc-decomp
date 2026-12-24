#include "game/funcs.h"

struct S {
    char pad[0x14B7];
    char v[4];
};

extern "C" void Flag_GetObject(S *s)
{
    Flag_Get((int)(s->v));
}
