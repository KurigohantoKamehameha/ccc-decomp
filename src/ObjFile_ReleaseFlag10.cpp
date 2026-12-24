#include "game/obj_file.h"
#include "game/heap_funcs.h"
#include "game/list_link_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/obj_file_globals.h"

extern "C" {

static inline void FreeBuffers(ObjFileEntry *e)
{
    if (e->source.data) {
        if (e->freeFn)
            e->freeFn(e->source.data);
        else
            Heap_FreeOrFail(Heap_Get(e->heap), e->source.data);
    }
    if (e->packRefs) {
        if (e->freeFn)
            e->freeFn(e->packRefs);
        else
            Heap_FreeOrFail(Heap_Get(e->heap), e->packRefs);
    }
}

int ObjFile_ReleaseFlag10(void)
{
    int n = 0;
    ObjFileEntry *next = 0;
    ObjFileEntry *e = g_ObjFileList.first;
    while (e) {
        next = e->next;
        if (e->flags & 0x10) {
            FreeBuffers(e);
            ListLink_Remove((ListLink *)e);
            ListLink_Dtor(e, 0);
            Heap_FreeOrFail(Heap_Get(3), e);
            n++;
        }
        e = next;
    }
    return n;
}
}
