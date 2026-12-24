struct S { char pad[0x4]; char v[4]; };
extern "C" S* Sg_GetAvailableEntry(int, int, int, int);
extern "C" void *Sg_GetEntryText(int a, int b, int c, int d)
{
    S* p = Sg_GetAvailableEntry(a, b, c, d);
    if (!p) return 0;
    return p->v;
}
