extern "C" int FieldDialog_Create(int, int, int, int);

extern "C" int Dialog_Create(int a, int b, int c, int d)
{
    return FieldDialog_Create(a, b, c, d);
}
