#include "game/file_funcs.h"
#include "game/heap3_funcs.h"
#include "game/mem_funcs.h"
#include "game/pack_file_funcs.h"

struct H {
    void *p;

    H() : p(0) {}

    static void *operator new(unsigned n) { return Mem_New(n); }

    static void *operator new(unsigned n, int k) { return Heap3_NewTagged(n, k); }
};

void *PackFile_Load(const char *a, int b, void *c, int d, void *e, int f, unsigned char tmp)
{
    H *h;
    if (tmp)
        h = new (1) H;
    else
        h = new H;
    if (h) {
        h->p = File_Load(a, b, (int *)c, d, (void *(*)(int, int))e, (void (*)(void *))f);
        if (h->p)
            return h;
        Mem_Free(h);
    }
    return 0;
}

unsigned int PackFile_GetCount(ObjFilePack *objFilePack)
{
    unsigned int **pp = (unsigned int **)objFilePack;
    return **pp & 0x7FFFFFFF;
}

int PackFile_HasNames(unsigned int **pp)
{
    if (**pp & 0x80000000)
        return 1;
    return 0;
}

unsigned int *PackFile_GetSizes(ResTableEntry *resTableEntry)
{
    unsigned int **pp = (unsigned int **)resTableEntry;
    return *pp + 1;
}

unsigned int PackFile_GetSize(ObjFilePack *objFilePack, int i)
{
    unsigned int **pp = (unsigned int **)objFilePack;
    return (*pp)[i + 1];
}

char *PackFile_GetData(ObjFilePack *objFilePack, int i)
{
    unsigned int **pp = (unsigned int **)objFilePack;
    int j;
    unsigned int *hdr;
    int n;
    int pad;
    char *p;
    if (PackFile_GetSizes((ResTableEntry *)pp)[i] == 0)
        return 0;
    hdr = *pp;
    n = PackFile_GetCount((ObjFilePack *)pp);
    pad = PackFile_HasNames(pp) << 6;
    p = (char *)(hdr + n + 1);
    if (i >= n)
        return 0;
    {
        int hs = (n + 1) * sizeof(int);
        p += ((hs + 15) & ~15) - hs;
    }
    for (j = 0; j < i; j++) {
        int s = hdr[j + 1] + pad;
        p += s;
    }
    return p + pad;
}

char *PackFile_GetName(ObjFilePack *objFilePack, int i)
{
    unsigned int **pp = (unsigned int **)objFilePack;
    unsigned int *hdr = *pp;
    int j;
    int n;
    int pad;
    char *p;
    n = PackFile_GetCount((ObjFilePack *)pp);
    pad = PackFile_HasNames(pp) << 6;
    if (pad == 0 || i >= n)
        return 0;
    p = (char *)(hdr + n + 1);
    {
        int hs = (n + 1) * sizeof(int);
        p += ((hs + 15) & ~15) - hs;
    }
    for (j = 0; j < i; j++) {
        int s = hdr[j + 1] + pad;
        p += s;
    }
    return p;
}
