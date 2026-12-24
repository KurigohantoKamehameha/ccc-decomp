#include "game/name_entry_res_funcs.h"

void *NameEntryRes_Ctor(void *p, int b, int c, int d)
{
    NameEntryRes_Clear(p);
    return p;
}
