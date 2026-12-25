#include "game/obj_file.h"
#include "game/obj_file_funcs.h"
#include "game/obj_file_globals.h"
#include "game/pack_file_funcs.h"

extern "C" {
int ObjFile_FindValueByKey(int key)
{
    ObjFileEntry *entry;
    for (entry = g_ObjFileList.first; entry != 0; entry = entry->next) {
        if (entry->flags & 1) {
            int i;
            for (i = 0; i < entry->pack.count; i++) {
                if (key == (int)PackFile_GetData((&entry->pack), i))
                    return entry->packRefs[i];
            }
        } else if (key == (int)entry->source.data) {
            return entry->refs;
        }
    }
    return -1;
}
}
