#include "game/obj_file.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/pack_file_funcs.h"
#include "game/obj_file_globals.h"

extern "C" {

ObjFileEntry *ObjFile_ResetPackRefs(ObjFileEntry *objFileEntry, int u, void *data, unsigned int flags, int size, int heap, void *(*create)(int, int), void (*release)(void *))
{
    int bytes;
    if (!objFileEntry)
        return 0;
    if (objFileEntry->packRefs) {
        if (objFileEntry->freeFn)
            objFileEntry->freeFn(objFileEntry->packRefs);
        else
            Heap_FreeOrFail(Heap_Get(objFileEntry->heap), objFileEntry->packRefs);
    }
    objFileEntry->source.data = data;
    objFileEntry->flags = flags | 1;
    objFileEntry->refs = 1;
    objFileEntry->info.size = size;
    objFileEntry->heap = heap;
    objFileEntry->freeFn = release;
    objFileEntry->pack.data = data;
    objFileEntry->pack.count = PackFile_GetCount(&objFileEntry->pack);
    bytes = objFileEntry->pack.count * 4;
    if ((flags & 0x20000) && create && release)
        objFileEntry->packRefs = (int *)create(bytes, 16);
    else if (flags & 4)
        objFileEntry->packRefs = (int *)Heap_NewTaggedOrFail(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x2B6);
    else
        objFileEntry->packRefs = (int *)Heap_NewOrFail(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x2BE);
    memset(objFileEntry->packRefs, 0, bytes);
    return objFileEntry;
}
}
