#include "game/pack_file_funcs.h"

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
