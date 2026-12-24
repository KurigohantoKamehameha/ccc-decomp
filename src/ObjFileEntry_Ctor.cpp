#include "game/obj_file.h"
extern "C" void ListLink_Ctor(ObjFileEntry *);

extern "C" ObjFileEntry *ObjFileEntry_Ctor(ObjFileEntry *objFileEntry)
{
    ListLink_Ctor(objFileEntry);
    objFileEntry->pack.data = 0;
    objFileEntry->flags = 0;
    objFileEntry->refs = 0;
    objFileEntry->source.data = 0;
    objFileEntry->packRefs = 0;
    objFileEntry->newFn = 0;
    objFileEntry->freeFn = 0;
    return objFileEntry;
}
