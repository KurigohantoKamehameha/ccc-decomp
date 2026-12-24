#include "game/obj_file.h"
#include "game/list_link_funcs.h"
#include "game/obj_file_entry_funcs.h"

ObjFileEntry *ObjFileEntry_Ctor(ObjFileEntry *objFileEntry)
{
    ListLink_Ctor((ListLink *)objFileEntry);
    objFileEntry->pack.data = 0;
    objFileEntry->flags = 0;
    objFileEntry->refs = 0;
    objFileEntry->source.data = 0;
    objFileEntry->packRefs = 0;
    objFileEntry->newFn = 0;
    objFileEntry->freeFn = 0;
    return objFileEntry;
}
