#include "game/name_entry_res_funcs.h"

struct S1 {
    int f0;
    int f4;
    int f8;
};

void NameEntryRes_Clear(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    p0->f0 = 0;
    p0->f4 = 0;
    p0->f8 = 0;
}
