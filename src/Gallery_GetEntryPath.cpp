struct S1 {
    char pad0[0x4];
    int path;
};

extern "C" S1 *Gallery_GetEntry();
extern "C" int Gallery_CheckEntryFlags(int, S1 *);

extern "C" int Gallery_GetEntryPath(int p0, int arg1, int arg2)
{
    S1 *r0 = Gallery_GetEntry();
    int r1 = Gallery_CheckEntryFlags(p0, r0);
    if (r1 == 0) {
        return 0;
    }
    return r0->path;
}
