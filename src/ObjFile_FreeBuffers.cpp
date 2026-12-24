#include "game/obj_file.h"

extern "C" {
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);

void ObjFile_FreeBuffers(ObjFileEntry *objFileEntry)
{
    if (!objFileEntry)
        return;
    if (objFileEntry->source.data) {
        if (objFileEntry->freeFn)
            objFileEntry->freeFn(objFileEntry->source.data);
        else
            Heap_FreeOrFail(Heap_Get(objFileEntry->heap), objFileEntry->source.data);
    }
    if (objFileEntry->packRefs) {
        if (objFileEntry->freeFn)
            objFileEntry->freeFn(objFileEntry->packRefs);
        else
            Heap_FreeOrFail(Heap_Get(objFileEntry->heap), objFileEntry->packRefs);
    }
}
}
