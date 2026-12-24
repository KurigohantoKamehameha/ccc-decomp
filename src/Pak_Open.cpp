#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/lz_funcs.h"
#include "game/obj_file_funcs.h"
#include "game/pak_funcs.h"

extern "C" {
typedef struct Ent {
    char pad[0x10];
    int data;
    int length;
} Ent;

extern char D_089BE718[];
extern char D_089BE710[];
extern Ent *ObjFile_FindEntry(const char *);

int Pak_Open(const char *name, unsigned int flags, int mode, int a, int b)
{
    char path[0x100];
    int size;
    Ent *e;
    int r;
    int m;
    sprintf(path, D_089BE718, name);
    e = ObjFile_FindEntry(path);
    if (e) {
        size = 0;
        r = (int)Lz_Decode((unsigned char *)e->data, e->length, &size, (void *(*)(int, int))a, b);
        sprintf(path, D_089BE710, name);
        if (a && b)
            flags |= 0x20000;
        e = ObjFile_FindEntry(path);
        m = File_PickHeap(mode, (int)path);
        if (e)
            ObjFile_ResetPackRefs((ObjFileEntry *)e, (int)path, (void *)r, flags, size, m, (void *(*)(int, int))a, (void (*)(void *))b);
        else
            ObjFile_CreatePackEntry(path, (void *)r, flags, size, m, (void *(*)(int, int))a, (void (*)(void *))b);
        return r;
    }
    return 0;
}
}
