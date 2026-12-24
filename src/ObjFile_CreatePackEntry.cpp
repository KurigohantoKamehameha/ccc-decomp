#include "game/funcs.h"
#include "game/protos.h"
#include "game/obj_file.h"

extern "C" {
extern ObjFileList g_ObjFileList;
extern char D_089BE6B8[];
void ObjFileEntry_Ctor(ObjFileEntry *);
void ListLink_InsertAfter(ObjFileList *, ObjFileEntry *);
int PackFile_GetCount(ObjFilePack *);
void *memset(void *, int, unsigned int);
char *strcpy(char *, const char *);

ObjFileEntry *ObjFile_CreatePackEntry(const char *name, void *data, unsigned int flags, int size, int heap,
    void *(*create)(int, int), void (*release)(void *))
{
    ObjFileEntry *r = 0;
    ObjFileEntry *n;
    int bytes;
    if (flags & 4)
        n = (ObjFileEntry *)Heap_NewTaggedOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 16, D_089BE6B8, 0x25D);
    else
        n = (ObjFileEntry *)Heap_NewOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 16, D_089BE6B8, 0x25D);
    {
        ObjFileEntry *t = n;
        if (t) {
            ObjFileEntry_Ctor(t);
            r = t;
        }
    }
    n = r;
    if (!n)
        return 0;
    n->source.data = data;
    n->flags = flags | 1;
    n->refs = 1;
    n->info.size = size;
    n->heap = heap;
    n->freeFn = release;
    n->pack.data = n->source.data;
    n->pack.count = PackFile_GetCount(&n->pack);
    bytes = n->pack.count * 4;
    if ((flags & 0x20000) && create && release)
        n->packRefs = (int *)create(bytes, 16);
    else if (flags & 4)
        n->packRefs = (int *)Heap_NewTaggedOrFail(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x27C);
    else
        n->packRefs = (int *)Heap_NewOrFail(Heap_Get(heap), bytes, 3, 16, D_089BE6B8, 0x284);
    memset(n->packRefs, 0, bytes);
    strcpy(n->name, name);
    ListLink_InsertAfter(&g_ObjFileList, n);
    return r;
}
}
