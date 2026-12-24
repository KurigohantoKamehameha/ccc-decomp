extern "C" void ListCursor_Reset(void*, int, int, int);
extern "C" void *ListCursor_Ctor(void *p, int b, int c, int d)
{
    ListCursor_Reset(p, b, c, d);
    return p;
}
