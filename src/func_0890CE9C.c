#include "game/funcs.h"
#include "game/protos.h"
#include "game/obj_file.h"
extern char D_089BE6B8[1];
extern ObjFileList D_08B6C3E0;
extern void func_0890D93C(void *);
extern char *strcpy(char *, const char *);
extern void func_0890E618(ObjFileList *, ObjFileEntry *);
ObjFileEntry *func_0890CE9C(const char *name, int mode, unsigned int flags, int heap, int owner)
{
    ObjFileEntry *e = 0;
    void *m;
    if (flags & 4) m = Heap_NewTaggedOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 0x10, D_089BE6B8, 0x23C);
    else m = Heap_NewOrFail(Heap_Get(3), sizeof(ObjFileEntry), 2, 0x10, D_089BE6B8, 0x23C);
    {
        void *n = m;
        if (n) {
            func_0890D93C(n);
            e = n;
        }
    }
    e->source.mode = mode;
    e->flags = flags | 0x10;
    e->refs = 1;
    e->info.heap = heap;
    e->heap = owner;
    strcpy(e->name, name);
    func_0890E618(&D_08B6C3E0, e);
    return e;
}
