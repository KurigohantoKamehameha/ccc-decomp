#include "game/obj_file.h"

extern "C" {
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);

void ObjFile_FreeBuffers(ObjFileEntry *o)
{
    if (!o)
        return;
    if (o->source.data) {
        if (o->freeFn)
            o->freeFn(o->source.data);
        else
            Heap_FreeOrFail(Heap_Get(o->heap), o->source.data);
    }
    if (o->packRefs) {
        if (o->freeFn)
            o->freeFn(o->packRefs);
        else
            Heap_FreeOrFail(Heap_Get(o->heap), o->packRefs);
    }
}
}
