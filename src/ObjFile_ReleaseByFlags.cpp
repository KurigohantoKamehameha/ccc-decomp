#include "game/obj_file.h"

struct F {
    int a;
    struct F *next;
    int flags;
};

#ifdef __cplusplus
extern "C" {
#endif
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
extern struct ObjFileList g_ObjFileList;
void ObjFile_FreeBuffers(struct F *);
void ListLink_Remove(struct F *);
void ListLink_Dtor(struct F *, int);

int ObjFile_ReleaseByFlags(int mask, int skip)
{
    int n = 0;
    struct F *f, *next;
    for (f = ((F *)g_ObjFileList.first); f; f = next) {
        next = f->next;
        if ((f->flags & mask) && !(f->flags & skip)) {
            ObjFile_FreeBuffers(f);
            ListLink_Remove(f);
            ListLink_Dtor(f, 0);
            Heap_FreeOrFail(Heap_Get(3), f);
            n++;
        }
    }
    return n;
}
#ifdef __cplusplus
}
#endif
