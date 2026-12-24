#include "game/name_entry_res_funcs.h"

void *NameEntryRes_Ctor(void *p)
{
    NameEntryRes_Clear(p);
    return p;
}
