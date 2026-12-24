#include "game/obj_file.h"
extern "C" void ListLink_Ctor(ObjFileEntry *);

extern "C" ObjFileEntry *ObjFileEntry_Ctor(ObjFileEntry *f)
{
    ListLink_Ctor(f);
    f->pack.data = 0;
    f->flags = 0;
    f->refs = 0;
    f->source.data = 0;
    f->packRefs = 0;
    f->newFn = 0;
    f->freeFn = 0;
    return f;
}
