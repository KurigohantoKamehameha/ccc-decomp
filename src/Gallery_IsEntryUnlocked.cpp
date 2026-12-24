extern "C" int Gallery_GetEntry(void *, int, int, int);
extern "C" int Gallery_CheckEntryFlags(void *, int);

extern "C" int Gallery_IsEntryUnlocked(void *a, int b, int idx, int d)
{
    return Gallery_CheckEntryFlags(a, Gallery_GetEntry(a, b, idx, d));
}
