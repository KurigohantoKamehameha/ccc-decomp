struct ObjFilePack;
extern "C" unsigned int PackFile_GetCount(unsigned int **pp);
extern "C" int PackFile_HasNames(unsigned int **pp);

extern "C" char *PackFile_GetName(ObjFilePack *objFilePack, int i)
{
    unsigned int **pp = (unsigned int **)objFilePack;
    unsigned int *hdr = *pp;
    int j;
    int n;
    int pad;
    char *p;
    n = PackFile_GetCount(pp);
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
