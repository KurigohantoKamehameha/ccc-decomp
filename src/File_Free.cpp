#include "game/obj_file.h"

extern "C" {
extern struct ObjFileList g_ObjFileList;
void *PackFile_GetData(void *, int);
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
void ListLink_Remove(ObjFileEntry *);
void ListLink_Dtor(ObjFileEntry *, int);

int File_Free(void *ptr)
{
    ObjFileEntry *n = g_ObjFileList.first;
    while (n) {
        if (n->flags & 1) {
            int i;
            for (i = 0; i < n->pack.count; i++) {
                if (ptr == PackFile_GetData(&n->pack, i)) {
                    n->packRefs[i]--;
                    if (n->packRefs[i] == 0)
                        goto ret0;
                    return 1;
                }
            }
        } else if (ptr == n->source.data) {
            n->refs--;
            if (n->refs == 0) {
                Heap_FreeOrFail(Heap_Get(n->heap), ptr);
                ListLink_Remove(n);
                ListLink_Dtor(n, 0);
                Heap_FreeOrFail(Heap_Get(3), n);
            ret0:
                return 0;
            }
            return 1;
        }
        n = n->next;
    }
    return -1;
}
}
