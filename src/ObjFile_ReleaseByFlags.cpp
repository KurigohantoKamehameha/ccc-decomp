#include "game/obj_file.h"
#include "game/heap_funcs.h"
#include "game/list_link_funcs.h"
#include "game/obj_file_funcs.h"

struct F {
    int a;
    struct F *next;
    int flags;
};

#ifdef __cplusplus
extern "C" {
#endif
extern struct ObjFileList g_ObjFileList;

int ObjFile_ReleaseByFlags(int mask, int skip)
{
    int n = 0;
    struct F *f, *next;
    for (f = ((F *)g_ObjFileList.first); f; f = next) {
        next = f->next;
        if ((f->flags & mask) && !(f->flags & skip)) {
            ObjFile_FreeBuffers((ObjFileEntry *)f);
            ListLink_Remove((ListLink *)f);
            ListLink_Dtor((ObjFileEntry *)f, 0);
            Heap_FreeOrFail(Heap_Get(3), f);
            n++;
        }
    }
    return n;
}
#ifdef __cplusplus
}
#endif
