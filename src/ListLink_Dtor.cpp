#include "game/funcs.h"
struct ObjFileEntry;

extern "C" void ListLink_Dtor(ObjFileEntry *objFileEntry, int flag)
{
    if (objFileEntry && (flag & 1))
        Mem_Free(objFileEntry);
}
