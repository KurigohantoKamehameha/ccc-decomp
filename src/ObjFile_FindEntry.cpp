#include "game/obj_file.h"

struct N {
    int a;
    N *next;
    int p[4];
    char name[1];
};

extern "C" ObjFileList g_ObjFileList;
extern "C" int strcmp(const char *, const char *);

extern "C" N *ObjFile_FindEntry(const char *s)
{
    N *n;
    for (n = ((N *)g_ObjFileList.first); n; n = n->next) {
        if (strcmp(n->name, s) == 0)
            return n;
    }
    return 0;
}
