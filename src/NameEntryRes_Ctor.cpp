extern "C" void NameEntryRes_Clear(void *, int, int, int);

extern "C" void *NameEntryRes_Ctor(void *p, int b, int c, int d)
{
    NameEntryRes_Clear(p, b, c, d);
    return p;
}
