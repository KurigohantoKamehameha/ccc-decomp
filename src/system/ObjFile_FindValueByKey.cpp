#include "game/obj_file.h"
#include "game/obj_file_funcs.h"
#include "game/obj_file_globals.h"

extern "C" {
int PackFile_GetData(void *, int);

int ObjFile_FindValueByKey(int key)
{
    ObjFileEntry *n;
    for (n = g_ObjFileList.first; n != 0; n = n->next) {
        if (n->flags & 1) {
            int i;
            for (i = 0; i < n->pack.count; i++) {
                if (key == PackFile_GetData(&n->pack, i))
                    return n->packRefs[i];
            }
        } else if (key == (int)n->source.data) {
            return n->refs;
        }
    }
    return -1;
}
}
