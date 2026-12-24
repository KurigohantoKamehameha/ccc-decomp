#include "game/funcs.h"
#include "game/protos.h"
#include "game/obj_file.h"

extern "C" {
extern char D_089BE6B8[];
int PackFile_GetCount(ObjFilePack *);
void *memset(void *, int, unsigned int);

ObjFileEntry *ObjFile_ResetPackRefs(ObjFileEntry *n, int u, void *data, unsigned int flags, int size, int heap,
    void *(*create)(int, int), void (*release)(void *))
{
    int bytes;
    if (!n)
        return 0;
    if (n->packRefs) {
        if (n->freeFn)
            n->freeFn(n->packRefs);
        else
            Heap_FreeOrFail(Heap_Get(n->heap), n->packRefs);
    }
    n->source.data = data;
    n->flags = flags | 1;
    n->refs = 1;
    n->info.size = size;
    n->heap = heap;
    n->freeFn = release;
    n->pack.data = data;
    n->pack.count = PackFile_GetCount(&n->pack);
    bytes = n->pack.count * 4;
    if ((flags & 0x20000) && create && release)
        n->packRefs = (int *)create(bytes, 16);
    else if (flags & 4)
        n->packRefs = (int *)Heap_NewTaggedOrFail(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x2B6);
    else
        n->packRefs = (int *)Heap_NewOrFail(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x2BE);
    memset(n->packRefs, 0, bytes);
    return n;
}
}
