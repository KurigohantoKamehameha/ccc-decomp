#include "game/list_link_funcs.h"
#include "game/mem_funcs.h"

void ListLink_Dtor(ObjFileEntry *objFileEntry, int flag)
{
    if (objFileEntry && (flag & 1))
        Mem_Free(objFileEntry);
}
