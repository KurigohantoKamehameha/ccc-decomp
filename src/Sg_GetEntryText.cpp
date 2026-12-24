struct S {
    char pad[0x4];
    char v[4];
};

extern "C" S *Sg_GetAvailableEntry(int, int, int, int);

extern "C" void *Sg_GetEntryText(int sg, int row, int column, int d)
{
    S *p = Sg_GetAvailableEntry(sg, row, column, d);
    if (!p)
        return 0;
    return p->v;
}
