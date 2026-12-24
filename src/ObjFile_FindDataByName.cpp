#include "game/obj_file.h"

extern "C" {
extern ObjFileList g_ObjFileList;
int strcmp(const char *, const char *);
const char *PackFile_GetName(ObjFilePack *, int);
int PackFile_GetSize(ObjFilePack *, int);
void *PackFile_GetData(ObjFilePack *, int);

void *ObjFile_FindDataByName(const char *name, int ref, int *size)
{
    ObjFileEntry *n;
    for (n = g_ObjFileList.first; n; n = n->next) {
        if (n->flags & 1) {
            int i;
            for (i = 0; i < n->pack.count; i++) {
                const char *s = PackFile_GetName(&n->pack, i);
                if (s && strcmp(name, s) == 0) {
                    if (ref)
                        n->packRefs[i]++;
                    if (size)
                        *size = PackFile_GetSize(&n->pack, i);
                    return PackFile_GetData(&n->pack, i);
                }
            }
        } else if (strcmp(name, n->name) == 0) {
            if (ref)
                n->refs++;
            if (size)
                *size = n->info.size;
            return n->source.data;
        }
    }
    return 0;
}
}
