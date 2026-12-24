#include "game/mem_funcs.h"
#include "game/name_entry_state_funcs.h"

void NameEntryState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
