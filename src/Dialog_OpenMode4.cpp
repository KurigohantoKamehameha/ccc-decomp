extern "C" void *FieldDialog_Get(int, int, int, int);
extern "C" void FieldDialog_OpenMode4(void *, int);

extern "C" void Dialog_OpenMode4(int a, int b, int c, int d)
{
    void *p = FieldDialog_Get(a, b, c, d);
    if (p)
        FieldDialog_OpenMode4(p, a);
}
