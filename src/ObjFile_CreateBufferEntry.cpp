#include "game/funcs.h"
#include "game/protos.h"
#include "game/obj_file.h"

extern "C" {
extern char D_089BE6B8[1];
extern ObjFileList g_ObjFileList;
extern void ObjFileEntry_Ctor(void *);
extern char *strcpy(char *, const char *);
extern void ListLink_InsertAfter(ObjFileList *, ObjFileEntry *);

ObjFileEntry *ObjFile_CreateBufferEntry(const char *name, int mode, unsigned int flags, int heap, int owner)
{
    ObjFileEntry *e = 0;
    void *m;
    if (flags & 4)
        m = Heap_NewTaggedOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 0x10, D_089BE6B8, 0x23C);
    else
        m = Heap_NewOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 0x10, D_089BE6B8, 0x23C);
    {
        void *n = m;
        if (n) {
            ObjFileEntry_Ctor(n);
            e = (ObjFileEntry *)n;
        }
    }
    e->source.mode = mode;
    e->flags = flags | 0x10;
    e->refs = 1;
    e->info.heap = heap;
    e->heap = owner;
    strcpy(e->name, name);
    ListLink_InsertAfter(&g_ObjFileList, e);
    return e;
}
}
