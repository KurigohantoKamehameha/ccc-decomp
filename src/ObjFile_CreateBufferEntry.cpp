#include "game/obj_file.h"
#include "game/heap_funcs.h"
#include "game/libc_funcs.h"
#include "game/list_link_funcs.h"
#include "game/obj_file_entry_funcs.h"
#include "game/obj_file_funcs.h"

extern "C" {
extern char D_089BE6B8[1];
extern ObjFileList g_ObjFileList;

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
            ObjFileEntry_Ctor((ObjFileEntry *)n);
            e = (ObjFileEntry *)n;
        }
    }
    e->source.mode = mode;
    e->flags = flags | 0x10;
    e->refs = 1;
    e->info.heap = heap;
    e->heap = owner;
    strcpy(e->name, name);
    ListLink_InsertAfter((ListLink *)&g_ObjFileList, (ListLink *)e);
    return e;
}
}
