#include "game/bust_tex_entry_funcs.h"

struct S1 {
    int f0;
    int id;
    int f8;
};

void BustTexEntry_Ctor(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->f0 = -1;
    p0->id = -1;
    p0->f8 = 0;
}
