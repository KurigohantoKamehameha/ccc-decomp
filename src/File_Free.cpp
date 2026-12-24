#include "game/obj_file.h"
#include "game/file_funcs.h"
#include "game/heap_funcs.h"
#include "game/list_link_funcs.h"
#include "game/pack_file_funcs.h"

extern "C" {
extern struct ObjFileList g_ObjFileList;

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
                ListLink_Remove((ListLink *)n);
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
