#include "game/ref.h"
#include "game/addr.h"
#include "game/file_funcs.h"
#include "game/heap3_funcs.h"
#include "game/mem_funcs.h"
#include "game/new_size.h"
#include "game/pack_file_funcs.h"

struct H {
    REF(void) p;

    H() : p(0) {}

    static void *operator new(NewSize n) { return Mem_New(n); }

    static void *operator new(NewSize n, int k) { return Heap3_NewTagged(n, k); }
};

void *PackFile_Load(const char *path, int flags, void *outSize, int heap, void *create, Addr release, unsigned char tmp)
{
    H *handle;
    if (tmp)
        handle = new (1) H;
    else
        handle = new H;
    if (handle) {
        handle->p =
            File_Load(path, flags, (int *)outSize, heap, (void *(*)(int, int))create, (void (*)(void *))release);
        if (handle->p)
            return handle;
        Mem_Free(handle);
    }
    return 0;
}

unsigned int PackFile_GetCount(ObjFilePack *objFilePack)
{
    REF(unsigned int) *pp = (REF(unsigned int) *)objFilePack;
    return **pp & 0x7FFFFFFF;
}

int PackFile_HasNames(REF(unsigned int) * pp)
{
    if (**pp & 0x80000000)
        return 1;
    return 0;
}

unsigned int *PackFile_GetSizes(ResTableEntry *resTableEntry)
{
    REF(unsigned int) *pp = (REF(unsigned int) *)resTableEntry;
    return *pp + 1;
}

unsigned int PackFile_GetSize(ObjFilePack *objFilePack, int index)
{
    REF(unsigned int) *pp = (REF(unsigned int) *)objFilePack;
    return (*pp)[index + 1];
}

char *PackFile_GetData(ObjFilePack *objFilePack, int index)
{
    REF(unsigned int) *pp = (REF(unsigned int) *)objFilePack;
    int j;
    unsigned int *hdr;
    int count;
    int pad;
    char *cursor;
    if (PackFile_GetSizes((ResTableEntry *)pp)[index] == 0)
        return 0;
    hdr = *pp;
    count = PackFile_GetCount((ObjFilePack *)pp);
    pad = PackFile_HasNames(pp) << 6;
    cursor = (char *)(hdr + count + 1);
    if (index >= count)
        return 0;
    {
        int headerSize = (count + 1) * sizeof(int);
        cursor += ((headerSize + 15) & ~15) - headerSize;
    }
    for (j = 0; j < index; j++) {
        int entrySize = hdr[j + 1] + pad;
        cursor += entrySize;
    }
    return cursor + pad;
}

char *PackFile_GetName(ObjFilePack *objFilePack, int index)
{
    REF(unsigned int) *pp = (REF(unsigned int) *)objFilePack;
    unsigned int *hdr = *pp;
    int j;
    int count;
    int pad;
    char *cursor;
    count = PackFile_GetCount((ObjFilePack *)pp);
    pad = PackFile_HasNames(pp) << 6;
    if (pad == 0 || index >= count)
        return 0;
    cursor = (char *)(hdr + count + 1);
    {
        int headerSize = (count + 1) * sizeof(int);
        cursor += ((headerSize + 15) & ~15) - headerSize;
    }
    for (j = 0; j < index; j++) {
        int entrySize = hdr[j + 1] + pad;
        cursor += entrySize;
    }
    return cursor;
}
