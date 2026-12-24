extern "C" void *FieldDialog_Get(int, int, int, int);
extern "C" void FieldDialog_OpenMode3(void *, int);

extern "C" void Dialog_OpenMode3(int a, int b, int c, int d)
{
    void *p = FieldDialog_Get(a, b, c, d);
    if (p)
        FieldDialog_OpenMode3(p, a);
}
