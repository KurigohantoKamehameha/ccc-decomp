extern "C" int Sg_GetEntryText(int, int, int);

extern "C" int Sg_FindEntryText(int p0, int p1)
{
    int r0 = Sg_GetEntryText(p0, p1, 0);
    if (r0 != 0) {
        return r0;
    }
    int r1 = Sg_GetEntryText(p0, p1, 1);
    return r1;
}
